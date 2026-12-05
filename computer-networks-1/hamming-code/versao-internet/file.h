#ifndef FILE_H
#define FILE_H

#include <fcntl.h>     
#include <unistd.h> 
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <stdint.h>
#include "hammingCode.h"


int openFileForRead (char *filePath);

int openFileForWrite (char *filePath);

ssize_t fileRead(int fd, void *buffer, size_t count);

ssize_t fileWrite(int fd, void *buffer, size_t count);

int fileClose(int fd);

char *fileEncodeOutputName(char *filePath, size_t lenFile);

char *fileDecodeOutputName(char *filePath, size_t lenFile);

#endif