#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <omp.h>

int N = 0;
// int *col, *diag1, *diag2, *sol;
int **col, **diag1, **diag2, **sol;

void searchP(int *col, int *diag1, int *diag2, int *sol, int r)
{
    if (r == N)
    {
#pragma omp critical
        {
            printf("SOLUTION:");
            for (int i = 0; i < N; ++i)
            {
                printf(" (%d,%d)", (i + 1), (sol[i] + 1));
            }
            printf("\n");
        }
        return;
    }

    for (int c = 0; c < N; ++c)
    {
        if (col[c] || diag1[r + c] || diag2[r - c + (N - 1)])
            continue;
        col[c] = diag1[r + c] = diag2[r - c + (N - 1)] = 1;
        sol[r] = c;
        searchP(col, diag1, diag2, sol, r + 1);
        col[c] = diag1[r + c] = diag2[r - c + (N - 1)] = 0;
    }
}

void startP(int i)
{
    int ID = omp_get_thread_num();
    sol[ID][0] = i;
    col[ID][i] = diag1[ID][i] = diag2[ID][-i + (N - 1)] = 1;
    searchP(col[ID], diag1[ID], diag2[ID], sol[ID], 1);
}

void back()
{
    int threads = 1;
#pragma omp parallel
    {
#pragma omp single
        {
            threads = omp_get_num_threads();
            col = calloc((threads), sizeof(int *));
            diag1 = calloc((threads), sizeof(int *));
            diag2 = calloc((threads), sizeof(int *));
            sol = calloc((threads), sizeof(int *));
        }

#pragma omp for
        for (int i = 0; i < threads; ++i)
        {
            col[i] = calloc((2 * N), sizeof(int));
            diag1[i] = calloc((2 * N), sizeof(int));
            diag2[i] = calloc((2 * N), sizeof(int));
            sol[i] = calloc((2 * N), sizeof(int));
        }

#pragma omp for
        for (int i = 0; i < N; ++i)
        {
            startP(i);
        }

#pragma omp for
        for (int i = 0; i < threads; ++i)
        {
            free(col[i]);
            free(diag1[i]);
            free(diag2[i]);
            free(sol[i]);
        }
#pragma omp barrier
#pragma omp single
        {
            free(col);
            free(diag1);
            free(diag2);
            free(sol);
        }
    }
}

// void search(int r)
// {
//     if (r == N)
//     {
//         printf("SOLUTION:");
//         for (int i = 0; i < N; ++i)
//         {
//             printf(" (%d,%d)", (i + 1), (sol[i] + 1));
//         }
//         printf("\n");
//         return;
//     }

//     for (int c = 0; c < N; ++c)
//     {
//         if (col[c] || diag1[r + c] || diag2[r - c + (N - 1)])
//             continue;
//         col[c] = diag1[r + c] = diag2[r - c + (N - 1)] = 1;
//         sol[r] = c;
//         search(r + 1);
//         col[c] = diag1[r + c] = diag2[r - c + (N - 1)] = 0;
//     }
// }

int main()
{
    int r;
    r = scanf("%d", &N);

    // col = calloc((2 * N), sizeof(int));
    // diag1 = calloc((2 * N), sizeof(int));
    // diag2 = calloc((2 * N), sizeof(int));
    // sol = calloc((2 * N), sizeof(int));

    back();

    return 0;
}