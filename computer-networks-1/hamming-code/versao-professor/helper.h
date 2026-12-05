#ifndef HELPER_H
#define HELPER_H

#include <fcntl.h>     
#include <unistd.h> 
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <stdint.h>
#include <sys/stat.h>
#include "file.h"
#include "hammingCode.h"

#define BUFFER_BYTES 416        // 3328 bits, multiplo de 32 bits e divisivel por 26 bits 
#define DECODE_BUFFER_SIZE 65536   // 64 KiB
#define ENCODE_BUF_SIZE 65536   // 64 KiB
#define SIZE_8BYTE 32

void encodeFile(char *inputPath, size_t len);

void decodeFile(char *inputPath, size_t len);

#endif 