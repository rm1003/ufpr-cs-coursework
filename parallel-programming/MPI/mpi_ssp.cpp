#include <iostream>
#include <mpi.h>
#include <omp.h>
#include <string>
#include <vector>
#include <algorithm>
#include <queue>
#include <limits>
#include <chrono>
#include <iomanip>

using namespace std;

struct Info {
    int overlap;
    int i;
    int j;
    Info() : overlap(-1), i(-1), j(-1) {}
    Info(int o, int i_idx, int j_idx) : overlap(o), i(i_idx), j(j_idx) {}
};

struct Cmp {
    bool operator()(const Info &a, const Info &b) const {
        if (a.overlap != b.overlap) return a.overlap < b.overlap;
        if (a.i != b.i) return a.i > b.i;
        return a.j > b.j;
    }
};

inline void 
mergeStrings(string &a, const string &b, const int overlap) 
{
    if (overlap == (int)b.size()) return;
    a.append(b, overlap);
}

int 
overlapCount(const string &a, const string &b) 
{
    if (a.empty() || b.empty()) return 0;
    int len_a = a.length();
    int len_b = b.length();
    if (len_a >= len_b && a.compare(len_a - len_b, len_b, b) == 0) return len_b;
    int max_overlap = min(len_a, len_b);
    for (int ol_len = max_overlap; ol_len > 0; --ol_len) {
        if (a.compare(len_a - ol_len, ol_len, b, 0, ol_len) == 0) {
            return ol_len;
        }
    }
    return 0;
}

void 
removeActive(int element, vector<int> &active_indices, 
                vector<int> &pos_in_active, vector<bool> &active) {
    int pos = pos_in_active[element];
    if (pos == -1) return;

    int last_pos = active_indices.size() - 1;

    if (pos != last_pos) {
        int tmp = active_indices[last_pos];
        active_indices[pos] = tmp;
        pos_in_active[tmp] = pos;
    }

    active_indices.pop_back();
    pos_in_active[element] = -1;
    active[element] = 0;
}


void 
allOverlapComputing(const vector<string> &strings, vector<int> &overlap_cache,
                            vector<int*> &ptrs, int rank, int size, 
                            double &parallel_time_omp, double &parallel_time_mpi)
{
    int n = strings.size();

    if (rank == 0) {
        overlap_cache.assign(n * n, -1);
        ptrs.resize(n);
        for (int i = 0; i < n; ++i) {
            ptrs[i] = &overlap_cache[i * n];
        }
    }

    // Separa chunks por rank
    int chunk_size = (n + size - 1) / size;
    int start = rank * chunk_size;
    int end   = min(start + chunk_size, n);

    vector<int> local_overlaps(n * n, -1);

    double t0_omp = MPI_Wtime();
    #pragma omp parallel for schedule(auto)
    for (int i = start; i < end; ++i) {
         int base = i * n;
        for (int j = 0; j < n; ++j) {
            if (i != j) {
                local_overlaps[base + j] = overlapCount(strings[i], strings[j]);
            } else {
                local_overlaps[base + j] = -1;
            }
        }
    }
    parallel_time_omp += (MPI_Wtime() - t0_omp);

    double t0_mpi = MPI_Wtime();
    
    vector<int> counts(size, 0); // qtd de elementos
    vector<int> offsets(size, 0); // posicao do inicio do array
    
    for (int process = 0; process < size; ++process) {
        int start_idx = process * chunk_size;
        int end_idx = min(start_idx + chunk_size, n);
        counts[process] = (end_idx - start_idx) * n;
        offsets[process] = start_idx * n;
    }
    
    // coleta os dados
    MPI_Gatherv(
        &local_overlaps[start * n], counts[rank], MPI_INT,
        (rank == 0) ? overlap_cache.data() : nullptr,
        (rank == 0) ? counts.data() : nullptr,
        (rank == 0) ? offsets.data() : nullptr,
        MPI_INT, 0, MPI_COMM_WORLD
    );
    
    parallel_time_mpi += (MPI_Wtime() - t0_mpi);
}

Info 
findBestPair(vector<int*> &line_ptrs, int i, const vector<int> &active_indices) 
{
    Info best(-1, i, INT32_MAX);
    for (int idx = 0; idx < (int)active_indices.size(); ++idx) {
        int j = active_indices[idx];
        if (j != i) {
            int cur = line_ptrs[i][j];
            if (cur > best.overlap || (cur == best.overlap && j < best.j)){
                best.overlap = cur;
                best.j = j;
            }       
        }
    }
    return best;
}

string 
shortSuperString(vector<string> strings, int rank, int size,
                    double &parallel_time_omp, double &parallel_time_mpi)
{
    int n = strings.size();
    vector<int> overlap_cache;
    vector<int*> ptrs;

    allOverlapComputing(strings, overlap_cache, ptrs, rank, size, 
                        parallel_time_omp, parallel_time_mpi);

    if (rank != 0) return "";

    vector<bool> active(n, true);
    vector<int> pos_in_active(n, -1);
    vector<int> active_indices(n);
    int active_count = n;

    double t4 = MPI_Wtime();
    #pragma omp parallel for schedule(auto)
    for (int i = 0; i < n; ++i) {
        active_indices[i] = i;
        pos_in_active[i] = i;
    }
    parallel_time_omp += (MPI_Wtime() - t4);

    priority_queue<Info, vector<Info>, Cmp> heap;
    for (int i = 0; i < n; i++) {
        Info best = findBestPair(ptrs, i, active_indices);
        heap.push(best);
    }

    while (active_count > 1 && !heap.empty()) {

        Info top = heap.top(); 
        heap.pop();

        int i = top.i;
        int j = top.j;
        int ol = top.overlap;

        if (i < 0 || j < 0 || !active[i] || !active[j] || ptrs[i][j] != ol) {
            if (i >= 0 && active[i]) {
                Info new_node = findBestPair(ptrs, i, active_indices);
                if (new_node.j != -1) heap.push(new_node);
            }
            continue;
        }

        int best_i = i;
        int best_j = j;

        mergeStrings(strings[best_i], strings[best_j], ol);
        removeActive(best_j, active_indices, pos_in_active, active);
        active_count--;

        double t0 = MPI_Wtime();
        #pragma omp parallel for schedule(auto)
        for (int idx = 0; idx < (int)active_indices.size(); ++idx) {
            int k = active_indices[idx];
            if (k != best_i) {
                int ol1 = overlapCount(strings[best_i], strings[k]);
                int ol2 = overlapCount(strings[k], strings[best_i]);
                ptrs[best_i][k] = ol1;
                ptrs[k][best_i] = ol2;
            }
        }
        parallel_time_omp += (MPI_Wtime() - t0);

        Info new_best_i = findBestPair(ptrs, top.i, active_indices);
        heap.push(new_best_i);
    }

    int superstring_idx = -1;
    for (int i = 0; i < n; ++i) {
        if (active[i]) {
            superstring_idx = i;
            break;
        }
    }
    
    if (superstring_idx == -1) return "";
    return strings[superstring_idx];
}

int main(int argc, char *argv[]) {

    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    double t_program_start = MPI_Wtime();

    int t = 0;
    vector<string> strings;

    if (rank == 0) {
        cin >> t;
        strings.resize(t);
        for (int i = 0; i < t; i++) cin >> strings[i];
    }

    // broadcast dos dados
    double t0_bcast = MPI_Wtime();
    MPI_Bcast(&t, 1, MPI_INT, 0, MPI_COMM_WORLD);

    if (rank != 0) strings.resize(t);

    for (int i = 0; i < t; ++i) {
        int len = (rank == 0 ? strings[i].size() : 0);
        MPI_Bcast(&len, 1, MPI_INT, 0, MPI_COMM_WORLD);
        if (rank != 0) strings[i].resize(len);
        if (len > 0) MPI_Bcast(&strings[i][0], len, MPI_CHAR, 0, MPI_COMM_WORLD);
    }
    double t1_bcast = MPI_Wtime();

    double parallel_time_omp_local = 0.0;
    double parallel_time_mpi_local = (t1_bcast - t0_bcast);

    double t0_local = MPI_Wtime();
    string ans = shortSuperString(
        strings, rank, size,
        parallel_time_omp_local,
        parallel_time_mpi_local
    );
    double t1_local = MPI_Wtime();

    double local_time = t1_local - t0_local;

    double parallel_time_real = 0.0;
    MPI_Reduce(&local_time, &parallel_time_real, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

    double t_program_end = MPI_Wtime();
    double total_program_time = t_program_end - t_program_start;

    if (rank == 0) {
        double sequential_time = total_program_time - parallel_time_real;

        cout << ans << endl;
        cout << fixed << setprecision(6)
             << parallel_time_real << '\n'
             << total_program_time << '\n'
             << sequential_time << '\n';
    }

    MPI_Finalize();
    return 0;
}