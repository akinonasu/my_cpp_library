#include "string/kmp.hpp"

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
    // a の差分列を周期列として、b の差分列を照合する。
    std::vector<int> da(n), db(n);
    for (int i = 0; i < n; ++i) {
        int j = (i + 1) % n;
        da[i] = a[i] ^ a[j];
        db[i] = b[i] ^ b[j];
    }
    for (int k : cyclic_match_positions(da, db)) {
        // 差分列が一致すれば、先頭から決まる x で全要素が一致する。
        std::cout << k << ' ' << (a[k] ^ b[0]) << '\n';
    }
}
