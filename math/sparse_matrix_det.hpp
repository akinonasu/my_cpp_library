#pragma once
#include <algorithm>
#include <cassert>
#include <random>
#include <utility>
#include <vector>
#include "polynomial/linear_recurrence.hpp"

// 疎な n 次正方行列の行列式を求める。a[i] は {列番号, 値} の列で、重複分は加算。空行列は 1。
// T は素数法 p の ModInt。n(n+1) < p-1 を推奨。小さい法では判定不能が続く場合がある。
// {true, 値} は確定。{false, 0} は判定不能なので同じ乱数生成器を進めて再試行する。
// 全行の項数の合計を m として、1 回の時間 O(n(n+m))、追加空間 O(n+m)（体演算を O(1) とする）。
template <class T, class RNG>
std::pair<bool, T> try_sparse_matrix_det(const std::vector<std::vector<std::pair<int, T>>>& a, RNG& rng) {
    int n = int(a.size());
    if (n == 0) return {true, 1};
    std::vector<bool> used(n);
    for (const auto& row : a) {
        if (row.empty()) return {true, 0};
        for (auto [j, x] : row) {
            assert(0 <= j && j < n);
            if (x != 0) used[j] = true;
        }
    }
    if (std::find(used.begin(), used.end(), false) != used.end()) return {true, 0};

    // ランダムな対角行列 D で固有値を分離しやすくし、u^T (D A)^k v の先頭 2n 項を取る。
    std::uniform_int_distribution<int> value(0, int(T::mod()) - 1), nonzero(1, int(T::mod()) - 1);
    std::vector<T> u(n), v(n), w(n), s(2 * n);
    // DA の各項を先に計算し、反復中は連続した配列を走査する。
    struct Entry {
        int row, col;
        T x;
    };
    std::vector<Entry> entries;
    T det_d = 1;
    for (int i = 0; i < n; ++i) {
        T d = nonzero(rng);
        det_d *= d;
        u[i] = value(rng);
        v[i] = value(rng);
        for (auto [j, x] : a[i]) entries.push_back({i, j, d * x});
    }
    for (T& term : s) {
        std::fill(w.begin(), w.end(), T(0));
        for (auto [i, j, x] : entries) w[i] += x * v[j];
        for (int i = 0; i < n; ++i) term += u[i] * v[i];
        v.swap(w);
    }

    // 最短漸化式の多項式は DA の特性多項式の約数。次数 n なら一致し、定数項が 0 なら特異。
    auto c = berlekamp_massey(s);
    if (!c.empty() && c.back() == 0) return {true, 0};
    if (int(c.size()) != n) return {false, 0};
    return {true, (n % 2 ? c.back() : -c.back()) / det_d};
}
