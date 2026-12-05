#include <stdlib.h>
#include <stdio.h>

struct item {
    char l;
    struct item *prox;
    struct item *ant;
};

struct deque {
    struct item *inicio;
    struct item *fim;
    int tam;
};

struct item *criaItem(char c);

struct deque *inicializaDeque();

int dequeVazia(struct deque *d);

int verificaPal(struct deque *d);

int insereInicio(struct deque *d, char c);

int insereFim(struct deque *d, char c);

int removeInicio(struct deque *d, char *c);

int removeFim(struct deque *d, char *c);

void tamanho(struct deque *d);

void destroiDeque(struct deque *d);