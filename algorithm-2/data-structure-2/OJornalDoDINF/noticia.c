#include <stdlib.h>
#include <stdio.h>
#include "noticia.h"

void requisita(char *titulo, char *texto){
    getchar();
    printf("\nDigite o título: ");
    fgets(titulo, 33, stdin);
    printf("Digite o texto: ");
    fgets(texto, 513, stdin);
}

struct inf *criaInf() {
    struct inf *novo = malloc(sizeof(struct inf));

    if (novo == NULL)
        return NULL;

    novo->prox = NULL;
    requisita(novo->titulo, novo->texto);
    novo->dias = 0;
    return novo;
}

struct fila *inicializaFila() {
    struct fila *novaFila = malloc(sizeof(struct fila));

    if (novaFila == NULL)
        return NULL;
    
    novaFila->inicio = NULL;
    novaFila->fim = NULL;
    novaFila->tamanho = 0;
    return novaFila;
}

int filaVazia(struct fila *f) {
    return (f->tamanho == 0) ? 1 : 0;
}

int validaNoticia(struct fila *f){
    if (filaVazia(f)) 
        return 0;    
    if (f->inicio->dias >= 3) {
        removeNoticia(f);
        return 0;
    }
    return 1;
}

int insereNoticia(struct fila *f) {
    struct inf *noticia = criaInf();

    if (filaVazia(f)) {
        f->inicio = noticia;
        f->fim = noticia;    
    } else {
        f->fim->prox = noticia;
    }
    f->fim = noticia;
    f->tamanho++;
    return 1;
}

void removeNoticia(struct fila *f) {
    struct inf *aux;

    if (filaVazia(f)) {
        return;
    } else {
        aux = f->inicio;
        f->inicio = f->inicio->prox;
        f->tamanho--;
    }
    free(aux);
    return;
}

void aumento(struct fila *f) {
    struct inf *aux = f->inicio;
    int tamanho = f->tamanho;
    if (tamanho == 0)
        return;
    while (tamanho--) {
        aux->dias++;
        aux = aux->prox;
    }
    return;
}

void imprimeEdicao(struct inf *noticia, int controle) {
    if (controle == 1)
        printf("==\n");
    printf("%s\n", noticia->titulo);
    printf("%s\n", noticia->texto);
    return;
}

void edicao(struct fila *bn, struct fila *i) {
    int indice, quantidade, controle;
    indice = 2;
    quantidade = 0;
    controle = 0;

    printf("=======================================================\n");
    while (indice > 0) {
        if (validaNoticia(bn) && bn->tamanho > 0) {
            imprimeEdicao(bn->inicio, controle);
            removeNoticia(bn);
            controle++;
        } else if (validaNoticia(i) && i->tamanho > 0) {
            imprimeEdicao(i->inicio, controle);
            removeNoticia(i);
            controle++;
        } else {
            if ((bn->tamanho == 0) && (i->tamanho == 0))
                quantidade++;
            else
                indice++;
        }
        indice--;
    }

    if (quantidade == 2)
        printf("Esta edicao foi pulada por falta de noticias!\n");
    printf("=======================================================\n");
    return;
}

void destroiFila(struct fila *f) {
    struct inf *aux;
    while (f->tamanho--) {
        aux = f->inicio;
        if (f->inicio->prox != NULL) 
            f->inicio = f->inicio->prox;
        free(aux);
    }
    free(f);
    return;
}