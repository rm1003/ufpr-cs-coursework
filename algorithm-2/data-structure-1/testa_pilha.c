// ARQUIVO mainPilha.c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "pilha.h"

int main () {
	struct pilha *p = inicializaPilha();
	// aux = variavel auxiliar;
	// valor = variavel de valor a ser guardado;
	// i = iterador para loop.
	int aux, valor, i;
	
	// Loop para o usuario digitar os valores a serem colocados na pilha.
	printf("Digite o valor a ser colocado na pilha (maior que 0): ");
	scanf("%d", &valor);
	// se o valor de x menor que 0, entao ele para o loop.
	while (valor > 0) {
		push(p, valor);
		printf("Digite o valor a ser colocado na pilha (maior que 0): ");
		scanf("%d", &valor);
	}
	
	// Imprimindo o tamanho atual da pilha.
	printf("O tamanho atual da pilha: %d\n", tamanhoPilha(p));

	// Imprimindo o elemento do Topo.
	printf("Imprimindo o Topo da Pilha: ");
	imprimeTopo(p);
	printf("\n");

	// Loop para o ususrio decidir quantidade de elemento a ser removido.
	printf("Digite quantidade de elementos a ser removido: ");
	scanf("%d", &i);
	// Loop para quando i == 0.
	while (i--) {
		// Condicao para caso o pop devolver 0, entao a Pilha esta vazia.
		if (pop(p, &aux))
			printf("Elemento removido: %d\n", aux);
		else 
			printf("Nao deu certo na remocao.\n");
	}
	
	// Imprimindo o tamanho atual depois de todas as operacoes.
	printf("O tamanho atual da fila: %d\n", tamanhoPilha(p));
	
	// Imprimindo o elemento do Topo.
	printf("Imprimindo o Topo da Pilha: ");
	imprimeTopo(p);
	printf("\n");
	
	// Chamando a funcao destroiPilha para liberar memoria alocada.
	destroiPilha(p);
	return 0;
}

