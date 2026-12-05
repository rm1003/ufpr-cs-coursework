#include "helper.h"

static char encodeBuf[ENCODE_BUF_SIZE];
static size_t encodePos = 0;
static uint8_t decodeBuf[DECODE_BUFFER_SIZE];
static size_t decodePos = 0;

static inline void writeBlock(int fd, uint32_t encoded) 
{
    // 31 bits + espaco
    char output[32];
    // Pega os bits importantes (os 31 e armazena no byte por byte)
    for (int b = 30; b >= 0; b--) {
        output[30 - b] = ((encoded >> b) & 1) ? '1' : '0';
    }
    // Add espaco
    output[31] = ' '; 

    // Se espaco nao for suficiente, escreve no arquivo
    if (encodePos + 32 > ENCODE_BUF_SIZE) {
        fileWrite(fd, encodeBuf, encodePos);
        encodePos = 0;
    }

    // Senao copia para o buffer de partes codificados
    memcpy(encodeBuf + encodePos, output, 32);
    encodePos += 32;
}

static inline void flushEncodeBuf(int fd)
{
    if (encodePos > 0) {
        fileWrite(fd, encodeBuf, encodePos);
        encodePos = 0;
    }
}

static inline void writeDecodedByte(int fd, uint8_t byte)
{
    // Adiciona o byte ao buffer de decodificacao
    decodeBuf[decodePos++] = byte;
    if (decodePos == DECODE_BUFFER_SIZE) {
        fileWrite(fd, decodeBuf, DECODE_BUFFER_SIZE);
        decodePos = 0;
    }
}

static inline void flushDecodeBuf(int fd)
{
    if (decodePos > 0) {
        fileWrite(fd, decodeBuf, decodePos);
        decodePos = 0;
    }
}

static inline void writeSizeParts (int inFd, int outFd)
{
    struct stat st;
    fstat(inFd, &st); // Pega as informacoes do arquivo
    uint32_t fileSize = st.st_size;

    // Escrever cabecalho com tamanho do arquivo (2 blocos)
    /* A ideia aqui e pegar o tamanho do arquivo sendo 32 bits e
     * armazenar nos dois blocos iniciais do arquivo .hamming, pois
     * o problema esta em armazenar os ultimos bits do arquivo */
    uint16_t sizeParts[2] = {fileSize >> 16, fileSize & 0xFFFF}; // Pega os 16 bits
    for (int i = 0; i < 2; i++) {
        /* Coloca 10 bits 0's para completar 16 + 10 bits para o Encode*/
        uint32_t data = (uint32_t)sizeParts[i] << 10;
        writeBlock(outFd, hammingEncode(data));
    }
}

static inline uint32_t readSizeParts (int inFd)
{
    /* Faz o tratamento do tamanho de arquivo (os 2 blocos iniciais)
     * do .hamming*/
    uint32_t fileSize = 0;
    for (int i = 0; i < 2; i++) {
        char block[32]; // Buffer aux
        if (fileRead(inFd, block, 32) != 32) {
            fprintf(stderr, "Erro ao ler cabecalho\n");
            exit(EXIT_FAILURE);
        }

        /* Como esta armazenados em um vetor de char, entao 
         * precisamos tratar isso subtraindo pelo '0' (ASCII code)
         * para obter o binario 0 ou 1 */
        uint32_t encoded = 0;
        for (int j = 0; j < 31; j++) {
            encoded = (encoded << 1) | (block[j] - '0');
        }
        /* Diminui os 10 bits colocados no encode */
        uint16_t part = hammingDecode(encoded) >> 10;
        // Armazena no fileSize
        fileSize = (fileSize << 16) | part;
    }
    return fileSize;
}

void encodeFile(char *inputPath, size_t len) 
{
    // Nome dos arquivos e tratamento de erros
    // =============================================================
    if (!inputPath) {
        fprintf(stderr, "Erro: Caminho de entrada inválido\n");
        exit(EXIT_FAILURE);
    }

    int inputFd = openFileForRead(inputPath);
    if (inputFd == -1) {
        fprintf(stderr, "Erro ao abrir arquivo de entrada: %s\n", inputPath);
        exit(EXIT_FAILURE);
    }

    char *outputFilePath = fileEncodeOutputName(inputPath, len);
    if (!outputFilePath) {
        fprintf(stderr, "Erro ao criar nome do arquivo de saída\n");
        fileClose(inputFd);
        exit(EXIT_FAILURE);
    }

    int outputFd = openFileForWrite(outputFilePath);
    if (outputFd == -1) {
        fprintf(stderr, "Erro ao criar arquivo de saída: %s\n", outputFilePath);
        fileClose(inputFd);
        free(outputFilePath);
        exit(EXIT_FAILURE);
    }
    // =============================================================


    // Escreve o tamanho em dois blocos iniciais do .hamming
    writeSizeParts (inputFd, outputFd);

    // Comeca a tratar os dados
    unsigned char buffer[BUFFER_BYTES];
    uint32_t currentBlock = 0; // Bloco atual lido (26 bits)
    int bitsInBlock = 0; // Quantidade de bits no bloco atual
    ssize_t bytesRead; // Quantidade de dados lido do arquivo

    while ((bytesRead = fileRead(inputFd, buffer, BUFFER_BYTES)) > 0) {
        for (ssize_t i = 0; i < bytesRead; ++i) {
            // Pega o byte (8 bits) por byte
            uint8_t byte = buffer[i];
            
            // Adiciona cada bit do byte ao bloco atual
            for (int bit = 7; bit >= 0; bit--) {
                currentBlock = (currentBlock << 1) | ((byte >> bit) & 1);
                bitsInBlock++;
                
                // Quando temos 26 bits, codifica e escreve
                if (bitsInBlock == 26) {
                    uint32_t data = hammingEncode(currentBlock);
                    writeBlock(outputFd, data); // Escreve no arquivo
                    currentBlock = 0;
                    bitsInBlock = 0;
                }
            }
        }
    }

    // Se sobraram bits nao codificados, codifica e armazena o resto
    if (bitsInBlock > 0) {
        currentBlock <<= (26 - bitsInBlock);
        uint32_t data = hammingEncode(currentBlock);
        writeBlock(outputFd, data);
    }

    flushEncodeBuf(outputFd);

    fileClose(inputFd);
    fileClose(outputFd);
    free(outputFilePath);
    return;
}

void decodeFile(char *inputPath, size_t len) 
{
    // Nome dos arquivos e tratamento de erros
    // =============================================================
    if (!inputPath) {
        fprintf(stderr, "Erro: Caminho de entrada inválido\n");
        exit(EXIT_FAILURE);
    }

    int inputFd = openFileForRead(inputPath);
    if (inputFd == -1) {
        fprintf(stderr, "Erro ao abrir arquivo de entrada: %s\n", inputPath);
        exit(EXIT_FAILURE);
    }

    char *outputFilePath = fileDecodeOutputName(inputPath, len);
    if (!outputFilePath) {
        fprintf(stderr, "Erro ao criar nome do arquivo de saída\n");
        fileClose(inputFd);
        exit(EXIT_FAILURE);
    }

    int outputFd = openFileForWrite(outputFilePath);
    if (outputFd == -1) {
        fprintf(stderr, "Erro ao criar arquivo de saída: %s\n", outputFilePath);
        fileClose(inputFd);
        free(outputFilePath);
        exit(EXIT_FAILURE);
    }
    // =============================================================

    // Ler cabecalho com tamanho do arquivo
    uint32_t fileSize = readSizeParts(inputFd);

    // Le em bloco
    const size_t DECODE_CHUNK_SIZE = 65536; // 64 KiB
    char decodeChunk[DECODE_CHUNK_SIZE];
    ssize_t chunkBytesRead;

    // Comeca o tratamento de dados
    size_t bytesWritten = 0; // Auxiliar para saber quantidade de dados tratados
    uint8_t byteBuffer = 0; // Auxiliar para guardar os dados lidos em Byte
    int bitCount = 0; // Auxiliar se leu os 8 bit do Byte, escreve no writeBuffer
    
    while (bytesWritten < fileSize && (chunkBytesRead = fileRead(inputFd, decodeChunk, DECODE_CHUNK_SIZE)) > 0) {
        size_t nBlocks = (size_t)chunkBytesRead / SIZE_8BYTE;  
        /* Coloca os dados no encoded com a mesma logica de 
         * subtrair pelo ASCII '0' para obter o numero binario
         * 0 ou 1*/

        // Itera sobre leitura dos blocos
        for (size_t i = 0; i < nBlocks && bytesWritten < fileSize; i++) {
            // Ponteiro para o bloco atual
            char *blockPtr = decodeChunk + i * 32;

            /* Coloca os dados no encoded com a mesma logica de 
            * subtrair pelo ASCII '0' para obter o numero binario
            * 0 ou 1*/
            uint32_t bitmask = 0;
            for (int j = 0; j < 31; j++) {
                bitmask = (bitmask << 1) | (blockPtr[j] - '0');
            }

            // Verifica e corrige erros com hamming decode
            uint32_t dataBits = hammingDecode(bitmask);
            for (int bit = 25; bit >= 0 && bytesWritten < fileSize; bit--) {
                // Obtem os dados do dataBits de Byte por Byte
                byteBuffer = (byteBuffer << 1) | ((dataBits >> bit) & 1);
                bitCount++;
                // Se leu 8 bits, escreve no buffer
                if (bitCount == 8) {
                    writeDecodedByte(outputFd, byteBuffer);
                    bytesWritten++;
                    bitCount = 0;
                    byteBuffer = 0;
                }
            }
        }
    }
    
    // Escrever bits restantes se houver
    if (bitCount > 0 && bytesWritten < fileSize) {
        byteBuffer <<= (8 - bitCount);
        writeDecodedByte(outputFd, byteBuffer);
    }
    flushDecodeBuf(outputFd);

    fileClose(inputFd);
    fileClose(outputFd);
    free(outputFilePath);
    return;
}