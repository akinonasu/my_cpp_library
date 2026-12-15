#pragma once
#include <cassert>
#include <vector>
#include "../prime.hpp"
#include "convolution_mod.hpp"

// 多次元の巡回畳み込み。各軸の添字をその長さで折り返す。第 0 軸が最下位、0 変数は定数 1 項。
// mod は素数。各軸の長さは mod-1 の正の約数で、積 n は 2^18 以下。a, b は長さ n、係数は任意の int。
// 最長の 1 軸の長さを m、残る長さ 2 以上の軸の長さの和を s とする。原始根探索を除き、
// 時間 O(|shape| + n (s + log(m+1)))（法は固定長整数）、追加空間 O(n)。
inline std::vector<int> multivariate_convolution_cyclic(const std::vector<int>& a, const std::vector<int>& b, const std::vector<int>& shape, int mod) {
    assert(mod >= 2);
    int n = 1, m = 1, step = 1;
    for (int d : shape) {
        assert(d >= 1 && (mod - 1) % d == 0 && d <= (1 << 18) / n);
        if (d > m) {
            m = d;
            step = n;
        }
        n *= d;
    }
    assert(a.size() == b.size() && a.size() == unsigned(n));
    if (n == 1) return convolution_mod(a, b, mod);

    // 最長軸以外は長さ d <= √n <= 512。各軸の DFT を行列で直接計算する。
    // 逆変換は周波数を反転し、全軸ぶんの正規化を最後にまとめる。
    int root = n == m ? 1 : int(prime::primitive_root(mod));
    auto transform = [&](std::vector<int>& v, bool inverse) {
        int stride = 1;
        for (int d : shape) {
            if (d == 1) continue;
            if (stride == step) {
                stride *= d;
                continue;
            }
            long w = prime::pow_mod(root, (mod - 1) / d, mod);
            std::vector<int> mat(d * d), line(d);
            long base = 1;
            for (int i = 0; i < d; ++i) {
                long z = 1;
                for (int j = 0; j < d; ++j) {
                    mat[i * d + j] = int(z);
                    z = z * base % mod;
                }
                base = base * w % mod;
            }
            for (int l = 0; l < n; l += stride * d) {
                for (int r = l; r < l + stride; ++r) {
                    for (int j = 0; j < d; ++j) line[j] = v[r + j * stride];
                    for (int i = 0; i < d; ++i) {
                        __int128_t sum = 0;
                        for (int j = 0; j < d; ++j) sum += long(line[j]) * mat[i * d + j];
                        int x = int(sum % mod);
                        int k = inverse && i ? d - i : i;
                        v[r + k * stride] = x < 0 ? x + mod : x;
                    }
                }
            }
            stride *= d;
        }
    };
    auto x = a, y = b;
    transform(x, false);
    transform(y, false);

    // 残った 1 軸だけは原始 m 乗根を使わず、通常の積の次数 m 以上を折り返す。
    std::vector<int> u(m), v(m);
    for (int l = 0; l < n; l += step * m) {
        for (int r = l; r < l + step; ++r) {
            for (int j = 0; j < m; ++j) {
                u[j] = x[r + j * step];
                v[j] = y[r + j * step];
            }
            auto c = convolution_mod(u, v, mod);
            for (int j = 0; j < m; ++j) {
                long value = c[j];
                if (j + 1 < m) value += c[j + m];
                x[r + j * step] = int(value % mod);
            }
        }
    }
    transform(x, true);
    long scale = prime::pow_mod(n / m, mod - 2, mod);
    for (int& z : x) z = int(z * scale % mod);
    return x;
}
