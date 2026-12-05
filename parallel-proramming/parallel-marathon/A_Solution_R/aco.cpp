#include <iostream>
#include <vector>
#include <cmath>
#include <cfloat>
#include <random>
#include <algorithm>

using namespace std;

/*
 * A generic pRNG
 */
#define MY_RAND_MAX 0x7FFFFFFF
#define RANDNUM_W 521288629
#define RANDNUM_Z 362436069

#define DIST(i,j) dist[(i) * n + (j)]
#define PHER(i,j) pher[(i) * n + (j)]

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
#define MAX_CITIES 1000
#define MAX_ANTS   200

const double ALPHA = 1.0;
const double BETA  = 5.0;
const double RHO   = 0.5;
const double Q     = 100.0;
const double ONE_MINUX_RHO = 1.0 - RHO;

struct Ant{
    vector<int> path;
    vector<char> visited;
    double cost;

    Ant(int n) : path(n, -1), visited(n, 0), cost(0.0) {}
};

static inline double urand01(void) {
    return (double)randnum() / ((double)MY_RAND_MAX + 1.0);
}

// Paralelizavel?
void generate_distance_matrix(vector<double>& dist, int n) {
    srandnum(0);
    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            if (i == j) {
                DIST(i,j) = 0.0;
            } else {
                double d = 10.0 + urand01() * 90.0;
                DIST(i,j) = DIST(j,i) = d;
            }
        }
    }
}

// Paralelizavel
void initialize_pheromones(vector<double>& pher, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            PHER(i,j) = 1.0;
        }
    }
}


double path_cost(const vector<int>& path, const vector<double>& dist, int n) {
    double cost = 0.0;
    for (int i = 0; i < n - 1; i++) {
        cost += DIST(path[i],path[i + 1]);
    }
    cost += DIST(path[n - 1],path[0]);
    return cost;
}

double pow5(const double x) {
    double x5 = x * x * x * x * x;
    return x5;
}

void construct_solution(Ant& ant, vector<double>& dist, vector<double>& pher, int n) {

    // reset
    for (int i = 0; i < n; i++) {
        ant.visited[i] = false;
        ant.path[i] = -1;
    }

    // escolha cidade inicial aleatorio
    int start = randnum() % n;
    ant.path[0] = start;
    ant.visited[start] = true;

    vector<double> prob(n);

    // controi caminhos
    for (int step = 1; step < n; step++) {
        int from = ant.path[step - 1];

        double sum_prob = 0.0;

        // calcula probabilidade para proximas cidades
        for (int j = 0; j < n; j++) {
            if (!ant.visited[j]) {
                double tau = PHER(from,j); // influencia do feromonio
                double eta = pow5(1.0 / DIST(from,j)); // influencia da distancia
                prob[j] = tau * eta;
                sum_prob += prob[j];
            } else {
                prob[j] = 0.0; // cidades ja visitadas
            }
        }

        // selecao por roleta probabilistica
        double r = urand01() * sum_prob;
        double cum = 0.0;
        int next = -1;
        for (int j = 0; j < n; j++) {
            cum += prob[j];
            if (r <= cum && !ant.visited[j]) {
                next = j;
                break;
            }
        }

        // fallback se nenhuma cidade foi selecionada
        if (next == -1) {
            for (int j = 0; j < n; j++) {
                if (!ant.visited[j]) {
                    next = j;
                    break;
                }
            }
        }

        // adiciona cidade ao caminho
        ant.path[step] = next;
        ant.visited[next] = true;
    }

    // calcula custo do caminho completo
    ant.cost = path_cost(ant.path, dist, n);
}

// Totalmente paralelizavel
// reduzindo feromonios (vai esquecendo as solucoes ruins)
void evaporate_pheromones(vector<double>& pher, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            PHER(i,j) *= ONE_MINUX_RHO;
        }
    }
}

// depositando feromonios para aumentar o valor do melhor caminho
void deposit_pheromones(const vector<Ant>& ants, vector<double>& pher, int num_ants, int n) {
    for (int k = 0; k < num_ants; k++) {
        double contrib = Q / ants[k].cost;
        for (int i = 0; i < n - 1; i++) {
            int a = ants[k].path[i];
            int b = ants[k].path[i + 1];
            PHER(a,b) += contrib;
            PHER(b,a) += contrib;
        }
        int a = ants[k].path[n - 1];
        int b = ants[k].path[0];
        PHER(a,b) += contrib;
        PHER(b,a) += contrib;
    }
}

double signature(const vector<int>& best_path, int n) {
    double s = 0.0;
    for (int i = 0; i < n; i++) {
        s += (i + 1) * (best_path[i] + 1);
    }
    return s;
}

int main() {

    int n;
    int num_ants;
    int iterations;
    cin >> n >> num_ants >> iterations;

    vector<double> dist(n * n);
    vector<double> pher(n * n);
    vector<Ant> ants;

    ants.reserve(num_ants);   
    for (int i =0; i < num_ants; ++i) {
        ants.push_back(n);
    }

    generate_distance_matrix(dist, n);
    initialize_pheromones(pher, n);

    // Fixed seed used for reproducibility purposes
    srandnum(42);

    double best_cost = DBL_MAX;
    vector<int> best_path(n);

    for (int iter = 0; iter < iterations; iter++) {

        // constroi a solucao
        for (int k = 0; k < num_ants; k++) {
            construct_solution(ants[k], dist, pher, n);
        }

        // atualiza globalmente as solucoes
        for (int k = 0; k < num_ants; k++) {
            if (ants[k].cost < best_cost) {
                best_cost = ants[k].cost;
                // best_path = ants[k].path;
                for (int i = 0; i < n; i++) {
                    best_path[i] = ants[k].path[i];
                }
            }
        }

        // atualiza os feromonios
        evaporate_pheromones(pher, n); // evapora
        deposit_pheromones(ants, pher, num_ants, n); // deposita
    }

    cout.precision(4);
    cout << "Best cost: " << fixed << best_cost << '\n';
    cout << "Signature: " << scientific << signature(best_path, n) << '\n';

    return 0;
}