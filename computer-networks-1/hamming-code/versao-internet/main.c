#include "hammingCode.h"
#include "file.h"
#include "helper.h"
#include <string.h>


int main(int argc, char **argv) {

    if (argc != 3) {
        fprintf(stderr, "\nUse(encode):  %s -e <arquivo.txt>\nou", argv[0]);
        fprintf(stderr, "\nUse(decode):  %s -d <arquivo.hamming>\n\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char *inputFile = argv[2];
    size_t len = strlen(argv[2]);

    if (strcmp(argv[1], "-e") == 0) {
        encodeFile(inputFile, len);
    } else if (strcmp(argv[1], "-d") == 0) {
        decodeFile(inputFile, len);
    } else {
        fprintf(stderr, "\nEncode or Decode flag erro: input[%s]. Use -e or -d\n", argv[1]);
        exit(EXIT_FAILURE);
    }

    return 0;
}