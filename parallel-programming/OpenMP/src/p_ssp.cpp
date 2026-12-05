#include <iostream>
#include <omp.h>
#include <string>
#include <vector>
#include <algorithm>
#include <queue>
#include <limits>
#include <chrono>
#include <iomanip>

using namespace std;


double total_parallel_time1 = 0.0;
double total_parallel_time2 = 0.0;
double total_parallel_time3 = 0.0;


// strict info para guardar overlaps
struct Info {
    int overlap;
    int i;
    int j;
};


// funcao de comparacao entre overlap dos pares de strings para manter a mesma saida 
struct Cmp {
    bool operator()(const Info &a, const Info &b) const {
        if (a.overlap != b.overlap) return a.overlap < b.overlap;
        if (a.i != b.i) return a.i > b.i;
        return a.j > b.j;
    }
};


static int global_n = 0;
static vector<int> overlap_cache; // size n * n


// funcao aux de acesso a matriz
inline int 
&overlapAcess(int i, int j) 
{
    return overlap_cache[i * global_n + j];
}


// concatena duas strings
inline void
mergeStrings(string &a, const string &b, const int overlap)
{
    // Junta a e b usando a maior sobreposicao
    if (overlap == (int)b.size()) return; // b contido em a
    a.append(b, overlap);
    return;
}


// calcula o overlap entre duas strings
int 
overlapCount(const string &a, const string &b)
{
    // Melhor caso O(1)
    // Pior caso O(n^2)
    // Caso medio O(n)
    if (a.empty() || b.empty()) return 0;
    
    int len_a = a.length();
    int len_b = b.length();

    if (len_a >= len_b && a.compare(len_a - len_b, len_b, b) == 0) return len_b;

    int max_overlap = min (len_a, len_b); // maximo de overlap (menor entre a ou b)
    // varre de maior para menor
    for (int ol_len = max_overlap; ol_len > 0; --ol_len) {
        if (a.compare(len_a - ol_len, ol_len, b, 0, ol_len) == 0) {
            return ol_len;
        }
    }

    return 0;
}


// Calcula todos overlaps
// complexidade: O(n^2)
void 
allOverlapComputing(const vector<string> &strings)
{
    int n = (int)strings.size();
    global_n = n;
    overlap_cache.assign(n * n, -1);


    double start_par = omp_get_wtime();
    #pragma omp parallel for schedule(auto)
    for (int i = 0; i < n; ++i) {
        int base = i * n;
        for (int j = 0; j < n; ++j) {
            if (i != j)
                overlap_cache[base + j] = overlapCount(strings[i], strings[j]);
            else
                overlap_cache[base + j] = -1;
        }
    }
    double end_par = omp_get_wtime();
    total_parallel_time1 += (end_par - start_par);
    
    return;
}


// recalcula os overlaps
Info
findBestPair(int i, const vector<int> &active_indices)
{
    Info best;
    best.overlap = -1;
    best.i = i;
    best.j = INT32_MAX;

    int base = i * global_n;

    // encontra maior j (string) que possui maior overlap com i
    for (int idx = 0; idx < (int)active_indices.size(); ++idx) {
        int j = active_indices[idx];
        if(j != i) {
            int cur = overlap_cache[base + j];
            // caso empate escolha o menor j
            if (cur > best.overlap || (cur == best.overlap && j < best.j)) {
                best.overlap = cur;
                best.j = j;
            }
        }
    }
    return best;
}


void
removeActive(int element, vector<int> &active_indices, 
            vector<int> &pos_in_active, vector<char> &active)
{
    int pos = pos_in_active[element];
    if(pos == -1) return;

    int last_pos = (int)active_indices.size() - 1;

    if (pos != last_pos) {
        int tmp = active_indices[last_pos];
        active_indices[pos] = tmp;
        pos_in_active[tmp] = pos;
    }

    active_indices.pop_back();
    pos_in_active[element] = -1;
    active[element] = 0;

    return;
}


string
shortSuperString(vector<string> strings)
{
    int n = strings.size();

    if (n == 0) return "";
    if (n == 1) return strings[0];
    
    allOverlapComputing(strings);

    vector<char> active(n, 1);      // strings ativas
    vector<int> pos_in_active(n);   // posicao nos ativos (hash)
    vector<int> active_indices(n);  // indices ativos
    int active_count = n;

    double start_par3 = omp_get_wtime();
    #pragma omp parallel for schedule(auto)
    for (int i = 0; i < n; ++i) {
        active_indices[i] = i;
        pos_in_active[i] = i;
    }
    double end_par3 = omp_get_wtime();
    total_parallel_time3 += (end_par3 - start_par3);

    // heap O(logn) insercao (max heap)
    priority_queue<Info, vector<Info>, Cmp> heap;
    for (int i = 0; i < n; ++i) {
        // encontro do melhor pair de strings
        Info node = findBestPair(i, active_indices);
        if (node.j != -1) heap.push(node);
    }

    // Loop principal
    while (active_count > 1) {
    
        // bool ok = pop_valid(heap, top, active, active_indices);
        // if (!ok) break;
        if (heap.empty()) break;

        Info top = heap.top();
        heap.pop();

        int i, j, ol, best_i, best_j;
        i = top.i;
        j = top.j;
        ol = top.overlap;

        // validacao das strings (verificacao de erro)
        if (i < 0 || j < 0 || !active[i] || !active[j] || overlapAcess(i, j) != ol) {
            // caso invalido preciso recalcular e colocar na heap
            if (i >= 0 && active[i]) {
                Info new_node = findBestPair(i, active_indices);
                if (new_node.j  != -1) heap.push(new_node);
            }
            continue;
        }

        best_i = i;
        best_j = j;
        active[best_j] = 0;

        // une as strings
        mergeStrings(strings[best_i], strings[best_j], ol);

        // remove a string unida
        removeActive(best_j, active_indices, pos_in_active, active);
        --active_count;
        

        // atualiza apenas as sobreposicoes necessarias
        double start_par2 = omp_get_wtime();
        #pragma omp parallel for schedule(auto)
        for (int idxK = 0; idxK < (int)active_indices.size(); ++idxK) {
            int k = active_indices[idxK];
            if (k != best_i) {
                int ol1 = overlapCount(strings[best_i], strings[k]);
                int ol2 = overlapCount(strings[k], strings[best_i]);
                overlapAcess(best_i, k) = ol1;
                overlapAcess(k, best_i) = ol2;
            }
        }
        double end_par2 = omp_get_wtime();
        total_parallel_time2 += (end_par2 - start_par2);


        // calcula o melhor novo par de strings (atualizar heap)
        Info new_best_i = findBestPair(best_i, active_indices);
        if (new_best_i.j != -1) heap.push(new_best_i);
    }

    // pega a superstring final
    int superstring = -1;
    for (int i = 0; i < n; ++i) {
        if (active[i]) {
            superstring = i;
            break;
        }
    }
    
    if (superstring == -1) return "";

    return strings[superstring];
}

int main()
{
    int t;
    cin >> t;
    vector<string> s(t);

    // Leitura das strings
    for (int i = 0; i < t; ++i) {
        cin >> s[i];
    }

    auto start = chrono::high_resolution_clock::now();
    string ans = shortSuperString(s);
    auto end = chrono::high_resolution_clock::now();

    cout << ans << '\n';
    cout << ans.size() << '\n';

    auto time = chrono::duration_cast<chrono::duration<double>>(end - start);
    double seconds = time.count();
    
    cout << fixed << setprecision(6) << total_parallel_time1 << '\n';
    cout << fixed << setprecision(6) << total_parallel_time2 << '\n';
    cout << fixed << setprecision(6) << total_parallel_time3 << '\n';
    
    double p_time = total_parallel_time1 + total_parallel_time2 + total_parallel_time3;
    cout << fixed << setprecision(6) << p_time << '\n';

    cout << fixed << setprecision(6) << seconds << '\n';


    return 0;
}