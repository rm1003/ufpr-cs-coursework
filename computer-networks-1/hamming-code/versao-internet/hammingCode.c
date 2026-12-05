#include "hammingCode.h"

// Helper function
// ===================================================================
void printBinary(uint32_t num) 
{
    for (int i = 31; i >= 0; i--) {
        printf("%d", (num >> i) & 1);
        if (i % 8 == 0) printf(" ");
    }
    printf("\n");
}

int parityCalc (uint32_t bitMask, int par)
{
    int parity = 0;
    for (int i = 1; i <= BUFFER_SIZE; ++i) {
        if ((i & par) && (par != i)) {
            parity ^= (bitMask >> (BUFFER_SIZE - i)) & 1;
        }
    }
    return parity;
}
// ===================================================================


// Encode
// ===================================================================
// OK
uint32_t saveInBitMask(const uint32_t data)
{
    uint32_t bitMask = 0;
    uint32_t aux = 0;
    int count = 1;

    // Basicamente o que esta acontecendo aqui:
    /* Eh um loop que itera 31 vezes (tamanho de 31 do hamming
     * que estamos considerando) ele vai pular os bits de paridade,
     * ou seja, os bits 1 2 4 8 e 16 são pulados, e os dados são
     * armazenados nas posicoes restantes.
     * Usando uma logica de Shifts, o operador | (OR) apenas vai
     * adicionar dados e nao modifica o resto dos bits do bitMask
     * o aux eh apenas uma variavel que guarda o bit obtido do data
     * de entrada, pois ele usa o shift ate o local onde se encontra
     * o bit e usa & (AND) para obter ele (se 1 & 1 = 1, se 0 & 1 = 0) 
     * Variavel count serve para percorrer nos bits de data*/
    for (int i = 1; i <= BUFFER_SIZE; ++i) {
        if ((i & (i - 1)) != 0) {
            aux = (data >> (DATA_SIZE - count)) & 1;
            bitMask |= (aux << (BUFFER_SIZE - i));
            count++;
        }
    }
    return bitMask;
}

// Devolve um bitMask de 32 bits codificado
uint32_t hammingEncode(const uint32_t data)
{
    uint32_t bitMask = saveInBitMask(data);
    int parity, par = 1;
    
    // A logica dele:
    /* O loop vai iterar 5 vezes, porque isso, no hamming 31/26 temos 5
     * bits de paridade nos campos 1 2 4 8 e 16, logo precisa iterar
     * apenas 5 vezes, isso eh controlado pela variavel count, 
     * a variavel parity faz o XOR entre todos os bits que entra
     * na equacao para calcular o bit de paridade. 
     * E para facilitar, tem a variavel par na qual ele da um shift
     * de 1 pois queremos as potencias de 2 citado acima para poder
     * comparar e verificar qual bit é valido para equacao do XOR.
     * por fim depois de calcular o parity, apenas junta ao bitMask
     * com operacao OR.*/
    for(int count = 0; count < BUFFER_SIZE - DATA_SIZE; ++count) {
        parity = parityCalc(bitMask, par);
        bitMask |= (parity << (BUFFER_SIZE - par));
        par = par << 1;
    }
    return bitMask;
}
// ===================================================================


// Decode
// ===================================================================
uint32_t extractData(uint32_t data)
{
    uint32_t bitMask = 0;
    uint32_t aux = 0;
    int position = DATA_SIZE;

    // Explicacao rapido
    /* Faz o contrario do saveBitMask, ou seja, ele em vez de colocar
     * em um bitMask de forma pulando todos indices de paridade
     * agora vai retirar esses dados bit por bit e armazena nos
     * 26 bits */
    for (int i = 1; i <= BUFFER_SIZE; i++) {
        if ((i & (i - 1)) != 0) {
            aux = (data >> (BUFFER_SIZE - i)) & 1;
            bitMask |= (aux << (position - 1));
            position--;
        }
    }
    return bitMask;
}

// Devolve um bit mask com os 26 bits decodificados
uint32_t hammingDecode(uint32_t codedData) 
{
    uint32_t decodeResult = codedData;
    uint32_t check = 0;
    uint32_t bitMask = 0;
    int parityBit, calculatedS;
    int par = 1;

    // Explicacao rapido
    /* Pego o bit de paridade e faco XOR com todos os bits que tem
     * o bit 1 na posicao indicado pela potencia atual, ou seja,
     * para o parityBit da paridade 1 temos as tais posicoes 
     * para fazer o XOR -> (exemplo com 7/4) sabemos que o numero
     * 1 eh representado por 001 ent os bits compativeis para XOR
     * sao = 011, 101 e 111, assim o resultado do parityCalc fazendo
     * XOR com o parityBit obteremos o calculatedS, se for igual a 0
     * significa que nao tem bit errado, se for diferente anota ele.
     * Com o valor obtido no check (depois de toda as contas de XOR)
     * teremos a posicao do bit errado. E faz um flip do bit*/
    for(int count = 0; count < CHECK_BIT_SIZE; ++count) {
        parityBit = (codedData >> (BUFFER_SIZE - par)) & 1;
        calculatedS = parityCalc(codedData, par) ^ parityBit;

        if (calculatedS != 0) {
            check |= par;
        }
        par = par << 1;
    }

    if (check != 0) {
        decodeResult ^= (1 << (BUFFER_SIZE - check));
    }

    bitMask = extractData(decodeResult);
    return bitMask;
}

// ===================================================================
