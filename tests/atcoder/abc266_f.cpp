#include "data_structure/unionfind/unionfind.hpp"
#include "graph/lowlink.hpp"
#include "utility/input.hpp"

#include <iostream>

int main() {
    int n = read_val<int>();
    auto g = read_graph(n, n);

    // 閉路の辺を通るなら反対側を回れる。一意な道だけを残すため、橋だけで結ぶ。
    UnionFind uf(n);
    for (auto [u, v] : lowlink(g).bridges) uf.merge(u, v);

    int q = read_val<int>();
    while (q--) {
        auto [x, y] = read_pair<int, int>();
        std::cout << (uf.same(x - 1, y - 1) ? "Yes" : "No") << '\n';
    }
}
