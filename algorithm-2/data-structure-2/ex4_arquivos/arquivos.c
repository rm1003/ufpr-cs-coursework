#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 101

struct nodo {
    char word[MAX];
    int frequency;
    struct nodo *next;
};
typedef struct nodo nodo;

struct lista {
    struct nodo *primeiro;
    struct nodo *ultimo;
};
typedef struct lista lista;

lista *criaLista() {
    lista *l = (lista*) malloc(sizeof(lista));
    if (l == NULL) return NULL;

    l->primeiro = NULL;
    l->ultimo = NULL;
    return l;
}

nodo *criaNodo (char *word) {
    nodo *aux = (nodo*) malloc(sizeof(nodo));
    if (aux == NULL) return NULL;

    strcpy(aux->word, word);
    aux->frequency = 1;
    aux->next = NULL;
    return aux;
}

void verify_word (char *word, lista *head) {
    nodo *aux, *tmp;

    aux = head->primeiro;
    while ((aux != NULL) && ((strcmp(aux->word, word)) != 0)) {
        aux = aux->next;
    }

    if(head->primeiro == NULL) {
        tmp = criaNodo(word);
        head->primeiro = tmp;
        head->ultimo = tmp;
        return;
    }

    if (aux != NULL) {
        aux->frequency++;   
    } else {
        tmp = criaNodo(word);
        head->ultimo->next = tmp;
        head->ultimo = tmp;
    }
    return;
}

void print_max (lista *head) {
    nodo *aux = head->primeiro;
    nodo *tmp;
    int maior = 0;
    while(aux != NULL) {
        if (maior <= aux->frequency) {
            maior = aux->frequency;
            tmp = aux;
        }
        aux = aux->next;
        // printf("%s\n", aux->word);
        // aux = aux->next;
    }
    if (tmp != NULL)
        printf("%d--%s\n", maior, tmp->word);
}

void destroi(lista *head) {
    nodo *aux = head->primeiro;
    nodo *tmp;
    while(aux != NULL) {
        tmp = aux->next;
        free(aux);
        aux = tmp;
    }
    free(head);
}

int main() {
    FILE *file = fopen("RobinHood.txt", "r+");
    if (!file) {
        perror("Error\n");
        return 1;
    }

    lista *tmp = criaLista();
    char word[MAX];

    // int x;

    while(!feof(file)) {
        fscanf(file, "%s" ,word);
        // printf("%d\n", x++);
        verify_word(word, tmp);
    }
    print_max(tmp);

    fclose(file);
    destroi(tmp);
    return 0;
}