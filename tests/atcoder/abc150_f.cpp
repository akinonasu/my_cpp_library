#include "string/z_algorithm.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> a(n), b(n);
    for (int& v : a) std::cin >> v;
    for (int& v : b) std::cin >> v;

    // 隣接要素の XOR を取ると、全要素に共通の x が消える。
    // b の差分列の後ろに a の差分列を 2 周並べ、各ずらし幅をまとめて照合する。
    std::vector<int> diff(3 * n);
    for (int i = 0; i < n; ++i) {
        int j = (i + 1) % n;
        diff[i] = b[i] ^ b[j];
        diff[n + i] = diff[2 * n + i] = a[i] ^ a[j];
    }
    auto z = z_algorithm(diff);
    for (int k = 0; k < n; ++k) {
        // 差分列が一致すれば、先頭から決まる x で全要素が一致する。
        if (z[n + k] >= n) std::cout << k << ' ' << (a[k] ^ b[0]) << '\n';
    }
}
