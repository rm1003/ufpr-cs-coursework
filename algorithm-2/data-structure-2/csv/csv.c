#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 101

int main() {
    char string[MAX];
    int x = 1;
    scanf("%[^\n]", string);
    printf("--%d-- ", x);
    x++;
    for (int i = 0; i < strlen(string); i++) {
        if (string[i] == ',') {
            printf("\n--%d-- ", x);
            x++;
        } else {
            printf("%c", string[i]);
        }
    } 
    printf("\n");

    return 0;
}