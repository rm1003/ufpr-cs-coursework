// ARQUIVO lista_simples.h
#include <stdbool.h>

struct item {
	int valor;
	struct item *prox;
};

struct lista {
	int tamanho;
	struct item *cabeca;
};

struct item *criaItem(int valor);

struct lista *inicializaLista();

bool listaVazia(struct lista *l);

int tamanho(struct lista *l);

void insereOrdenado(struct lista *l, int x);

void removeElemento(struct lista *l, int x);

void destroiLista(struct lista *l);

void imprimeLista(struct lista *l);

