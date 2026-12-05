// ARQUIVO mainFila.c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "fila.h"

int main () {
	struct fila *f = inicializaFila();
	// aux = variavel auxiliar;
	// valor = variavel valor a ser guardado;
	// i = iterador para loop.
	int aux, valor, i;
	
	// Loop para o usuario digitar os valores a serem colocados na fila.
	printf("Digite o valor a ser colocado na fila (maior que 0): ");
	scanf("%d", &valor);
	// se o valor de x menor que 0, entao ele para o loop.
	while (valor > 0) {
		enfileira(f, valor);
		printf("Digite o valor a ser colocado na fila (maior que 0): ");
		scanf("%d", &valor);
	}
	
	// Imprimindo o tamanho atual da fila.
	printf("O tamanho atual da fila: %d\n",	tamanhoFila(f));

	// Imprimindo o elemento do inicio.
	printf("Imprimindo o Inicio da Fila: ");
	imprimeInicioDaFila(f);
	printf("\n");

	// Imprimindo o elemento do fim.
	printf("Imprimindo o Final da Fila: "); 
	imprimeFimDaFila(f);
	printf("\n");

	// Loop para o ususrio decidir quantidade de elemento a ser removido.
	printf("Digite quantidade de elementos a ser removido: ");
	scanf("%d", &i);
	// Loop para quando i == 0.
	while (i--) {
		// Condicao para caso o desenfileira devolver 0, entao a Fila esta vazia.
		if (desenfileira(f, &aux))
			printf("Elemento removido: %d\n", aux);
		else 
			printf("Nao deu certo na remocao.\n");
	}
	
	// Imprimindo o tamanho atual depois de todas as operacoes.
	printf("O tamanho atual da fila: %d\n", tamanhoFila(f));
	
	// Imprimindo o elemento do inicio.
	printf("Imprimindo o Inicio da Fila: ");
	imprimeInicioDaFila(f);
	printf("\n");

	// Imprimindo o elemento do fim.
	printf("Imprimindo o Final da Fila: ");
	imprimeFimDaFila(f);
	printf("\n");

	// Chamando a funcao destroiFila para liberar memoria alocada.
	destroiFila(f);
	return 0;
}
