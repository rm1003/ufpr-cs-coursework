#include <stdlib.h>
#include <stdio.h>

#define MAX32 33
#define MAX512 513

struct inf {
    char titulo[MAX32];
    char texto[MAX512];
    int dias;
    struct inf *prox;
};

struct fila {
    struct inf *inicio;
    struct inf *fim;
    int tamanho;
};

void requisita(char *titulo, char *texto);

struct inf *criaInf();

struct fila *inicializaFila();

int filaVazia(struct fila *f);

int validaNoticia(struct fila *f);

int insereNoticia(struct fila *f); 

void removeNoticia(struct fila *f);

void aumento(struct fila *f);

void imprimeEdicao(struct inf *noticia, int controle);

void edicao(struct fila *bn, struct fila *i);

void destroiFila(struct fila *f);