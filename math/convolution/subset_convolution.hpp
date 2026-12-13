#pragma once
#include <bit>
#include <cassert>
#include <limits>
#include <vector>

// 部分集合畳み込み c[S] = Σ_{A ⊆ S} a[A] * b[S - A]。添字は集合のビットマスク。
// 長さは等しく、空なら空配列、それ以外は int に収まる n = 2^m。
// T は加減乗算でき、T{} が 0、変換中の積や和も T に収まること。
// 時間 O(n (m+1)^2)、追加空間 O(n (m+1))。作業表 2 枚で (m+2)n 要素。
template <class T>
std::vector<T> subset_convolution(const std::vector<T>& a, const std::vector<T>& b) {
    assert(a.size() == b.size() && a.size() <= std::numeric_limits<int>::max());
    int n = int(a.size());
    if (n == 0) return {};
    assert(std::has_single_bit(unsigned(n)));
    int m = std::countr_zero(unsigned(n));

    // 各集合 S には d = |S| として d+1 項だけ割り当てる。
    std::vector<long> pos(n + 1);
    for (int s = 0; s < n; ++s) pos[s + 1] = pos[s] + std::popcount(unsigned(s)) + 1;
    std::vector<T> x(pos[n]), y(pos[n]);
    for (int s = 0; s < n; ++s) {
        x[pos[s + 1] - 1] = a[s];
        y[pos[s + 1] - 1] = b[s];
    }
    auto each_pair = [&](auto f) {
        for (int bit = 1; bit < n; bit *= 2)
            for (int l = 0; l < n; l += 2 * bit)
                for (int s = l; s < l + bit; ++s)
                    f(pos[s], pos[s + bit], int(pos[s + 1] - pos[s]) - 1);
    };

    // ゼータ変換で、S に含まれる大きさ r の部分集合の和を求める。
    each_pair([&](long i, long j, int d) {
        for (int r = 0; r <= d; ++r) {
            x[j + r] += x[i + r];
            y[j + r] += y[i + r];
        }
    });

    // 積の次数 d+r の係数を x の r 番目に上書き。以降使うのは r より後の項だけ。
    // 次数が d 未満の項は、どの上位集合の答えにも寄与しない。
    for (int s = 0; s < n; ++s) {
        long i = pos[s];
        int d = int(pos[s + 1] - i) - 1;
        for (int r = 0; r <= d && d + r <= m; ++r) {
            T sum{};
            for (int k = r; k <= d; ++k) sum += x[i + k] * y[i + d + r - k];
            x[i + r] = sum;
        }
    }

    // メビウス変換で和集合が S の組だけを残す。同じ次数は大小の行で 1 項ずれる。
    each_pair([&](long i, long j, int d) {
        for (int r = 0; r < d && d + r < m; ++r) x[j + r] -= x[i + r + 1];
    });
    std::vector<T> c(n);
    for (int s = 0; s < n; ++s) c[s] = x[pos[s]];
    return c;
}
