#include "data_structure/concat_dag.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;
    // どの連結でも、先頭 10^18 文字より後ろが答えに使われることはない。
    ConcatDag<char> s(1'000'000'000'000'000'000L);
    s.singleton('0');
    s.singleton('1');
    while (q--) {
        int l, r;
        long x;
        std::cin >> l >> r >> x;
        int id = s.concat(l, r);
        std::cout << s.get(id, x - 1) << '\n';
    }
}
