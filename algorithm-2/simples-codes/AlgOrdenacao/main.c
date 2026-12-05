#include <stdlib.h>
#include <stdio.h>
#include "ordena.h"


int main() {
	int *vetor;
	int tam;

	scanf("%d", &tam);
	vetor = malloc(tam * sizeof(int));

	for (int i = 0; i < tam; i++) {
		scanf("%d", &vetor[i]);
	}

	imprimeVetor(vetor, tam);
	//swap(vetor, 0, 3);
	imprimeVetor(vetor, tam);
	// printf("\n-------------------------------------------------------------------\n");
	// printf("MinVetor: %d \n", minimoVetor(vetor, 0, tam - 1));
	// printf("MinVetorRec: %d \n", minimoVetorRec(vetor, 0, tam - 1));
	// printf("\n-------------------------------------------------------------------\n");
	// printf("Resultado da soma: %d\n", somaVetRec(vetor, 0, tam - 1));
	// printf("Resultado da soma: %d\n", somaVetRecV2(vetor, 0, tam - 1));
	// printf("\n-------------------------------------------------------------------\n");
	// printf("BuscaSequencial posicao: %d\n", buscaSequencial(vetor, 0, tam - 1, 0));
	// printf("BuscaBinaria posicao: %d\n", buscaBinaria(vetor, 0, tam - 1, 4));
	// printf("\n-------------------------------------------------------------------\n");
	printf("Vetor ordenado:\n");
	// selectionSortRec(vetor, 0, tam - 1);
	// selectionSort(vetor, 0, tam - 1);
	// insertionSort(vetor, 0, tam - 1);
	// mergeSort(vetor, 0, tam - 1);
	// quickSort(vetor, 0, tam - 1);
	// heapSort(vetor, 1, tam);
	imprimeVetor(vetor, tam);
	printf("\n-------------------------------------------------------------------\n");


	free(vetor);
	return 0;
}

