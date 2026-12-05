#include <stdlib.h>
#include <stdio.h>
#include "ordena.h"


// Função para troca de elementos
void swap (int *vetor, int ele1, int ele2) {
	int aux = vetor[ele1];
	vetor[ele1] = vetor[ele2];
	vetor[ele2] = aux;
	return;
}

// Função para achar mínimo do vetor e devolve o índice
int minimoVetor (int *vetor, int a, int b) {
	int menor = a;
	for (int i = 0; i < b + 1; i++) {
		if (vetor[i] < vetor[menor])
			menor = i;
	}
	return menor;
}

// Função recursiva para achar mínimo do vetor e devolve o índice
int minimoVetorRec (int *vetor, int a, int b) {
	int menor;
	if (a == b)
		return a;
	menor = minimoVetorRec(vetor, a, b - 1);
	if (vetor[b] < vetor[menor])
		return b;
	return menor;
}

// Função recursivo para somar os elementos
int somaVetRec (int *vetor, int a, int b) {
	if (a > b)
		return 0;
	return vetor[b] + somaVetRec(vetor, a, b - 1);
}

// Função recursivo logn para somar os elementos
int somaVetRecV2 (int *vetor, int a, int b) {
	int meio;
	if (a == b)
		return vetor[b];
	meio = (a + b) / 2;
	return somaVetRecV2(vetor, a, meio) + somaVetRecV2(vetor, meio + 1, b);
}

// Busca sequencial em um vetor
int buscaSequencial (int *vetor, int a, int b, int x) {
	if (a >= b)
		return -1;
	if (vetor[b] == x)
		return b;
	return buscaSequencial(vetor, a, b - 1, x);
}

// Busca Binária devolve posição que x deveria estar
int buscaBinaria (int *vetor, int a, int b, int x) {
	int meio;
	if (a > b)
		return a - 1;
	meio = (a + b) / 2;
	if (vetor[meio] > x)
		return buscaBinaria(vetor, a, meio - 1, x);
	return buscaBinaria(vetor, meio + 1, b, x);
}

// Selection Sort recursivo
void selectionSortRec (int *vetor, int a, int b) {
	if (a >= b)
		return;
	swap(vetor, a, minimoVetorRec(vetor, a, b));
	return selectionSortRec(vetor, a + 1, b);
}

// Selection Sort iterativo
void selectionSort (int *vetor, int a, int b) {
	for (int i = a; i < b; i++) {
		swap(vetor, i, minimoVetorRec(vetor, i, b));
	}
	return;
}

// Insertion Sort
// -----------------------------------------------------------------
void insere (int *vetor, int a, int b) {
	int posicao = buscaBinaria(vetor, a, b - 1, vetor[b]) + 1;
	int i = b;
	while (i > posicao) {
		swap(vetor, i - 1, i);
		i--;
	}
	return;
}
void insertionSort (int *vetor, int a, int b) {
	if (a >= b)
		return;
	insertionSort(vetor, a, b - 1);
	insere(vetor, a, b);
	return;
}
// -----------------------------------------------------------------

// Merge Sort recursivo
// -----------------------------------------------------------------
void copiar (int *vetor, int *aux, int a, int b) {
	for (int i = 0; i < b - a + 1; i++) {
		vetor[i] = aux[i];
	}
	return;
}
void intercala (int *vetor, int a, int b, int m) {
	int *aux;
	aux = malloc((b - a + 1) * sizeof(int));
	int i, j, n, p, k;
	if (a >= b)
		return;
	k = 0;
	i = a;
	j = m + 1;
	n = b - a + 1;
	while (k <= n) {
		if ((i <= m && vetor[i] <= vetor[j]) || j > b) {
			p = i;
			i++;
		} else {
			p = j;
			j++;
		}
		aux[k] = vetor[p];
		k++;
	}
	imprimeVetor(aux, b - a);
	copiar(vetor, aux, a, b);
	free(aux);
	return;
}
void mergeSort (int *vetor, int a, int b) {
	int meio;
	if (a >= b)
		return;
	meio = (a + b) / 2;
	mergeSort(vetor, a, meio);
	mergeSort(vetor, meio + 1, b);
	return intercala(vetor, a, b, meio);
}
// -----------------------------------------------------------------

// Quick Sort recursivo
// -----------------------------------------------------------------
int particiona (int *vetor, int a, int b, int x) {
	if (a > b)
		return b;
	int m = particiona(vetor, a, b - 1, x);
	if (vetor[b] <= x) {
		m++;
		swap(vetor, m, b);
	}
	return m;
}
void quickSort (int *vetor, int a, int b) {
	if (a >= b)
		return;
	int m = particiona(vetor, a, b, vetor[b]);
	quickSort(vetor, a, m - 1);
	quickSort(vetor, m + 1, b);
	return;
}
// -----------------------------------------------------------------

// Heap Sort recursivo
// -----------------------------------------------------------------
int maiorFilho (int *vetor, int a, int b) {
	int maior, esquerda, direita;
	maior = a;
	esquerda = 2 * a;
	if (esquerda <= b) {
		if (vetor[esquerda] > vetor[maior])
			maior = esquerda;
		direita = esquerda + 1;
		if (direita <= b && (vetor[direita] > vetor[maior]))
			maior = direita;
	}
	return maior;
}
void concertaHeap (int *vetor, int a, int b) {
	int maior = maiorFilho(vetor, a, b);
	if (maior != a) {
		swap(vetor, maior, a);
		concertaHeap(vetor, maior, b);
	}
}
void montaHeap (int *vetor, int tam) {
	int r = tam / 2;
	while (r >= 1) {
		concertaHeap(vetor, r, tam);
		r--;
	}
}
void heapSort (int *vetor, int a, int b) {
	montaHeap(vetor, b);
	int k = b;
	while (k > 1) {
		swap(vetor, a, k);
		k--;
		concertaHeap(vetor, a, k);
	}
}
// -----------------------------------------------------------------

// Função para imprimir os elementos do vetor
void imprimeVetor (int *vetor, int tam) {
	if (tam == 0)
		return;

	printf("-------------------------------------------------------------------\n");
	for (int i = 0; i < tam; i++) {
		printf("%d ", vetor[i]);
	}
	printf("\n-------------------------------------------------------------------\n");
	return;
}
