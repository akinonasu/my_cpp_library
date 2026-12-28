#include "graph/directed_graph.hpp"
#include "graph/topological_sort.hpp"

#include <cassert>
#include <vector>

int main() {
    DirectedGraph empty(0);
    assert(empty.size() == 0);
    assert(DirectedGraph(std::vector<std::vector<int>>{}).size() == 0);
    assert(topological_sort(empty.adj()).first);

    auto old_api = &topological_sort;
    assert(old_api({{}}, false).first);
    assert(!old_api({{0}}, false).first);

    DirectedGraph ordered(3);
    const auto& adjacency = ordered.adj();
    ordered.add_edge(0, 2);
    ordered.add_edge(0, 1);
    ordered.add_edge(0, 2);
    assert((adjacency[0] == std::vector<int>{2, 1, 2}));
    assert(adjacency[1].empty() && adjacency[2].empty());
    assert((topological_sort(adjacency, true).second == std::vector<int>{0, 1, 2}));
    ordered.add_edge(2, 2);
    assert(!topological_sort(adjacency).first);

    // 3 頂点の全ての辺集合で、既存の隣接リストと同じ挙動を確認する。
    for (int mask = 0; mask < (1 << 9); ++mask) {
        DirectedGraph g(3);
        std::vector<std::vector<int>> raw(3);
        for (int from = 0; from < 3; ++from) {
            for (int to = 0; to < 3; ++to) {
                if (!(mask >> (3 * from + to) & 1)) continue;
                g.add_edge(from, to);
                raw[from].push_back(to);
            }
        }
        assert(g.adj() == raw);
        DirectedGraph copy(raw);
        assert(copy.adj() == raw);
        copy.add_edge(2, 0);
        assert(copy.adj()[2].size() == raw[2].size() + 1);
        assert(topological_sort(g.adj()) == topological_sort(raw));
        assert(topological_sort(g.adj(), true) == topological_sort(raw, true));
    }
}
