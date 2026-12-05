# include <stdio.h>
# include <stdlib.h>

int N = 0;

void SolveProblem(int n) {
    
    int *solution = malloc(n * sizeof(int));
    int *col = calloc(n, sizeof(int));
    int *diag1 = calloc(2*n, sizeof(int));
    int *diag2 = calloc(2*n, sizeof(int));
    int *stack = malloc(n * sizeof(int));

    int stack_top = -1;
    int current_row = 0;
    int current_col = 0;

    while (current_row >= 0) {
        int placed_q = 0;
        int row_plus_n = current_row + n;

        for (; current_col < n; ++current_col) {
            int diag1_idx = current_row + current_col;
            int diag2_idx = current_row - current_col + n;

            if (!col[current_col] 
                && !diag1[diag1_idx] 
                && !diag2[diag2_idx]) {


                solution[current_row] = current_col;
                col[current_col] = 1;
                diag1[diag1_idx] = 1;
                diag2[diag2_idx] = 1;
                placed_q = 1;

                if (current_row == n - 1) {
                    printf("SOLUTION:");
                    for(int i = 0; i < n; ++i)
                        printf(" (%d,%d)", i+1, solution[i]+1);
                    printf("\n");

                    col[current_col] = 0;
                    diag1[diag1_idx] = 0;
                    diag2[diag2_idx] = 0;
                    placed_q = 0;
                    continue;
                } else {
                    stack[++stack_top] = current_col;
                    current_row++;
                    current_col = 0;
                    break;
                }
            }
        }
        if (!placed_q) {
            if (stack_top >= 0) {
                current_col = stack[stack_top--];
                current_row--;
                col[current_col] = 0;
                diag1[current_row + current_col] = 0;
                diag2[current_row - current_col + n] = 0;
                current_col++;
            } else {
                break;
            }
        }
    }
    return;
}

int main(int argc, char **argv) {
    fscanf(stdin, "%d", &N);
    SolveProblem(N);
    return 0;
}
