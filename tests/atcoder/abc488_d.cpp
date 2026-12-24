#include "graph/functional_graph.hpp"
#include "utility/input.hpp"

#include <iostream>
#include <vector>

int main() {
    int n = read_val<int>();
    FunctionalGraph g(read_vec<int>(n, true));

    // 一度合流すると離れない。n 歩後は全員が閉路上にいて、別の部屋からはもう合流できない。
    std::vector<int> count(n);
    long ans = 0;
    for (int v = 0; v < n; ++v) {
        int room = g.jump(v, n);
        ans += count[room]++;
    }
    std::cout << ans << '\n';
}
