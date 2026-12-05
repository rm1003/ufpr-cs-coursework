#include <stdbool.h>

struct item {
    int valor;
    struct item *anterior;
    struct item *proximo;
};

/* Lista Duplamente Encadeada */
struct listaDE {
    struct item *cabeca;
    struct item *cauda;
    int tamanho;
};

// Cria o item
struct item *criaItem(int valor);

// Inicializa a lista duplamente encadeada
struct listaDE *inicializaLDE();

// Testa se a lista está vazia
bool listaVazia(struct listaDE *l);

// Insere o elemento na cabeça
int insereCabeca(struct listaDE *l, int x);

// Insere o elemento na cauda
int insereCauda(struct listaDE *l, int x);

// Insere o elemento na lista deixando ordenado
int insereOrdenado(struct listaDE *l, int x);

// Remove o elemento da cabeça, devolvendo o elemento removido
int removeCabeca(struct listaDE *l, int *dado);

// Remove o elemento da cauda, devolvendo o elemento removido
int removeCauda(struct listaDE *l, int *dado);

// Remove o item que está na lista
int removeItem(struct listaDE *l, int valor);

// Imprime o elemento da cabeça
void imprimeCabeca(struct listaDE *l);

// Imprime o elemento da cauda
void imprimeCauda(struct listaDE *l);

// Imprime a lista duplamente encadeada
void imprimeLDE(struct listaDE *l);

// Devovle o tamanho da lista duplamente encadeada
int tamanhoLDE(struct listaDE *l);

// Destroi a lista duplamente encadeada
void destroiLDE(struct listaDE *l);
