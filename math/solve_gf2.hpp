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
    std::vector<int> x;  // 自由変数を 0 にした解。解がなければ空。
};

// n 変数・m 本の式 Ax = b (mod 2)。a[i] は長さ n の 01 文字列、b[i] は整数 0 または 1。
// 行数と列数は int に収まること。式が 0 本なら全変数 0 が解。
// w = ⌈(n+1)/64⌉、階数 r として時間 O((m+1)(n+1) + mrw)、追加空間 O(mw+n)。
inline Gf2Solution solve_gf2(int n, const std::vector<std::string>& a, const std::vector<int>& b) {
    assert(n >= 0 && a.size() == b.size() && a.size() <= std::numeric_limits<int>::max());
    int m = int(a.size()), w = n / 64 + 1;
    using Word = std::uint64_t;
    std::vector<std::vector<Word>> row(m);
    auto bit = [&](int i, int j) { return int(row[i][j / 64] >> (j % 64) & 1); };
    for (int i = 0; i < m; ++i) {
        assert(int(a[i].size()) == n && (b[i] == 0 || b[i] == 1));
        row[i].resize(w);
        for (int j = 0; j < n; ++j) {
            assert(a[i][j] == '0' || a[i][j] == '1');
            if (a[i][j] == '1') row[i][j / 64] |= Word(1) << (j % 64);
        }
        row[i][n / 64] |= Word(b[i]) << (n % 64);
    }

    // ピボット列の他の行をすべて消す。右辺も同じ XOR で更新する。
    std::vector<int> pivot;
    int r = 0;
    for (int j = 0; j < n && r < m; ++j) {
        int p = r;
        while (p < m && !bit(p, j)) ++p;
        if (p == m) continue;
        std::swap(row[r], row[p]);
        for (int i = 0; i < m; ++i) {
            if (i == r || !bit(i, j)) continue;
            for (int k = j / 64; k < w; ++k) row[i][k] ^= row[r][k];
        }
        pivot.push_back(j);
        ++r;
    }
    for (int i = r; i < m; ++i)
        if (bit(i, n)) return {r, false, {}};  // 0 = 1
    std::vector<int> x(n);
    for (int i = 0; i < r; ++i) x[pivot[i]] = bit(i, n);
    return {r, true, std::move(x)};
}
