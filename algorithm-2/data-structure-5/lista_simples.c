// ARQUIVO lista_simples.c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "lista_simples.h"

struct item *criaItem(int valor) {
	struct item *novoItem;
	novoItem = malloc(sizeof(struct item));

	if (novoItem == NULL)
		return NULL;

	novoItem->valor = valor;
	novoItem->prox = NULL;
	return novoItem;
}

struct lista *inicializaLista() {
	struct lista *novaLista;
	novaLista = malloc(sizeof(struct lista));

	if (novaLista == NULL)
		return NULL;

	novaLista->tamanho = 0;
	novaLista->cabeca = NULL;
	return novaLista;
}

bool listaVazia(struct lista *l) {
	if (l->cabeca == NULL)
		return 1;
	return 0;
}

int tamanho(struct lista *l) {
	return l->tamanho;
}

void insereOrdenado(struct lista *l, int x) {
	struct item *aux = l->cabeca;
	struct item *novoItem, *ant;
	ant = NULL;
	novoItem = criaItem(x);

	while (aux != NULL && aux->valor < x) {
		ant = aux;
		aux = aux->prox;
	}

	if (ant == NULL) {
		l->cabeca = novoItem;
		novoItem->prox = aux;
	} else {
		novoItem->prox = ant->prox;
		ant->prox = novoItem;
	}
	l->tamanho++;
	return;
}

void removeElemento(struct lista *l, int x) {
	struct item *aux = l->cabeca;
	struct item *ant;
	
	if (listaVazia(l)) {
		return;
	} else {
		ant = NULL;
		while (aux != NULL && aux->valor != x) {
			ant = aux;
			aux = aux->prox;
		}

		if (ant == NULL) {
			l->cabeca = aux->prox;
			free(aux);
		} else {
			ant->prox = aux->prox;
			free(aux);
		}
		l->tamanho--;
	}
	return;
} 

void destroiLista(struct lista *l) {
	struct item *aux;
	if (!listaVazia(l)) {
		while (l->cabeca) {
			aux = l->cabeca;
			l->cabeca = l->cabeca->prox;
			free(aux);
		}
	}
	free(l);
}

void imprimeLista(struct lista *l) {
	struct item *aux;
	if (listaVazia(l)) {
		printf("Lista Vazia.\n");
	} else {
		for (aux = l->cabeca; aux != NULL; aux = aux->prox) {
			printf("%d ", aux->valor);
		}
	}
	return;
}
