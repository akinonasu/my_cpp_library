#include "math/polynomial/taylor_shift.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, c;
    std::cin >> n >> c;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    // f(x+c) の係数を、入力と同じく定数項から順に出力する。
    auto b = taylor_shift(a, c);
    for (int i = 0; i < n; ++i) std::cout << b[i] << (i + 1 == n ? '\n' : ' ');
}
