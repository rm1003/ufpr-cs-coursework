#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define STRMAX 11

struct info {
    char id[STRMAX];
    int hacking;
    int criminalidade;
};
typedef struct info info;


int main() {
    FILE *file = fopen("citizens.bin", "rb");
    if (file == NULL) {
        perror("Erros\n");
        return 1;
    }

    info *fileInfo = (info*) malloc(sizeof(info));
    double media;
    int t_citizens, th_skills, hc_count;
    t_citizens = th_skills = hc_count = 0;

    while(fread(fileInfo, sizeof(info), 1, file) == 1) {
        t_citizens++;
        printf("ID cidadao = %s -- Nivel Habilidade = %d -- Crimi = %d -- \n", fileInfo->id, fileInfo->hacking, fileInfo->criminalidade);
        th_skills += fileInfo->hacking;
        if (fileInfo->criminalidade > 5) hc_count++;
    }

    media = th_skills / (double)t_citizens;
    printf("Qtd_Cidadaos = %d\n", t_citizens);
    printf("Media das habilidades = %.2f\n", media);
    printf("N com ciminalidade acima de 5 = %d\n", hc_count);

    free(fileInfo);
    fclose(file);
    return 0;
}