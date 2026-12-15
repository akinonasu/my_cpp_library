#include "graph/lowlink.hpp"
#include "utility/input.hpp"

#include <iostream>

int main() {
    int n = read_val<int>();
    int m = read_val<int>();
    // read_graph は 1 始まりの辺を 0 始まりの無向隣接リストに変換する。
    auto g = read_graph(n, m);
    // 取り除くと非連結になる辺は、lowlink が列挙した橋そのもの。
    std::cout << lowlink(g).bridges.size() << '\n';
}
