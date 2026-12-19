#include "graph/functional_graph.hpp"

#include <cassert>
#include <vector>

int main() {
    // 0-1 は閉路のみ、2-4 は ρ 型、5-8 は分岐あり、9 は自己ループのみ。
    const std::vector<int> to{1, 0, 3, 4, 3, 7, 7, 8, 8, 9};
    const std::vector<int> want{2, 5, 6};
    FunctionalGraph fg(int(to.size()));
    for (int v = 0; v < int(to.size()); ++v) fg.add_edge(v, to[v]);
    assert(fg.sources() == want);
    fg.build();
    assert(fg.sources() == want);

    std::vector<std::vector<int>> starts(fg.cycles.size());
    for (int v : fg.sources()) starts[fg.cycle_id[v]].push_back(v);
    assert(starts[fg.cycle_id[0]].empty());
    assert(starts[fg.cycle_id[4]] == std::vector<int>({2}));
    assert(starts[fg.cycle_id[8]] == std::vector<int>({5, 6}));
    assert(starts[fg.cycle_id[9]].empty());
    assert(fg.root[2] == 3 && fg.root[5] == 8);

    FunctionalGraph empty(0);
    assert(empty.sources().empty());
    empty.build();
    assert(empty.sources().empty());
}
