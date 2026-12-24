#include "graph/functional_graph.hpp"
#include "utility/input.hpp"

#include <iostream>

int main() {
    int n = read_val<int>();
    long k = read_val<long>();
    FunctionalGraph g(read_vec<int>(n, true));

    auto a = read_vec<int>(n);
    // 位置 i の値は、参照先を K 回たどった位置の初期値。
    for (int i = 0; i < n; ++i) {
        if (i) std::cout << ' ';
        std::cout << a[g.jump(i, k)];
    }
    std::cout << '\n';
}
