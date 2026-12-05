//
// gerador_entrada.c
// Gerador de entradas para o solver tridiagonal
//

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <stdint.h>

void gerar_entrada_simples(int p) {
    int n = 1 << p;
    printf("%d\n", p);
    
    // Vetor a (subdiagonal) - preenche com -1, exceto a[0] = 0
    for (int i = 0; i < n; i++) {
        if (i == 0) printf("0.0");
        else printf("-1.0");
        if (i < n-1) printf(" ");
    }
    printf("\n");
    
    // Vetor b (diagonal) - preenche com 4 para diagonal dominante
    for (int i = 0; i < n; i++) {
        printf("4.0");
        if (i < n-1) printf(" ");
    }
    printf("\n");
    
    // Vetor c (superdiagonal) - preenche com -1, exceto c[n-1] = 0
    for (int i = 0; i < n; i++) {
        if (i == n-1) printf("0.0");
        else printf("-1.0");
        if (i < n-1) printf(" ");
    }
    printf("\n");
    
    // Vetor d (lado direito) - calculado para ter solução conhecida x_i = 1.0
    for (int i = 0; i < n; i++) {
        double valor;
        if (i == 0) valor = 4.0 - 1.0;           // b0*x0 + c0*x1 = 4*1 -1*1 = 3
        else if (i == n-1) valor = -1.0 + 4.0;   // a_{n-1}*x_{n-2} + b_{n-1}*x_{n-1} = -1*1 + 4*1 = 3
        else valor = -1.0 + 4.0 - 1.0;           // a_i*x_{i-1} + b_i*x_i + c_i*x_{i+1} = -1 + 4 -1 = 2
        
        printf("%.6f", valor);
        if (i < n-1) printf(" ");
    }
    printf("\n");
}

void gerar_entrada_aleatoria(int p) {
    int n = 1 << p;
    srand(time(NULL));
    
    printf("%d\n", p);
    
    // Vetor a (subdiagonal)
    for (int i = 0; i < n; i++) {
        if (i == 0) printf("0.0");
        else printf("%.6f", (double)rand()/RAND_MAX * 0.5);
        if (i < n-1) printf(" ");
    }
    printf("\n");
    
    // Vetor b (diagonal) - garante diagonal dominante
    for (int i = 0; i < n; i++) {
        printf("%.6f", 2.0 + (double)rand()/RAND_MAX * 1.0);
        if (i < n-1) printf(" ");
    }
    printf("\n");
    
    // Vetor c (superdiagonal)
    for (int i = 0; i < n; i++) {
        if (i == n-1) printf("0.0");
        else printf("%.6f", (double)rand()/RAND_MAX * 0.5);
        if (i < n-1) printf(" ");
    }
    printf("\n");
    
    // Vetor d (lado direito) - valores aleatórios
    for (int i = 0; i < n; i++) {
        printf("%.6f", (double)rand()/RAND_MAX * 10.0);
        if (i < n-1) printf(" ");
    }
    printf("\n");
}

void gerar_entrada_solucao_conhecida(int p) {
    int n = 1 << p;
    printf("%d\n", p);
    
    // Vetor a (subdiagonal)
    for (int i = 0; i < n; i++) {
        if (i == 0) printf("0.0");
        else printf("-0.5");
        if (i < n-1) printf(" ");
    }
    printf("\n");
    
    // Vetor b (diagonal) - diagonal dominante
    for (int i = 0; i < n; i++) {
        printf("3.0");
        if (i < n-1) printf(" ");
    }
    printf("\n");
    
    // Vetor c (superdiagonal)
    for (int i = 0; i < n; i++) {
        if (i == n-1) printf("0.0");
        else printf("-0.5");
        if (i < n-1) printf(" ");
    }
    printf("\n");
    
    // Vetor d (lado direito) - calculado para solução senoidal x_i = sin(2πi/n)
    for (int i = 0; i < n; i++) {
        double x_prev = (i == 0) ? 0.0 : sin(2.0 * M_PI * (i-1) / n);
        double x_curr = sin(2.0 * M_PI * i / n);
        double x_next = (i == n-1) ? 0.0 : sin(2.0 * M_PI * (i+1) / n);
        
        double d_val = 0.0;
        if (i > 0) d_val += -0.5 * x_prev;
        d_val += 3.0 * x_curr;
        if (i < n-1) d_val += -0.5 * x_next;
        
        printf("%.10f", d_val);
        if (i < n-1) printf(" ");
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Uso: %s <p> <tipo>\n", argv[0]);
        fprintf(stderr, "  p: potência de 2 (dimensão = 2^p)\n");
        fprintf(stderr, "  tipo: 1=simples, 2=aleatório, 3=solução conhecida\n");
        fprintf(stderr, "Exemplo: %s 10 1 > entrada.txt\n");
        return 1;
    }
    
    int p = atoi(argv[1]);
    int tipo = atoi(argv[2]);
    
    if (p < 1 || p > 20) {
        fprintf(stderr, "Erro: p deve estar entre 1 e 20\n");
        return 1;
    }
    
    if (tipo < 1 || tipo > 3) {
        fprintf(stderr, "Erro: tipo deve ser 1, 2 ou 3\n");
        return 1;
    }
    
    switch (tipo) {
        case 1:
            gerar_entrada_simples(p);
            break;
        case 2:
            gerar_entrada_aleatoria(p);
            break;
        case 3:
            gerar_entrada_solucao_conhecida(p);
            break;
    }
    
    return 0;
}