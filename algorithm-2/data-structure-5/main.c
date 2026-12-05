#include <stdio.h>
#include <stdlib.h>
#include "lista_simples.h"

int main() {
	struct lista *l = inicializaLista();
	int x;
	scanf("%d", &x);
	while (x > 0) {
		insereOrdenado(l, x);
		printf("--%d--\n", tamanho(l));
		imprimeLista(l);
		printf("\n--------------------\n");
		scanf("%d", &x);
	}
	printf("--%d--\n", tamanho(l));

	scanf("%d", &x);
	while (x > 0) {
		removeElemento(l, x);
		printf("--%d--\n", tamanho(l));
		imprimeLista(l);
		printf("\n--------------------\n");
		scanf("%d", &x);
	}
	printf("--%d--\n", tamanho(l));

	destroiLista(l);
	return 0;
}

