#pragma once
#include <algorithm>
#include <cassert>
#include <numeric>
#include <span>
#include <utility>
#include <vector>
#include "../data_structure/fenwick_tree.hpp"

namespace internal {

// 点集合 P の分布を D_P(l,r) = #{(i,j) ∈ P : i >= l, j < r} とする。
// A = {(i,a[i])}, B = {(b[j],j)} は置換。D_C(l,r) = min_k(D_A(l,k) + D_B(k,r))
// となる置換 C を行から列への配列で返す（単位 Monge 行列の min-plus 積）。
inline void range_lis_product(std::span<const int> a, std::span<const int> b, std::span<int> c, std::span<int> work) {
    int n = int(a.size()), m = n / 2;
    if (n == 1) {
        c[0] = 0;
        return;
    }
    // 中間座標 k を m で分割。各側で行・列の順序を保ったまま圧縮して再帰する。
    auto split = [m](std::span<const int> p, std::span<int> out) {
        int l = 0, h = m;
        for (int x : p) {
            if (x < m)
                out[l++] = x;
            else
                out[h++] = x - m;
        }
    };
    auto x = work.first(n), y = work.subspan(n, n);
    auto low = work.subspan(2L * n, m), high = work.subspan(2L * n + m, n - m);
    split(a, x);
    split(b, y);
    range_lis_product(x.first(m), y.first(m), low, work.subspan(3L * n));
    range_lis_product(x.subspan(m), y.subspan(m), high, work.subspan(3L * n));

    // 再帰結果 L, H を元の座標に戻して重ねる。各行・各列に点が 1 個ある。
    auto col = x, row = y;
    for (int j = 0, l = 0, h = m; j < n; ++j) col[b[j] < m ? l++ : h++] = j;
    for (int i = 0, l = 0, h = 0; i < n; ++i) {
        c[i] = col[a[i] < m ? low[l++] : m + high[h++]];
        row[c[i]] = i;
    }

    // k <= m の最小値から k >= m の最小値を引いた差は
    // d(i,r) = #{H の点 : 行 < i, 列 < r} - #{L の点 : 行 >= i, 列 >= r}。
    // 両軸で単調なので d(i,r) >= 0 となる最小の r を左に動かすだけでよい。
    // 行 i の点は D_C(i,t) - D_C(i+1,t) が 1 になる最初の t の直前に置く。
    int r = n, d = 0;
    for (int i = 0; i < n; ++i) {
        while (r > 0) {
            int k = row[r - 1];
            int loss = a[k] < m ? k >= i : k < i;
            if (d < loss) break;
            d -= loss;
            --r;
        }
        if (a[i] < m) {
            d += c[i] >= r;
            c[i] = std::min(c[i], r - 1);
        } else {
            d += c[i] < r;
            c[i] = std::max(c[i], r - 1);
        }
    }
}

// 区間長から LIS 長を引いた値を D_P として表す。点がない行は -1。
inline std::vector<int> range_lis_points(const std::vector<int>& rank) {
    int n = int(rank.size()), m = n / 2;
    if (n <= 1) return std::vector<int>(n, -1);
    // 増加部分列は、ある位置 k を境に小さい値から大きい値に切り替わる。
    // 各側で使えない要素には対角点を置き、必ず 1 個の削除として数える。
    auto build = [&](bool lower) {
        std::vector<int> pos, sub, p(n);
        std::iota(p.begin(), p.end(), 0);
        for (int i = 0; i < n; ++i) {
            if ((rank[i] < m) != lower) continue;
            pos.push_back(i);
            sub.push_back(lower ? rank[i] : rank[i] - m);
        }
        auto points = range_lis_points(sub);
        for (int i = 0; i < int(pos.size()); ++i)
            p[pos[i]] = points[i] < 0 ? -1 : pos[points[i]];
        return p;
    };
    auto low = build(true), high = build(false);

    // 空の行・列を取り除き、未使用の中間座標を先頭の仮の行、末尾の仮の列で補う。
    // これらの点は元の問い合わせで数えられないので、分布を変えずに置換にできる。
    std::vector<int> a(n), b(n), row(n, -1), col(n, -1), inv(n, -1);
    std::vector<bool> used(n);
    for (int i = n - 1, j = n; i >= 0; --i) {
        if (low[i] >= 0) {
            a[--j] = low[i];
            row[j] = i;
            used[low[i]] = true;
        }
        if (high[i] >= 0) inv[high[i]] = i;
    }
    int l = 0, h = 0;
    for (int j = 0; j < n; ++j) {
        if (!used[j]) a[l++] = j;
        if (inv[j] >= 0) {
            col[h] = j;
            b[h++] = inv[j];
        }
    }
    for (int i = 0; i < n; ++i)
        if (high[i] < 0) b[h++] = i;
    // 積の作業領域は各段で 3n、子の大きさは最大 2n/3。兄弟間で同じ領域を使い回す。
    std::vector<int> c(n), work(9L * n);
    range_lis_product(a, b, c, work);
    for (int i = 0; i < n; ++i)
        if (row[i] >= 0) low[row[i]] = col[c[i]];
    return low;
}

} // namespace internal

// 各 [l, r) の最長増加部分列の長さを入力順に返す。strict = false なら非減少。空区間は 0。
// T の < は狭義弱順序。n = a.size(), q = queries.size() は int に収まること。
// 比較を O(1) として時間 O(n log²(n+2) + q log(n+2))、追加空間 O(n+q)。
template <class T>
std::vector<int> range_lis(const std::vector<T>& a, const std::vector<std::pair<int, int>>& queries, bool strict = true) {
    if (queries.empty()) return {};
    int n = int(a.size()), q = int(queries.size());
    // 同値のとき添字の降順に順位を付けると、等しい要素を同時に選べなくなる。
    std::vector<int> order(n), rank(n);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int i, int j) {
        if (a[i] < a[j]) return true;
        if (a[j] < a[i]) return false;
        return strict ? i > j : i < j;
    });
    for (int i = 0; i < n; ++i) rank[order[i]] = i;
    auto points = internal::range_lis_points(rank);

    // 左端を右から走査し、行 >= l の点を登録して列 < r の個数を引く。
    std::vector<int> head(n, -1), next(q), ans(q);
    for (int i = 0; i < q; ++i) {
        auto [l, r] = queries[i];
        assert(0 <= l && l <= r && r <= n);
        if (l == r) continue;
        next[i] = head[l];
        head[l] = i;
    }
    FenwickTree<int> bit(n);
    for (int l = n - 1; l >= 0; --l) {
        if (points[l] >= 0) bit.add(points[l], 1);
        for (int i = head[l]; i != -1; i = next[i]) {
            int r = queries[i].second;
            ans[i] = r - l - bit.sum(r);
        }
    }
    return ans;
}
