#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <omp.h>

int N = 0;
int **col, **diag1, **diag2, **sol;

typedef struct {
    int *solution;
} Solution;

Solution *all_solutions = NULL;
int solution_count = 0;
int max_solutions = 0;

int compare_solutions(const void *a, const void *b) {
    const Solution *sa = (const Solution *)a;
    const Solution *sb = (const Solution *)b;
    for (int i = 0; i < N; i++) {
        if (sa->solution[i] != sb->solution[i]) {
            return sa->solution[i] - sb->solution[i];
        }
    }
    return 0;
}

void searchP(int col, int diag1, int diag2, int *sol, int r)
{
    if (r == N)
    {
#pragma omp critical
        {
            if (solution_count >= max_solutions) {
                max_solutions = (max_solutions == 0) ? 1024 : max_solutions * 2;
                all_solutions = realloc(all_solutions, max_solutions * sizeof(Solution));
            }
            all_solutions[solution_count].solution = malloc(N * sizeof(int));
            memcpy(all_solutions[solution_count].solution, sol, N * sizeof(int));
            solution_count++;
        }
        return;
    }

    int valid = ~(col | diag1 | diag2) & ((1 << N) - 1);

    while (valid) {
        // posicao valida
        int column = __builtin_ctz(valid);
        valid ^= (1 << column); // remove essa posicao
        sol[r] = column;
        int new_col = col | (1 << column);
        int new_diag1 = (diag1 | (1 << column)) << 1;
        int new_diag2 = (diag2 | (1 << column)) >> 1;
        searchP(new_col, new_diag1, new_diag2, sol, r + 1);
    }
}

void startP()
{
    #pragma omp parallel
    {
        int *local_sol = malloc(N * sizeof(int));

        #pragma omp for schedule(auto)
        for (int fc = 0; fc < N; ++fc) {
            local_sol[0] = fc;
            
            int initial_col = (1 << fc);
            int initial_diag1 = (1 << fc) << 1;
            int initial_diag2 = (1 << fc) >> 1;
            
            searchP(initial_col, initial_diag1, initial_diag2, local_sol, 1);
        }
        
        free(local_sol);
    }
}

void back()
{
    int threads = 1;
    all_solutions = NULL;
    solution_count = 0;
    max_solutions = 0;

    startP();

    qsort(all_solutions, solution_count, sizeof(Solution), compare_solutions);
    for (int i = 0; i < solution_count; i++) {
        printf("SOLUTION:");
        for (int j = 0; j < N; j++) {
            printf(" (%d,%d)", (j + 1), (all_solutions[i].solution[j] + 1));
        }
        printf("\n");
    }
    
    for (int i = 0; i < solution_count; i++) {
        free(all_solutions[i].solution);
    }
    free(all_solutions);
}

int main()
{
    int r;
    r = scanf("%d", &N);

    back();

    return 0;
}