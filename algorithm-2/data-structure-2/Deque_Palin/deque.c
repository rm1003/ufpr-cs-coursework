#include <stdlib.h>
#include <stdio.h>
#include "deque.h"

struct item *criaItem(char c) {
    struct item *novoItem;
    novoItem = malloc(sizeof(struct item));
    if (novoItem == NULL)
        return NULL;

    novoItem->l = c;
    novoItem->ant = NULL;
    novoItem->prox = NULL;

    return novoItem;
}

struct deque *inicializaDeque() {
    struct deque *novoDeque;
    novoDeque = malloc(sizeof(struct deque));
    if (novoDeque == NULL)
        return NULL;

    novoDeque->inicio = NULL;
    novoDeque->fim = NULL;
    novoDeque->tam = 0;

    return novoDeque;
}

int dequeVazia(struct deque *d) {
    return (d->tam == 0) ? 1 : 0;
}

int verificaPal(struct deque *d) {
    struct item *i, *f;
    int tamanho = d->tam;

    if (dequeVazia(d))
        return 0;
    
    i = d->inicio;
    f = d->fim;
    while (tamanho >= 2) {
        if (i->l == f->l) {
            tamanho -= 2;
            i = i->prox;
            f = f->ant;
        } else {
            return 0;
        }
    }
    return 1;
}

int insereInicio(struct deque *d, char c) {
    struct item *novoItem, *aux;

    novoItem = criaItem(c);

    if (dequeVazia(d)) {
        d->inicio = novoItem;
        d->fim = novoItem;
    } else {
        aux = d->inicio;
        d->inicio = novoItem;
        novoItem->prox = aux;
        aux->ant = novoItem;
    }
    d->tam++;
    return 0;
}

int insereFim(struct deque *d, char c) {
    struct item *novoItem, *aux;

    novoItem = criaItem(c);

    if (dequeVazia(d)) {
        d->inicio = novoItem;
        d->fim = novoItem;
    } else {
        aux = d->fim;
        d->fim = novoItem;
        novoItem->ant = aux;
        aux->prox = novoItem;
    }
    d->tam++;
    return 0;
}

int removeInicio(struct deque *d, char *c) {
    struct item *aux;

    if (dequeVazia(d))
        return 0;

    aux = d->inicio;
    d->inicio = aux->prox;
    *c = aux->l;
    d->tam--;
    free(aux);
    return 0;
}

int removeFim(struct deque *d, char *c) {
    struct item *aux;

    if (dequeVazia(d))
        return 0;

    aux = d->fim;
    d->fim = d->fim->ant;
    *c = aux->l;
    d->tam--;
    free(aux);
    return 0;
}

void tamanho(struct deque *d) {
    printf("%d\n", d->tam);
    return;
}

void destroiDeque(struct deque *d) {
    struct item *aux;
    while (d->tam--) {
        aux = d->inicio;
        if (d->inicio->prox != NULL)
            d->inicio = d->inicio->prox;
        free(aux);
    }
    free(d);
    return;
}