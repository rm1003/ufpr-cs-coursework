// ARQUIVO pilha.c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "pilha.h"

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

// Funcao para inicializar a fila.
struct pilha *inicializaPilha() {
    struct pilha *p = malloc (sizeof(struct pilha));
    // Condicao para verificar se a memoria foi alocada corretamente.
    if (p  == NULL)
        return NULL;
    p->topo = NULL;
    p->tamanho = 0;
    return p;
}

// Funcao para testar se a fila esta vazia ou nao.
bool pilhaVazia (struct pilha *p) {
    if (p->topo == NULL)
        return 1;
    return 0;
}

// Funcao que coloca item na pilha.
int push (struct pilha *p, int x) {
    struct item *novoItem = criaItem(x);
    // Condicao para testar se "criaItem" foi alocado ou nao.
    if (novoItem == NULL) {
        return 0;
    } else {
        novoItem->proximo = p->topo; // proximo aponta para o topo do penultimo item.
        p->topo = novoItem; // topo recebe informacoes do item novo criado.
        p->tamanho++;
    }
    return 1;
}

// Funcao que remove o item da pilha.
int pop (struct pilha *p, int *dado) {
    struct item *tmp;
    // Condicao para testar se a fila esta vazia ou nao.
    if (pilhaVazia(p)) {
        return 0;
    } else {
        // tmp = temporario que recebe o valor a ser removido para liberar a memoria usada.
        tmp = p->topo;
        *dado = tmp->valor; // Dado que foi removido.
        p->topo = p->topo->proximo; // topo aponta para o proximo.
        p->tamanho--;
        free(tmp); // Libera a memoria usada.
    }
    return 1;
}

// Funcao para imprimir topo.
void imprimeTopo (struct pilha *p) {
    // Condicao para verificar se a pilha esta vazia ou nao.
    if (pilhaVazia(p))
        printf("Pilha vazia.\n");
    else
        printf("%d ", p->topo->valor);
    return;
}

// Funcao para devolver o tamanho da pilha atual.
int tamanhoPilha (struct pilha *p) {
    return p->tamanho;
}

// Funcao para liberar memoria alocada.
void destroiPilha (struct pilha *p) {
    struct item *tmp;
    // Loop para liberar memoria de cada item.
    // Para quando topo == NULL.
    while (p->topo) {
        // Mesma logica do pop.
        tmp = p->topo;
        p->topo = p->topo->proximo;
        free(tmp);
    }
    free(p); // Libera a memoria da pilha.
    return;
}
