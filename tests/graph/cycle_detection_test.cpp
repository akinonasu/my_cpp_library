#include "graph/cycle_detection.hpp"

#include <cassert>
#include <utility>
#include <vector>

using Graph = std::vector<std::vector<int>>;

int main() {
    assert(!CycleDetector(Graph{}).find_cycle().ok);
    assert(!CycleDetector(Graph(1), false).find_odd_cycle().ok);

    const Graph g{{2, 1}, {2}, {}};
    CycleDetector directed(g);
    assert(!directed.find_cycle().ok);
    assert(directed.add_edge(2, 0) == 3);
    assert((directed.find_cycle().edges == std::vector<int>{0, 3}));
    assert(directed.find_odd_cycle().ok);

    // 無向辺を二重に数えず、平行辺には異なる ID を付ける。
    CycleDetector undirected(Graph{{1}, {0, 2}, {1}}, false);
    assert(!undirected.find_cycle().ok);
    assert(undirected.add_edge(1, 2) == 2);
    assert((undirected.find_even_cycle().edges == std::vector<int>{1, 2}));
    CycleDetector multi(Graph{{1, 0, 0, 1}, {0, 0}}, false);
    assert(multi.find_odd_cycle().edges == std::vector<int>{1});
    assert((multi.find_even_cycle().edges == std::vector<int>{0, 2}));
    assert(multi.add_edge(0, 1) == 3);

    // 入力順が始点の順と異なるときも、辺リスト版の ID は入力順。
    const std::vector<std::pair<int, int>> edges{{2, 0}, {0, 1}, {1, 2}};
    CycleDetector ordered(3, edges);
    assert((ordered.find_cycle().edges == std::vector<int>{1, 2, 0}));
    assert(ordered.add_edge(2, 2) == 3);
    CycleDetector parallel(2, {{1, 0}, {1, 0}}, false);
    assert((parallel.find_cycle().edges == std::vector<int>{0, 1}));
}
