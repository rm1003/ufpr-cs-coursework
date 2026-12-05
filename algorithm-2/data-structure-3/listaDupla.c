// Arquivo listaDupla.c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "listaDupla.h"

// Cria um item novo
struct item *criaItem(int valor) {
    struct item *novoItem;
    // Aloca memoria para item novo
    novoItem = malloc(sizeof(struct item));

    // Testa se foi alocado corretamente a memoria
    if (novoItem == NULL)
        return NULL;

    // Os valores que os ponteiros recebem
    novoItem->valor = valor;
    novoItem->anterior = NULL;
    novoItem->proximo = NULL;
    // Devolve o item criado
    return novoItem;
}

// Inicia a lista duplamente encadeada
struct listaDE *inicializaLDE() {
    struct listaDE *novaLista;
    // Aloca memoria para lista
    novaLista = malloc(sizeof(struct listaDE));

    // Testa se foi alocado corretamente a memoria
    if (novaLista == NULL)
        return NULL;

    // Os valores que os ponteiros recebem 
    novaLista->cabeca = NULL;
    novaLista->cauda = NULL;
    novaLista->tamanho = 0;
    // Devolve a lista criada
    return novaLista;
}

// Funcao para verificar se a lista esta vazia
bool listaVazia(struct listaDE *l) {
    if (l->tamanho == 0)
        return 1;
    return 0;
}

// Funcao para inserir o elemento na cabeca
int insereCabeca(struct listaDE *l, int x) {
    struct item *novoItem, *aux;
    // Cria novo item
    novoItem = criaItem(x);

    // Condicao para verificar se a lista esta vazia
    if (listaVazia(l)) {
        l->cabeca = novoItem;
        l->cauda = novoItem;
    } else {
        // A logica fica: ligar o novo item na lista com o ponteiro proximo e ligar a lista no novo item
        // aux = auxiliar recebe elemento da cabeca antes de inserir
        aux = l->cabeca;
        l->cabeca = novoItem;
        novoItem->proximo = aux;
        aux->anterior = novoItem;
    }
    l->tamanho++;
    return 0;
}

// Funcao para inserir o elemento na cauda
int insereCauda(struct listaDE *l, int x) {
    struct item *novoItem, *aux;
    // Cria novo item
    novoItem = criaItem(x);

    // Condicao para verificar se a lista esta vazia
    if (listaVazia(l)) {
        l->cauda = novoItem;
        l->cabeca = novoItem;
    } else {
        // aux = auxiliar recebe elemento da cabeca antes de inserir
        // A logica fica: ligar a lista no novo item e o ponteiro anterior do item liga na lista
        aux = l->cauda;
        aux->proximo = novoItem;
        novoItem->anterior = aux;
        l->cauda = novoItem;
    }
    l->tamanho++;
    return 0;
}

// Funcao para inserir o elemento ordenado
int insereOrdenado(struct listaDE *l, int x) {
    struct item *aux = l->cabeca;
    struct item *novoItem;

    // Condicao para verificar se a lista esta vazia
    if (listaVazia(l)) {
        // Cria o item novo
        novoItem = criaItem(x);
        l->cabeca = novoItem;
        l->cauda = novoItem;
        l->tamanho++;
    } else {
        // Dois casos especiais, caso o valor esta na cabeca ou na cauda
        if (l->cabeca->valor >= x) {
            // Chamando a funcao insereCabeca para inserir na cabeca
            insereCabeca(l, x);
        } else if (l->cauda->valor <= x) {
            // Chamando a funcao insereCauda para inserir na cauda
            insereCauda(l, x);
        } else {
            // Caso o valor nao esteja nem na cabeca nem na cauda
            novoItem = criaItem(x);
            // Loop para achar a posicao que o elemento deve ficar
            while (aux->proximo != NULL && aux->proximo->valor < x) {
                aux = aux->proximo;
            }
            // A logica comeca a ligacao dos ponteiros do novoItem para nao perder a lista
            // Ponteiro proximo do novoItem aponta para o proximo item do aux
            novoItem->proximo = aux->proximo;
            // O ponteiro anterior do proximo item liga no novoItem
            aux->proximo->anterior = novoItem;
            novoItem->anterior = aux;
            aux->proximo = novoItem;
            l->tamanho++;
        }
    }
    return 1;
}

// Funcao para remover o elemento da cabeca
int removeCabeca(struct listaDE *l, int *dado) {
    struct item *aux;

    // Condicao para verificar se a lista esta vazia
    if (listaVazia(l)) {
        return 0;
    } else {
        // auxiliar recebe o elemento da cabeca
        aux = l->cabeca;
        *dado = aux->valor;

        // Condicao caso a lista tenha apenas um elemento
        if (l->tamanho == 1) {
            // Libera memoria do item
            free(aux);
            l->tamanho--;
            return 1;
        }
        // Caso a lista tenha mais de um elemento
        // O ponteiro da cabeca recebe o proximo item
        l->cabeca = aux->proximo;
        aux->proximo->anterior = NULL;
        l->tamanho--;
        // Libera memoria do item
        free(aux);
        return 1;
    }
}

// Funcao para remover o elemento da cauda
int removeCauda(struct listaDE *l, int *dado) {
    struct item *aux;

    // Condicao para verificar se a lista esta vazia
    if (listaVazia(l)) {
        return 0;
    } else {
        // auxiliar recebe o elemento da cauda
        aux = l->cauda;
        *dado = aux->valor;

        // Condicao caso a lista tenha apenas um elemento
        if (l->tamanho == 1) {
            // Libera memoria do item
            free(aux);
            l->tamanho--;
            return 1;
        }
        // Caso a lista tenha mais de um elemento
        // O ponteiro da cauda recebe o elemento anterior
        l->cauda = aux->anterior;
        aux->anterior->proximo = NULL;
        l->tamanho--;
        // Libera memoria do item
        free(aux);
        return 1;
    }
}

// Funcao para remover elemento em qualquer lugar da lista
int removeItem(struct listaDE *l, int valor) {
    struct item *aux = l->cabeca;
    int dado;

    // Condicao para verificar se a lista esta vazia
    if (listaVazia(l)) {
        return 0;
    } else {
        // Dois casos especiais, caso o elemento esta na cabeca ou na cauda
        if (l->cabeca->valor == valor) {
            // Chamando a funcao removeCabeca para o elemento na cabeca
            removeCabeca(l, &dado);
        } else if (l->cauda->valor == valor) {
            // Chamando a funcao removeCauda para o elemento na cauda
            removeCauda(l, &dado);
        } else {
            // Loop para achar a posicao que o elemento esta
            while (aux != NULL && aux->valor != valor) {
                aux = aux->proximo;
            }
            // Verificando se nao achou o elemento
            if (aux == NULL) {
                return 0;
            }
            // Caso achar o elemento, ligando os ponteiros de forma que libere o elemento
            // aux = o endereco do elemento, o ponteiro do elemento anterior liga no proximo do aux
            aux->anterior->proximo = aux->proximo;
            // O ponteiro do anterior do proximo elemento liga no anterior do aux
            aux->proximo->anterior = aux->anterior;
            l->tamanho--;
            // Libera memoria do item
            free(aux);
        }
    }
    return 1;
}

// Funcao para imprimir elemento da cabeca
void imprimeCabeca(struct listaDE *l) {
    // Condicao para verificar se a lista esta vazia
    if (listaVazia(l)) {
        return;
    } else {
        printf("%d\n", l->cabeca->valor);
    }
    return;
}

// Funcao para imrpimir elemento da cauda
void imprimeCauda(struct listaDE *l) {
    // Condicao para verificar se a lista esta vazia
    if (listaVazia(l)) {
        return;
    } else {
        printf("%d\n", l->cauda->valor);
    }
    return;
}

// Funcao para imprimir a lista inteira
void imprimeLDE(struct listaDE *l) {
    struct item *aux;
    // aux = auxiliar recebe o elemento da cabeca
    aux = l->cabeca;
    // Condicao para verificar se a lista esta vazia
    if (listaVazia(l)) {
        return;
    } else {
        // Loop para imprimir os elementos
        while (aux != NULL) {
            printf("%d ", aux->valor);
            aux = aux->proximo; 
        }
    }
    return;
}

// Funcao para devolver o tamanho da lista
int tamanhoLDE(struct listaDE *l) {
    return l->tamanho;
}

// Funcao para destruir a lista criada
void destroiLDE(struct listaDE *l) {
    struct item *aux;
    // Loop para quando o tamanho da lista igual a 0
    while (l->tamanho--) {
        // auxiliar recebe cabeca
        aux = l->cabeca;
        // cabeca muda para proximo item
        l->cabeca = l->cabeca->proximo;
        // Libera memoria do item
        free(aux);
    }
    // Libera memoria da lista
    free(l);
    return;
}
