


// Função para troca de elementos
void swap (int *vetor, int ele1, int ele2);

// Função para achar mínimo do vetor e devolve o índice
int minimoVetor (int *vetor, int a, int b);

// Função recursiva para achar mínimo do vetor e devolve o índice
int minimoVetorRec (int *vetor, int a, int b);

// Função recursivo para somar os elementos
int somaVetRec (int *vetor, int a, int b);

// Função recursivo logn para somar os elementos
int somaVetRecV2 (int *vetor, int a, int b);

// Busca sequencial em um vetor
int buscaSequencial (int *vetor, int a, int b, int x);

// Busca Binária devolve posição que x deveria estar
int buscaBinaria (int *vetor, int a, int b, int x);

// Selection Sort recursivo
void selectionSortRec (int *vetor, int a, int b);

// Selection Sort iterativo
void selectionSort (int *vetor, int a, int b);

// Insertion Sort recursivo
// -----------------------------------------------------------------
void insere (int *vetor, int a, int b);
void insertionSort (int *vetor, int a, int b);
// -----------------------------------------------------------------

// Merge Sort recursivo
// -----------------------------------------------------------------
void copiar (int *vetor, int *aux, int a, int b);
void intercala (int *vetor, int a, int b, int m);
void mergeSort (int *vetor, int a, int b);
// -----------------------------------------------------------------

// Quick Sort recursivo
// -----------------------------------------------------------------
int particiona (int *vetor, int a, int b, int x);
void quickSort (int *vetor, int a, int b);
// -----------------------------------------------------------------

// Heap Sort recursivo
// -----------------------------------------------------------------
int maiorFilho (int *vetor, int a, int b);
void concertaHeap (int *vetor, int a, int b);
void montaHeap (int *vetor, int tam);
void heapSort (int *vetor, int a, int b);
// -----------------------------------------------------------------

// Função para imprimir os elementos do vetor
void imprimeVetor (int *vetor, int tam);
