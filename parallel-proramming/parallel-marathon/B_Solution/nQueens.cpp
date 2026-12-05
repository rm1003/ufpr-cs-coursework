#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <omp.h>
#include <bits/stdc++.h>

using namespace std;

int N = 0;
vector<vector<int>> solution_set;

void merge(vector<vector<int>> &v, vector<vector<int>> &aux, int left, int mid, int right)
{
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right)
    {
        if (v[i] < v[j])
            aux[k++] = std::move(v[i++]);
        else
            aux[k++] = std::move(v[j++]);
    }
    while (i <= mid)
        aux[k++] = std::move(v[i++]);
    while (j <= right)
        aux[k++] = std::move(v[j++]);

    for (int t = left; t <= right; ++t)
        v[t] = std::move(aux[t]);
}

void MergeSort(vector<vector<int>> &v, vector<vector<int>> &aux, int left, int right)
{
    if (left >= right)
        return;

    int mid = left + (right - left) / 2;

#pragma omp task shared(v, aux) firstprivate(left, mid, right)
    MergeSort(v, aux, left, mid);

#pragma omp task shared(v, aux) firstprivate(left, mid, right)
    MergeSort(v, aux, mid + 1, right);

#pragma omp taskwait
    merge(v, aux, left, mid, right);
}

void searchP(vector<int> &col, vector<int> &diag1, vector<int> &diag2, vector<int> &sol, vector<vector<int>> &v, int r)
{
    if (r == N)
    {
        v.push_back(sol);
        return;
    }

    for (int c = 0; c < N; ++c)
    {
        if (col[c] || diag1[r + c] || diag2[r - c + (N - 1)])
            continue;
        col[c] = diag1[r + c] = diag2[r - c + (N - 1)] = 1;
        sol[r] = c;
        searchP(col, diag1, diag2, sol, v, r + 1);
        col[c] = diag1[r + c] = diag2[r - c + (N - 1)] = 0;
    }
}

void back()
{
#pragma omp parallel
    {
        vector<int> col(2 * N);
        vector<int> diag1(2 * N);
        vector<int> diag2(2 * N);
        vector<int> sol(2 * N);
        vector<vector<int>> local_solutions;

#pragma omp for schedule(auto) nowait
        for (int i = 0; i < N; ++i)
        {
            sol[0] = i;
            col[i] = diag1[i] = diag2[-i + (N - 1)] = 1;
            searchP(col, diag1, diag2, sol, local_solutions, 1);
            col[i] = diag1[i] = diag2[-i + (N - 1)] = 0;
        }

#pragma omp critical
        {
            solution_set.insert(solution_set.end(),
                                local_solutions.begin(),
                                local_solutions.end());
        }
    }
}

int main()
{
    int r;
    r = scanf("%d", &N);

    back();

    // sort(solution_set.begin(), solution_set.end());
    vector<vector<int>> aux(solution_set.size());
    MergeSort(solution_set, aux, 0, solution_set.size() - 1);

    for (auto s : solution_set)
    {
        cout << "SOLUTION:";
        for (int i = 0; i < N; ++i)
        {
            printf(" (%d,%d)", (i + 1), (s[i] + 1));
        }
        cout << '\n';
    }
}