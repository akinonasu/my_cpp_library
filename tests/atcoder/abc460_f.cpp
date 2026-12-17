#include "graph/active_tree_diameter.hpp"
#include "utility/input.hpp"

#include <iostream>

int main() {
    int n = read_val<int>();
    auto g = read_graph(n, n - 1);

    // 初めは全頂点が黒。白い頂点も経路上には残し、端点に選べる頂点だけを切り替える。
    ActiveTreeDiameter black(g, true);
    int q = read_val<int>();
    while (q--) {
        black.toggle(read_val<int>() - 1);
        std::cout << black.diameter().length << '\n';
    }
}
