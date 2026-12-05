#include <float.h>
#include <math.h>
#include <omp.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <algorithm>
#include <bits/stdc++.h>

using namespace std;
/*
 * A generic pRNG
 */
#define MY_RAND_MAX 0x7FFFFFFF
#define RANDNUM_W 521288629
#define RANDNUM_Z 362436069

unsigned int randum_w = RANDNUM_W;
unsigned int randum_z = RANDNUM_Z;

void srandnum(int seed) {
    unsigned int w, z;
    w = (seed * 104623) & 0xffffffff;
    randum_w = (w) ? w : RANDNUM_W;
    z = (seed * 48947) & 0xffffffff;
    randum_z = (z) ? z : RANDNUM_Z;
}

unsigned int randnum(void) {
    unsigned int u;
    randum_z = 36969 * (randum_z & 65535) + (randum_z >> 16);
    randum_w = 18000 * (randum_w & 65535) + (randum_w >> 16);
    u = (randum_z << 16) + randum_w;
    return (u);
}

// begin
int N = 0;
#define MAX_CITIES 1000
#define MAX_ANTS 200
#define POS(i, j) (i * N + j)

const double ALPHA = 1.0;
const double BETA = 5.0;
const double RHO = 0.5;
const double Q = 100.0;

typedef struct {
    double cost;
    double prob[MAX_CITIES];
    double r_pre[MAX_CITIES];
    int path[MAX_CITIES];
    int start;
    bool visited[MAX_CITIES];
} Ant;

static inline double urand01(void) {
    return (double)randnum() / ((double)MY_RAND_MAX + 1.0);
}

void generate_distance_matrix(double **dist, int n) {
    srandnum(0);
    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            if (i == j) {
                dist[i][j] = 0.0;
            } else {
                double d = 10.0 + urand01() * 90.0;
                dist[i][j] = dist[j][i] = d;
            }
        }
    }
}

void initialize_pheromones(double *pher, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            pher[POS(i, j)] = 1.0;
        }
    }
}

double path_cost(const int *path, double **dist, int n) {
    double cost = 0.0;
    for (int i = 0; i < n - 1; i++) {
        cost += dist[path[i]][path[i + 1]];
    }
    cost += dist[path[n - 1]][path[0]];
    return cost;
}

double pow5(const double x) {
    double x5 = x * x * x * x * x;
    return x5;
}

void construct_solution(Ant *ant, double **dist, double *pher, int n) {
    double cost = 0.0;
    for (int i = 0; i < n; i++) {
        ant->visited[i] = false;
        ant->path[i] = -1;
    }

    // int start = randnum() % n;
    ant->path[0] = ant->start;
    ant->visited[ant->start] = true;

    unordered_set<int> caminho;
    for (int i = 0; i < n; ++i) {
        if (i != ant->start) {
            caminho.insert(i);
        }
    }
    

    for (int step = 1; step < n; step++) {
        int from = ant->path[step - 1];

        double sum_prob = 0.0;
        // double prob[MAX_CITIES];
        memset(ant->prob, 0, sizeof(ant->prob));

        for (const int& j : caminho) {
            double tau = pher[POS(from, j)];
            double eta = pow5(1.0 / dist[from][j]);
            ant->prob[j] = tau * eta;
            // prob[j] = tau * eta;
            sum_prob += ant->prob[j];
            if (ant->visited[j]) {
                cout << j << " " << ant->start << '\n';
                
            }
        }

        double r = ant->r_pre[step] * sum_prob;
        double cum = 0.0;
        int next = -1;
        for (int j = 0; j < n; j++) {
            cum += ant->prob[j];
            if (r <= cum && !ant->visited[j]) {
                next = j;
                //caminho.erase(j);
                break;
            }
        }
        if (next == -1) {
            for (int j = 0; j < n; j++) {
                if (!ant->visited[j]) {
                    next = j;
                    //caminho.erase(j);
                    break;
                }
            }
        }

        caminho.erase(next);
        ant->path[step] = next;
        ant->visited[next] = true;
        cost += dist[ant->path[step - 1]][ant->path[step]];
    }

    cost += dist[ant->path[0]][ant->path[n - 1]];
    ant->cost = cost;
}

void evaporate_pheromones(double *pher, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            pher[POS(i, j)] *= (1.0 - RHO);
        }
    }
}

void deposit_pheromones(Ant *ants, double *pher, int num_ants, int n) {
    for (int k = 0; k < num_ants; k++) {
        double contrib = Q / ants[k].cost;
        for (int i = 0; i < n - 1; i++) {
            int a = ants[k].path[i];
            int b = ants[k].path[i + 1];
            pher[POS(a, b)] += contrib;
            pher[POS(b, a)] += contrib;
        }
        int a = ants[k].path[n - 1];
        int b = ants[k].path[0];
        pher[POS(a, b)] += contrib;
        pher[POS(b, a)] += contrib;
    }
}

double signature(const int *best_path, int n) {
    double s = 0.0;
    for (int i = 0; i < n; i++) {
        s += (i + 1) * (best_path[i] + 1);
    }
    return s;
}

int main(int argc, char **argv) {
    int n;
    int num_ants;
    int iterations;
    int r = fscanf(stdin, "%d %d %d", &n, &num_ants, &iterations);

    N = n;
    double **dist = new double* [n];
    double *pher = new double [n * n];

    for (int i = 0; i < n; i++) {
        dist[i] = new double [n];
    }

    Ant *ants = new Ant [num_ants];

    generate_distance_matrix(dist, n);
    initialize_pheromones(pher, n);

    // Fixed seed used for reproducibility purposes
    srandnum(42);

    double best_cost = DBL_MAX;
    int best_path[MAX_CITIES];
    int best_ant = 0;
    int found = 0;

    for (int iter = 0; iter < iterations; iter++) {
        found = 0;

        for (int k = 0; k < num_ants; k++) {
            ants[k].start = randnum() % n;
            for (int j = 1; j < n; j++) {
                ants[k].r_pre[j] = urand01();
            }
        }

#pragma omp parallel for schedule(auto) shared(best_cost)
        for (int k = 0; k < num_ants; k++) {
            construct_solution(&ants[k], dist, pher, n);
        }

        for (int k = 0; k < num_ants; ++k) {
            if (ants[k].cost < best_cost) {
                best_cost = ants[k].cost;
                best_ant = k;
                found = 1;
            }
        }

        if (found) {
            for (int i = 0; i < n; i++) {
                best_path[i] = ants[best_ant].path[i];
            }
        }

        evaporate_pheromones(pher, n);
        deposit_pheromones(ants, pher, num_ants, n);
    }

    printf("Best cost: %.4f\n", best_cost);
    printf("Signature: %.4e\n", signature(best_path, n));

    for (int i = 0; i < n; i++) {
        free(dist[i]);
    }

    free(dist);
    free(pher);
    free(ants);

    return 0;
}