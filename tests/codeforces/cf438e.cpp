#include "math/polynomial/formal_power_series.hpp"

#include <cassert>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    constexpr int mod = 998244353;
    int n, m;
    std::cin >> n >> m;

    // 許される重みの母関数を A とし、平方根に渡す 1 - 4A を作る。
    std::vector<int> radicand(m + 1);
    radicand[0] = 1;
    for (int i = 0; i < n; ++i) {
        int weight;
        std::cin >> weight;
        if (weight <= m) radicand[weight] = -4;
    }

    // 空の木を含めると、根と左右の部分木から T = 1 + A*T^2。
    // 定数項が 1 の解は T = 2 / (1 + sqrt(1 - 4A))。次数 m まで求める。
    auto [ok, root] = fps_sqrt(radicand, m + 1);
    assert(ok && root[0] == 1);
    ++root[0];
    const auto half = fps_inv(root, m + 1);
    for (int s = 1; s <= m; ++s)
        std::cout << 2L * half[s] % mod << '\n';
}
