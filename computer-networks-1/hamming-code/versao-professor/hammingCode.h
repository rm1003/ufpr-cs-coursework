#ifndef HAMMINGCODE_H
#define HAMMINGCODE_H

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

#define BUFFER_SIZE 31
#define DATA_SIZE 26
#define CHECK_BIT_SIZE 5

void printBinary(uint32_t num);

int parityCalc (uint32_t bitMask, int par);

uint32_t saveInBitMask(const uint32_t data);

uint32_t hammingEncode(const uint32_t data);

uint32_t extractData(uint32_t data);

uint32_t hammingDecode(uint32_t codedData);

#endif