#include <stdio.h>
#include "queue.h"

int queue_size (queue_t *queue) {

    if (!queue) return 0;

    int count = 1;
    // Conta quantidade de elementos na fila
    for (queue_t *aux = queue->next; aux != queue; aux = aux->next) 
        ++count;

    return count;
}

void queue_print (char *name, queue_t *queue, void print_elem (void*) ) {

    queue_t *aux;
    printf("%s: [", name);

    // Imprime os elementos da fila
    if (queue) {
        aux = queue;
        do {
            print_elem(aux);
            if ((aux = aux->next) != queue) printf(" ");
        } while (aux != queue);
    }

    printf("]\n");
    return;
}

int queue_append (queue_t **queue, queue_t *elem) {

    queue_t *last;

    // Erros que pode conter
    if (!queue) {
        fprintf(stderr ,"### ERRO: A fila deve existir\n");
        return -1;
    }
    if (!elem) {
        fprintf(stderr ,"### ERRO: O elemento deve existir\n");
        return -1;
    }
    if (elem->prev || elem->next) {
        fprintf(stderr ,"### ERRO: O elemento nao deve estar em outra fila\n");
        return -1;
    }

    // Fila vazia, inserindo no primeiro elemento
    if (!(*queue)) {
        (*queue) = elem->prev = elem->next = elem;
        return 0;
    }

    // Insercao do segundo adiante
    last = (*queue)->prev;

    last->next = elem;
    elem->prev = last;
    (*queue)->prev = elem;
    elem->next = (*queue);
        
    return 0;
}

int queue_remove (queue_t **queue, queue_t *elem) {

    queue_t *aux;
    int found = 0;

    // Erros que pode conter
    if (!queue) {
        fprintf(stderr ,"### ERRO: A fila deve existir\n");
        return -1;
    }
    if (!(*queue)) {
        fprintf(stderr ,"### ERRO: A fila nao deve estar vazia\n");
        return -1;
    }
    if (!elem) {
        fprintf(stderr ,"### ERRO: O elemento deve existir\n");
        return -1;
    }

    // Olhando se o elemento pertence a esta fila
    aux = (*queue);
    do {
        if (aux == elem) {
            found = 1;
            break;
        }
        aux = aux->next;
    } while (aux != (*queue));

    if (!found) {
        fprintf(stderr ,"### ERRO: O elemento deve pertencer a fila indicada\n");
        return -1;
    }

    // Removendo o elemento unico
    if ((*queue) == elem && elem->next == elem) {
        (*queue) = NULL;
        elem->prev = NULL;
        elem->next = NULL;
        return 0;
    }

    // Removendo outros elementos da fila
    elem->prev->next = elem->next;
    elem->next->prev = elem->prev;

    // Caso o removido seja o primeiro, desloca o inicio para proximo
    if ((*queue) == elem) (*queue) = elem->next;

    elem->prev = NULL;
    elem->next = NULL;

    return 0;
}
