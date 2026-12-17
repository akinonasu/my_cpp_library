#include "math/convolution/bitwise_convolution.hpp"
#include "math/modint.hpp"

#include <bit>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, k;
    std::cin >> n >> m >> k;
    std::vector<int> freq(1);
    for (int i = 0; i < n; ++i) {
        int x;
        std::cin >> x;
        if (x >= int(freq.size())) freq.resize(std::bit_ceil(unsigned(x + 1)));
        ++freq[x];
    }

    // 各変換先で、要素を選ぶときの符号が +1 になる個数 b は (N + 変換値) / 2。
    // 長さを x の次数にすると H_b = (1+x)^b (1-x)^(N-b) となる。
    xor_transform(freq);

    // x^M = 1 として H_0 を求める。定数項は長さが M の倍数の寄与をまとめたもの。
    std::vector<mint> h(m), offset(m), weight(n + 1);
    h[0] = 1;
    for (int i = 0; i < n; ++i) {
        mint last = h[m - 1];
        for (int j = m - 1; j > 0; --j) h[j] -= h[j - 1];
        h[0] -= last;
    }
    weight[0] = h[0];

    // (1-x) H_{b+1} = (1+x) H_b から次の各係数と定数項の差が求まる。
    // 係数和 H_{b+1}(1) は b+1 = N のときだけ 2^N なので、定数項も復元できる。
    mint inv_m = mint(m).inv();
    for (int b = 0; b < n; ++b) {
        mint total = b + 1 == n ? mint(2).pow(n) : 0;
        for (int j = 1; j < m; ++j) {
            offset[j] = offset[j - 1] + h[j] + h[j - 1];
            total -= offset[j];
        }
        weight[b + 1] = total * inv_m;
        for (int j = 0; j < m; ++j) h[j] = weight[b + 1] + offset[j];
    }

    // 逆変換で XOR 値別の個数に戻す。空列は XOR が 0 で K > 0 なので寄与しない。
    int size = int(freq.size());
    std::vector<mint> count(size);
    for (int i = 0; i < size; ++i) count[i] = weight[(n + freq[i]) / 2];
    xor_transform(count, true);
    mint ans = 0;
    for (int i = 1; i < size; ++i) ans += count[i] * mint(i).pow(k);
    std::cout << ans << '\n';
}
