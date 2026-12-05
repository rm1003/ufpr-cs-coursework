#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "listaDupla.h"

int main() {
    struct listaDE *l = inicializaLDE();
    int x;
    int dado;

    scanf("%d", &x);

    while (x > 0) {
        insereCabeca(l, x);
        printf("Tamanho da lista: %d\n", tamanhoLDE(l));
        printf("Imprimindo cabeca: ");
        imprimeCabeca(l);
        printf("Imprimindo cauda: ");
        imprimeCauda(l);
        printf("Imprimindo a lista: ");
        imprimeLDE(l);
        printf("\n");
        scanf("%d", &x);
    }
    scanf("%d", &x);

    while (x > 0) {
        insereCauda(l, x);
        printf("Tamanho da lista: %d\n", tamanhoLDE(l));
        printf("Imprimindo cabeca: ");
        imprimeCabeca(l);
        printf("Imprimindo cauda: ");
        imprimeCauda(l);
        printf("Imprimindo a lista: ");
        imprimeLDE(l);
        printf("\n");
        scanf("%d", &x);
    }

    scanf("%d", &x);

    while (x > 0) { 
        if (removeCabeca(l, &dado)) {
            printf("O elemento removido: %d\n", dado);
        } else {
            printf("Lista Vazia.\n");
        }
        printf("Tamanho da lista: %d\n", tamanhoLDE(l));
        printf("Imprimindo cabeca: ");
        imprimeCabeca(l);
        printf("Imprimindo cauda: ");
        imprimeCauda(l);
        printf("Imprimindo a lista: ");
        imprimeLDE(l);
        printf("\n");

        scanf("%d", &x);
    }
    scanf("%d", &x);

    while (x > 0) { 
        if (removeCauda(l, &dado)) {
            printf("O elemento removido: %d\n", dado);
        } else {
            printf("Lista Vazia.\n");
        }
        printf("Tamanho da lista: %d\n", tamanhoLDE(l));
        printf("Imprimindo cabeca: ");
        imprimeCabeca(l);
        printf("Imprimindo cauda: ");
        imprimeCauda(l);
        printf("Imprimindo a lista: ");
        imprimeLDE(l);
        printf("\n");

        scanf("%d", &x);
    }

    scanf("%d", &x);

    while (x > 0) {
        insereOrdenado(l, x);
        printf("Tamanho da lista: %d\n", tamanhoLDE(l));
        printf("Imprimindo cabeca: ");
        imprimeCabeca(l);
        printf("Imprimindo cauda: ");
        imprimeCauda(l);
        printf("Imprimindo a lista: ");
        imprimeLDE(l);
        printf("\n");
        scanf("%d", &x);
    }

    int valor;
    scanf("%d %d", &x, &valor);

    while (x > 0) { 
        if (removeItem(l, valor)) {
            printf("O elemento removido: %d\n", valor);
        } else {
            printf("Lista Vazia.\n");
        }
        printf("Tamanho da lista: %d\n", tamanhoLDE(l));
        printf("Imprimindo cabeca: ");
        imprimeCabeca(l);
        printf("Imprimindo cauda: ");
        imprimeCauda(l);
        printf("Imprimindo a lista: ");
        imprimeLDE(l);
        printf("\n");

        scanf("%d %d", &x, &valor);
    }

    printf("Imprimindo a lista: ");
    imprimeLDE(l);
    printf("\n");
    destroiLDE(l);

    return 0;
}
