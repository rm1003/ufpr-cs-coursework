#include <stdlib.h>
#include <stdio.h>
#include "deque.h"

int main() {
    struct deque *pal = inicializaDeque();
    char l, removido;

    scanf("%c", &l);
    insereInicio(pal, l);
    scanf("%c", &l);
    insereInicio(pal, l);
    scanf("%c", &l);
    insereInicio(pal, l);
    //printf("1-1-1-1-1\n");

    scanf("%c", &l);
    insereFim(pal, l);
    scanf("%c", &l);
    insereFim(pal, l);

    if (verificaPal(pal) == 1)
        printf("Eh palindromo!!\n");
    else
        printf("Nao eh palindromo!!\n");

    removeInicio(pal, &removido);
    printf("%c\n", removido);
    tamanho(pal);
    removeFim(pal, &removido);
    printf("%c\n\n", removido);
    tamanho(pal);
    removeInicio(pal, &removido);
    tamanho(pal);
    printf("%c\n", removido);
    tamanho(pal);

    destroiDeque(pal);

    return 0;
}