#pragma once
#include <cassert>
#include <vector>

// 整数成分の n 次正方行列の行列式を、合成数を含む正の法 mod で [0, mod) に直して返す。
// 成分は int または long で負数も可。空行列は 1 % mod。
// 時間 O(n^2 (n + log mod))、追加空間 O(n^2)。
template <class T>
int matrix_det_arbitrary_mod(const std::vector<std::vector<T>>& a, int mod) {
    assert(mod >= 1);
    if (mod == 1) return 0;
    int n = int(a.size());
    std::vector<std::vector<int>> b(n, std::vector<int>(n));
    for (int i = 0; i < n; ++i) {
        assert(int(a[i].size()) == n);
        for (int j = 0; j < n; ++j) {
            int x = int(a[i][j] % mod);
            b[i][j] = x < 0 ? x + mod : x;
        }
    }

    long det = 1;
    for (int i = 0; i < n; ++i) {
        auto& pivot = b[i];
        for (int j = i + 1; j < n; ++j) {
            auto& row = b[j];
            // 整数の互除法で下の成分を消す。逆元は不要で、行交換だけが符号を変える。
            // 余りが 0 でないたびにピボットは小さくなり、2 回で半分以下になる。
            while (row[i] != 0) {
                if (pivot[i] == 0 || row[i] < pivot[i]) {
                    pivot.swap(row);
                    det = -det;
                    continue;
                }
                long q = row[i] / pivot[i];
                for (int k = i; k < n; ++k) {
                    int x = int((row[k] - q * pivot[k]) % mod);
                    row[k] = x < 0 ? x + mod : x;
                }
            }
        }
        det = det * pivot[i] % mod;
        if (det == 0) return 0;
    }
    return int(det < 0 ? det + mod : det);
}
