#include <bit>
#include <iostream>
#include <string>
#include <vector>

#include "math/convolution/convolution.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s, t;
    std::cin >> s >> t;
    int n = int(s.size()), m = int(t.size());
    constexpr int mod = 998244353;

    // 両方とも固定文字の位置だけで (x - y)^2 を足す。総和は 25^2 × 2^19 < mod。
    auto term = [](char c, int k) {
        if (c == '*') return 0;
        if (k == 0) return 1;
        int x = c - 'a';
        return k == 1 ? x : x * x;
    };

    // 長さを n 以上にすると、巡回畳み込みで折り返すのは使わない m-1 番目未満だけ。
    int size = int(std::bit_ceil(unsigned(n)));
    std::vector<int> sum(size);
    for (int k = 0; k <= 2; ++k) {
        std::vector<int> a(size), b(size);
        for (int i = 0; i < n; ++i) a[i] = term(s[i], k);
        for (int i = 0; i < m; ++i) b[m - 1 - i] = term(t[i], 2 - k);
        ntt(a);
        ntt(b);
        long weight = k == 1 ? -2 : 1;
        for (int i = 0; i < size; ++i) {
            sum[i] = int((sum[i] + weight * a[i] * b[i]) % mod);
            if (sum[i] < 0) sum[i] += mod;
        }
    }

    // 3 項を足した後に逆変換を 1 回だけ行う。
    ntt(sum, true);
    for (int i = m - 1; i < n; ++i) std::cout << (sum[i] == 0);
    std::cout << '\n';
}
