// ARQUIVO fila.c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "fila.h"

// Funcao para criar um item novo.
struct item *criaItem (int valor) {
    struct item *novoItem = malloc(sizeof(struct item));
    // Condicao para verificar se a memoria foi alocada corretamente.
    if (novoItem  == NULL)
        return NULL;
    // Coloca o valor na memoria alocada.
    novoItem->valor = valor;
    novoItem->proximo = NULL;
    return novoItem;
}

// Funcao para criar a fila.
struct fila *inicializaFila () {
    struct fila *f = malloc(sizeof(struct fila));
    // Condicao para verificar se a memoria foi alocada corretamente.
    if (f == NULL)
        return NULL;
    f->inicio = NULL;
    f->fim = NULL;
    f->tamanho = 0;
    return f;
}

// Funcao para testar se a fila esta vazia ou nao.
bool filaVazia (struct fila *f) {
    if (f->inicio == NULL && f->fim == NULL)
        return 1;
    return 0;
}

// Funcao que coloca itens na fila.
int enfileira (struct fila *f, int x) {
    struct item *itemNovo = criaItem(x);
    // Condicao para testar se "criaItem" foi alocado ou nao.
    if (itemNovo == NULL) {
        return 0;
    } else {
        // Condicao para testar se a fila esta vazia ou nao.
        if (filaVazia(f))
            f->inicio = itemNovo; // Caso vazia, inicio recebe o item novo criado.
        else
            f->fim->proximo = itemNovo; // Proximo aponta para NULL do item novo.
        f->fim = itemNovo; // Fim recebe item novo criado.
        f->tamanho++;
        return 1;
    }
}

// Funcao que remove o item da fila.
int desenfileira (struct fila *f, int *dado) {
    struct item *tmp;
    // Condicao para testar se a fila esta vazia ou nao.
    if (filaVazia(f)) {
        return 0;
    } else {
        // struct tmp = temporario que recebe o valor a ser removido para liberar a memoria usada.
        tmp = f->inicio;
        *dado = tmp->valor; // Dado que foi removido.
        f->inicio = f->inicio->proximo; // inicio aponta para o inicio.
        f->tamanho--;
        // Se inicio apontar para NULL, entao fim tambem, garantindo que fila esteja vazia.
        if (f->inicio == NULL)
            f->fim = NULL;
    }
    free(tmp); // Liberando memoria usada.
    return 1;
}

// Funcao que imprime o inicio da fila.
void imprimeInicioDaFila (struct fila *f) {
    // Condicao para testar se a fila esta vazia ou nao.
    if (filaVazia(f))
        printf("Fila vazia.\n");
    else
        printf("%d ", f->inicio->valor);
    return;
}

// Funcao que imprime o fim da fila.
void imprimeFimDaFila (struct fila *f) {
    // Condicao para testar se a fila esta vazia ou nao.
    if (filaVazia(f))
        printf("Fila vazia.\n");
    else
        printf("%d ", f->fim->valor);
    return;
}

// Funcao para devolver o tamanho da fila atual.
int tamanhoFila (struct fila *f) {
    return f->tamanho;
}

// Funcao para liberar memoria alocada.
void destroiFila (struct fila *f) {
    struct item *tmp;
    // Loop para liberar memoria de cada item.
    // Para o loop quando inicio == NULL.
    while (f->inicio) {
        // Mesma logica do desenfileira.
        tmp = f->inicio;
        f->inicio = f->inicio->proximo;
        free(tmp);
    }
    free(f); // Libera a memoria da fila.
    return;
}
