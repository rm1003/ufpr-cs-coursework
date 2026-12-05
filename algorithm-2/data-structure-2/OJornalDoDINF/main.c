#include <stdlib.h>
#include <stdio.h>
#include "noticia.h"

int main() {
    struct fila *breakingNews, *informe;
    int n, tipo, qtd_noticia;
    
    breakingNews = inicializaFila();
    informe = inicializaFila();

    while (1) {
        printf("Digite a opção desejavel:\n");
        printf("(1)Cadastrar noticia\n");
        printf("(2)Fechar edicao\n");
        printf("(3)Sair\n");
        scanf("%d", &n);

        if (n == 1) {
            printf("Digite a quantidade de noticias para cadastro:\n");
            scanf("%d", &qtd_noticia);
            while (qtd_noticia--) {
                printf("Que tipo de noticia quer cadastrar:\n");
                printf("(1)Breaking News\n");
                printf("(2)Informes\n");
                scanf("%d", &tipo);
                if (tipo == 1) {
                    insereNoticia(breakingNews);
                    printf("\n");
                } else if (tipo == 2) {
                    insereNoticia(informe);
                    printf("\n");
                } else {
                    printf("Número errado, repita.\n");
                    qtd_noticia++;
                }
            }
        } else if (n == 2) {
            edicao(breakingNews, informe);
            aumento(breakingNews);
            aumento(informe);
        } else if (n == 3) {
            break;
        }
    }

    destroiFila(breakingNews);
    destroiFila(informe);

    return 0;
}