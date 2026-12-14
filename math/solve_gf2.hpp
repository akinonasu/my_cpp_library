#pragma once
#include <cassert>
#include <cstdint>
#include <limits>
#include <string>
#include <utility>
#include <vector>

// GF(2) 上の連立一次方程式の結果。解がなくても係数行列の階数は返す。
struct Gf2Solution {
    int rank;
    bool solvable;
    std::vector<int> x; // 自由変数を 0 にした解。解がなければ空。
};

// 解があるとき、x に basis の任意の部分集合の XOR を加えると全解を重複なく得る。
struct Gf2SolutionSpace {
    int rank;
    bool solvable;
    std::vector<int> x;
    std::vector<std::string> basis; // 自由変数の添字順。解がなければ x とともに空。
};

namespace internal {
struct Gf2Reduced {
    std::vector<std::vector<std::uint64_t>> row;
    std::vector<int> pivot;
    int bit(int i, long j) const { return int(row[i][j / 64] >> (j % 64) & 1); }
};

// 拡大行列 [A | b] を 64 ビットずつ掃き出す。b を省略した正方行列では [A | I] を使う。
inline Gf2Reduced gf2_reduce(int n, const std::vector<std::string>& a, const std::vector<int>* b = nullptr) {
    assert(n >= 0 && a.size() <= std::numeric_limits<int>::max());
    int m = int(a.size());
    assert(b ? a.size() == b->size() : n == m);
    int w = int((long(n) + (b ? 1 : n) + 63) / 64);
    Gf2Reduced mat;
    auto& row = mat.row;
    row.resize(m);
    for (int i = 0; i < m; ++i) {
        assert(int(a[i].size()) == n);
        row[i].resize(w);
        for (int j = 0; j < n; ++j) {
            assert(a[i][j] == '0' || a[i][j] == '1');
            row[i][j / 64] |= std::uint64_t(a[i][j] - '0') << (j % 64);
        }
        long j = b ? n : long(n) + i;
        int rhs = b ? (*b)[i] : 1;
        assert(rhs == 0 || rhs == 1);
        row[i][j / 64] |= std::uint64_t(rhs) << (j % 64);
    }
    int r = 0;
    for (int j = 0; j < n && r < m; ++j) {
        int p = r;
        while (p < m && !mat.bit(p, j)) ++p;
        if (p == m) {
            if (!b) break; // 正方行列のピボットが欠けたら逆行列はない。
            continue;
        }
        std::swap(row[r], row[p]);
        for (int i = 0; i < m; ++i) {
            if (i == r || !mat.bit(i, j)) continue;
            for (int k = j / 64; k < w; ++k) row[i][k] ^= row[r][k];
        }
        mat.pivot.push_back(j);
        ++r;
    }
    return mat;
}

inline Gf2SolutionSpace gf2_solve(int n, const std::vector<std::string>& a, const std::vector<int>& b, bool with_basis) {
    auto mat = gf2_reduce(n, a, &b);
    int r = int(mat.pivot.size());
    for (int i = r; i < int(a.size()); ++i)
        if (mat.bit(i, n)) return {r, false, {}, {}}; // 0 = 1
    Gf2SolutionSpace ans{r, true, std::vector<int>(n), {}};
    for (int i = 0; i < r; ++i) ans.x[mat.pivot[i]] = mat.bit(i, n);
    if (!with_basis) return ans;
    ans.basis.reserve(n - r);
    for (int j = 0, p = 0; j < n; ++j) {
        if (p < r && mat.pivot[p] == j) {
            ++p;
            continue;
        }
        // 自由変数 j のみを 1 にする。GF(2) の引き算は足し算と同じ。
        auto& v = ans.basis.emplace_back(n, '0');
        v[j] = '1';
        for (int i = 0; i < r; ++i) v[mat.pivot[i]] += mat.bit(i, j);
    }
    return ans;
}
} // namespace internal

// n 変数・m 本の式 Ax = b (mod 2)。a[i] は長さ n の 01 文字列、b[i] は整数 0 または 1。
// 行数と列数は int に収まること。式が 0 本なら全変数 0 が解。
// w = ⌈(n+1)/64⌉、階数 r として時間 O((m+1)(n+1) + mrw)、追加空間 O(mw+n)。
inline Gf2Solution solve_gf2(int n, const std::vector<std::string>& a, const std::vector<int>& b) {
    auto result = internal::gf2_solve(n, a, b, false);
    return {result.rank, result.solvable, std::move(result.x)};
}

// solve_gf2 と同じ入力に対し、解があるときは解空間の基底も返す。
// 基底の生成に時間・空間ともに O(n(n-r)) を追加で使う。
inline Gf2SolutionSpace solve_gf2_space(int n, const std::vector<std::string>& a, const std::vector<int>& b) {
    return internal::gf2_solve(n, a, b, true);
}

// 長さ n の 01 文字列を n 行並べた正方行列の逆行列を同じ形式で返す。
// 特異なら {false, {}}、0 次なら {true, {}}。時間 O(n²⌈2n/64⌉)、追加空間 O(n²)。
inline std::pair<bool, std::vector<std::string>> inverse_gf2(const std::vector<std::string>& a) {
    assert(a.size() <= std::numeric_limits<int>::max());
    int n = int(a.size());
    auto mat = internal::gf2_reduce(n, a);
    if (int(mat.pivot.size()) != n) return {false, {}};
    std::vector<std::string> inv(n, std::string(n, '0'));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) inv[i][j] += mat.bit(i, long(n) + j);
    return {true, std::move(inv)};
}
