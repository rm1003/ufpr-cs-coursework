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

// OK
uint32_t hammingEncode(uint32_t data) 
{
    uint32_t bitMask = saveInBitMask(data);
    uint32_t xorResult = 0;
    int count = 0;

    // XOR dos índices onde bit == 1
    for (int i = 1; i <= BUFFER_SIZE; ++i) {
        if (((bitMask >> (BUFFER_SIZE - i)) & 1) == 1) {
            xorResult ^= i;
        }
    }

    /* Aqui pega o resultado do XOR e coloca os bits nos lugares
     * de paridade de forma invertendo o resultador do XOR, ou seja,
     * se o resultado do XOR for 01011, eh colocado 11010 no bitMask */
    for (int par = 1; par <= BUFFER_SIZE; par <<= 1) {
        int bit = (xorResult >> count) & 1;
        bitMask |= (bit << (BUFFER_SIZE - par));
        count++;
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

    // Explicacao rapid0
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

uint32_t hammingDecode(uint32_t codedData) 
{
    uint32_t decodeResult = codedData;
    uint32_t xorResult = 0;
    uint32_t bitMask = 0;

    // XOR entre todos os índices com bit 1, igual do encode
    for (int i = 1; i <= BUFFER_SIZE; ++i) {
        if (((codedData >> (BUFFER_SIZE - i)) & 1) == 1) {
            xorResult ^= i;
        }
    }

    /* Se o XOR for diferente de 0 significa que tem erro e o bit errado
     * eh indicado pelo xorResult caso tenha 1 ou mais bit errado. */
    if (xorResult != 0) {
        decodeResult ^= (1 << (BUFFER_SIZE - xorResult));
    }

    bitMask = extractData(decodeResult);
    return bitMask;
}

// ===================================================================
