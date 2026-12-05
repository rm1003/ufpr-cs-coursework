#include "file.h"

int openFileForRead (char *filePath)
{
    int fd = open(filePath, O_RDONLY);
    if (fd == -1) {
        fprintf(stderr, "[R]Erro ao abrir o arquivo: %s\n", strerror(errno));
        exit(EXIT_FAILURE);
    }
    return fd;
}

int openFileForWrite (char *filePath)
{
    int fd = open(filePath, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd == -1) {
        fprintf(stderr, "[W]Erro ao abrir o arquivo: %s\n", strerror(errno));
        exit(EXIT_FAILURE);
    }
    return fd;
}

ssize_t fileRead(int fd, void *buffer, size_t count)
{
    ssize_t bytesRead = read(fd, buffer, count);
    if (bytesRead == -1) {
        fprintf(stderr, "Erro de leitura: %s\n", strerror(errno));
        exit(EXIT_FAILURE);
    }
    return bytesRead;
}

ssize_t fileWrite(int fd, void *buffer, size_t count)
{
    ssize_t bytesWritten = write(fd, buffer, count);
    if (bytesWritten == -1) {
        fprintf(stderr, "Erro de escrita: %s\n", strerror(errno));
        exit(EXIT_FAILURE);
    }
    return bytesWritten;
}

int fileClose(int fd)
{
    if (fd == -1) {
        fprintf(stderr, "Erro ao fechar o arquivo\n");
        exit(EXIT_FAILURE);
    }
    return close(fd);
}

char *fileEncodeOutputName(char *filePath, size_t lenFile) 
{
    if (!filePath) return NULL;

    char *dot = strrchr(filePath, '.');
    size_t len = dot ? (size_t)(dot - filePath) : lenFile;
    char *out = malloc(len + 9);
    if (!out) {
        fprintf(stderr, "Erro ao alocar memória para o nome do arquivo\n");
        return NULL;
    }

    memcpy(out, filePath, len);
    strcpy(out + len, ".hamming");
    return out;
}

char *fileDecodeOutputName(char *filePath, size_t lenFile) 
{
    if (!filePath) return NULL;

    char *dot = strrchr(filePath, '.');
    size_t len = dot ? (size_t)(dot - filePath) : lenFile;
    char *out = malloc(len + 5);
    if (!out) {
        fprintf(stderr, "Erro ao alocar memória para o nome do arquivo\n");
        return NULL;
    }

    memcpy(out, filePath, len);
    strcpy(out + len, ".dec");
    return out;
}