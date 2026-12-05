#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "io.h"


int main(int argc, char **argv) {
    char *entrada = argv[1];
    if (argc != 2) {
        printf("Erro em acessar arquivo.");
        return 0;
    }
    
    if (strstr(argv[1], ".csv") == NULL) {
        printf("O arquivo não é .csv");
        return 0;
    }

    FILE *file = fopen(entrada, "r+");
    vetor *v;
    int tamC, tamL;
    int n;

    tamC = pegaColuna(file);
    v = malloc(tamC * sizeof(vetor));

    while (1) {
        printf("1) Súmario do Arqivo\n");
        printf("2) Mostrar\n");
        printf("3) Fim\n");
        scanf("%d", &n);
        if (n == 1) {
            // aqui entra no sumário do Arquivo
            sumario(file, v);
        } else if (n == 2) {
            continue;
        } else if (n == 3) {
            break;
        } else {
            printf("Informe novamente a opção válida.\n");
        }
    }
    


    fclose(file);
    return 0;
}