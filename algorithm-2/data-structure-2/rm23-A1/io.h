#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct vetor {
    char *type;
};
typedef struct vetor vetor;

#define MAX 1025

int pegaColuna (FILE *csv);

int pegaLinha (FILE *csv);

void sumario (FILE *csv, vetor *v);

void processaInfo (FILE *csv);

void imprimeInfo ();