#include <iostream>
#include <omp.h>
#include <string>
#include <vector>
#include <algorithm>
#include <queue>
#include <limits>
#include <chrono>
#include <iomanip>
#include <cstring>

using namespace std;

double total_parallel_time1 = 0.0;
double total_parallel_time2 = 0.0;
double total_parallel_time3 = 0.0;


struct SData {
    char *chars;
    int *offsets;
    int *lengths;
    int total_chars;
    int n;
};

// struct info para guardar overlaps
struct Info {
    int overlap;
    int i;
    int j;
    Info() : overlap(-1), i(-1), j(-1) {}
    Info(int o, int i_idx, int j_idx) : overlap(o), i(i_idx), j(j_idx) {}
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
//int *overlap_cache = nullptr; // size n * n
static vector<int> overlap_cache;
static vector<int*> matrix_rows;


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

// overlap para GPU
#pragma omp declare target
int 
overlapCountGPU(const char* str_a, int len_a, const char* str_b, int len_b)
{
    if (len_a == 0 || len_b == 0) return 0;
    int max_overlap = (len_a < len_b) ? len_a : len_b;;

    for (int ol_len = max_overlap; ol_len > 0; --ol_len) {
        bool ok = true;
        int start_a = len_a - ol_len;
        for (int k = 0; k < ol_len; ++k) {
            if (str_a[start_a + k] != str_b[k]) {
                ok = false;
                break;
            }
        }
        if (ok) return ol_len;
    }
    return 0;
}
#pragma omp end declare target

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
    const char *s_a = a.data();
    const char *s_b = b.data();

    if (len_a >= len_b && memcmp(s_a + len_a - len_b, s_b, len_b) == 0) return len_b;

    int max_overlap = min (len_a, len_b); // maximo de overlap (menor entre a ou b)
    // varre de maior para menor
    for (int ol_len = max_overlap; ol_len > 0; --ol_len) {
        if (memcmp(s_a + len_a - ol_len, s_b, ol_len) == 0) {
            return ol_len;
        }
    }

    return 0;
}


// Calcula todos overlaps
// complexidade: O(n^2)
void 
allOverlapComputing(const vector<string> &strings, const SData &data, int n)
{
    global_n = n;
    long long matrix_size = (long long)n * n;
    //overlap_cache = new int[matrix_size];
    overlap_cache.assign(n * n, -1);

    matrix_rows.resize(n);
    for(int i=0; i<n; ++i) {
        matrix_rows[i] = &overlap_cache[i * n];
    }

    double start_par = omp_get_wtime();

    int *d_cache = overlap_cache.data();

    #pragma omp target teams distribute parallel for collapse(2) \
        map(to: data.chars[0:data.total_chars], \
            data.offsets[0:data.n], \
            data.lengths[0:data.n]) \
        map(from: d_cache[0:matrix_size])
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (i != j) {
                int offset_i = data.offsets[i];
                int offset_j = data.offsets[j];
                int len_i = data.lengths[i];
                int len_j = data.lengths[j];
                
                const char* str_i = &data.chars[offset_i];
                const char* str_j = &data.chars[offset_j];
                
                d_cache[i * n + j] = overlapCountGPU(str_i, len_i, str_j, len_j);
            }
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
    Info best(-1, i, INT32_MAX);
    const int *row_i = matrix_rows[i];

    // encontra maior j (string) que possui maior overlap com i
    for (int idx = 0; idx < (int)active_indices.size(); ++idx) {
        int j = active_indices[idx];
        if(j != i) {
            int cur = row_i[j];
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
shortSuperString(vector<string> strings, const SData &data)
{
    int n = strings.size();

    if (n == 0) return "";
    if (n == 1) return strings[0];
    
    allOverlapComputing(strings, data, n);

    // cout << "Matriz de overlaps:\n";
    // for (int i = 0; i < n; i++) {
    //     for (int j = 0; j < n; j++) {
    //         cout << setw(3) << overlapAcess(i, j);
    //     }
    //     cout << endl;
    // }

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
        if (i < 0 || j < 0 || !active[i] || !active[j] || matrix_rows[i][j] != ol) {
            // caso invalido preciso recalcular e colocar na heap
            if (i >= 0 && active[i]) {
                Info new_node = findBestPair(i, active_indices);
                if (new_node.j  != -1) heap.push(new_node);
            }
            continue;
        }

        best_i = i;
        best_j = j;

        // une as strings
        mergeStrings(strings[best_i], strings[best_j], ol);

        // remove a string unida
        removeActive(best_j, active_indices, pos_in_active, active);
        --active_count;
        
        int* row_best_i = matrix_rows[best_i];
        // atualiza apenas as sobreposicoes necessarias
        double start_par2 = omp_get_wtime();
        #pragma omp parallel for schedule(auto)
        for (int idxK = 0; idxK < (int)active_indices.size(); ++idxK) {
            int k = active_indices[idxK];
            if (k != best_i) {
                int ol1 = overlapCount(strings[best_i], strings[k]);
                int ol2 = overlapCount(strings[k], strings[best_i]);
                row_best_i[k] = ol1;
                matrix_rows[k][best_i] = ol2;
            }
        }
        double end_par2 = omp_get_wtime();
        total_parallel_time2 += (end_par2 - start_par2);


        // calcula o melhor novo par de strings (atualizar heap)
        Info new_best_i = findBestPair(best_i, active_indices);
        if (new_best_i.j != -1) heap.push(new_best_i);
    }

    // pega a superstring final
    for (int i = 0; i < n; ++i) {
        if (active[i]) return strings[i];
    }
    
    return "";
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    vector<string> s(t);


    SData data;
    data.n = t;
    data.offsets = new int[t];
    data.lengths = new int[t];
    data.total_chars = 0;

    size_t len;

    // Leitura das strings
    for (int i = 0; i < t; ++i) {
        cin >> s[i];
        len = s[i].length();
        data.lengths[i] = len;
        data.offsets[i] = data.total_chars;
        data.total_chars += len;
    }

    data.chars = new char[data.total_chars + 1];
    int pos = 0;
    for (int i = 0; i < t; ++i) {
        memcpy(data.chars + pos, s[i].c_str(), data.lengths[i]);
        pos += data.lengths[i];
    }
    data.chars[data.total_chars] = '\0';

    auto start = omp_get_wtime();
    string ans = shortSuperString(s, data);
    auto end = omp_get_wtime();

    delete[] data.offsets;
    delete[] data.lengths;
    delete[] data.chars;
    //delete[] overlap_cache;
    //overlap_cache = nullptr;

    cout << ans << '\n';
    cout << ans.size() << endl;

    auto time = end - start;
    
    cout << fixed << setprecision(6) << total_parallel_time1 << '\n';
    cout << fixed << setprecision(6) << total_parallel_time2 << '\n';
    cout << fixed << setprecision(6) << total_parallel_time3 << '\n';
    
    double p_time = total_parallel_time1 + total_parallel_time2 + total_parallel_time3;
    cout << fixed << setprecision(6) << p_time << '\n';

    cout << fixed << setprecision(6) << time << '\n';

    return 0;
}