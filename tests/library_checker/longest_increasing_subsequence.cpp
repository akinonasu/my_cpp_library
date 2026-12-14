#include "algorithm/lis.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    // 狭義単調増加な部分列の値ではなく、元の列での添字を出力する。
    auto indices = lis_restore(a);
    std::cout << indices.size() << '\n';
    for (int i = 0; i < int(indices.size()); ++i) {
        if (i) std::cout << ' ';
        std::cout << indices[i];
    }
    std::cout << '\n';
}
