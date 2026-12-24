#include "graph/functional_graph.hpp"

#include <cassert>
#include <limits>
#include <random>
#include <utility>
#include <vector>

void check(const std::vector<int>& to) {
    int n = int(to.size());
    FunctionalGraph fg(to);
    FunctionalGraph old(n);
    std::vector<int> in_deg(n), sources;
    for (int v = 0; v < n; ++v) {
        old.add_edge(v, to[v]);
        ++in_deg[to[v]];
    }
    for (int v = 0; v < n; ++v) {
        if (in_deg[v] == 0) sources.push_back(v);
    }
    assert(old.sources() == sources);
    old.build();

    // 既存の構築手順と公開分解結果まで一致すること。
    assert(fg.n == n && fg.to == to);
    assert(fg.in_deg == in_deg && fg.sources() == sources);
    assert(fg.cycle_id == old.cycle_id && fg.cycles == old.cycles);
    assert(fg.pos_in_cycle == old.pos_in_cycle);
    assert(fg.dist_to_cycle == old.dist_to_cycle && fg.root == old.root);
    assert(fg.log_steps == old.log_steps && fg.up == old.up);

    // 独立に、頂点を繰り返すまで 1 歩ずつたどる。
    for (int u = 0; u < n; ++u) {
        std::vector<int> path, first(n, -1);
        int v = u;
        while (first[v] == -1) {
            first[v] = int(path.size());
            path.push_back(v);
            v = to[v];
        }
        int tail = first[v], len = int(path.size()) - tail;
        assert(fg.root[u] == v && fg.dist_to_cycle[u] == tail);
        assert(fg.in_cycle(u) == (tail == 0) && fg.cycle_length(u) == len);
        assert(fg.cycle_id[u] == fg.cycle_id[v]);
        auto jump = [&](long k) {
            int expected = k < tail ? path[k] : path[tail + (k - tail) % len];
            assert(fg.jump(u, k) == expected && old.jump(u, k) == expected);
        };
        for (long k = 0; k <= 2 * n; ++k) jump(k);
        jump(1000000000000000000L);
        jump(std::numeric_limits<long>::max());
        for (int w = 0; w < n; ++w) {
            assert(fg.dist(u, w) == first[w] && old.dist(u, w) == first[w]);
        }
    }
}

int main() {
    check({});
    check({0});
    check({1, 0, 3, 4, 3, 4, 4, 7});

    // N <= 5 の全ての行き先配列（同じ行き先・自己ループも含む）。
    for (int n = 1; n <= 5; ++n) {
        std::vector<int> to(n);
        while (true) {
            check(to);
            int v = 0;
            while (v < n && ++to[v] == n) to[v++] = 0;
            if (v == n) break;
        }
    }
    std::mt19937 rng(137);
    for (int t = 0; t < 500; ++t) {
        int n = int(rng() % 60) + 1;
        std::vector<int> to(n);
        for (int& v : to) v = int(rng() % n);
        check(to);
    }

    // 競技でよく使う最大規模。長いしっぽと閉路、値渡しによる移動も確認。
    constexpr int n = 200000;
    std::vector<int> to(n);
    for (int i = 0; i < n - 1; ++i) to[i] = i + 1;
    to[n - 1] = n - 2;
    const int* data = to.data();
    FunctionalGraph fg(std::move(to));
    assert(fg.to.data() == data);
    assert(fg.sources() == std::vector<int>({0}));
    assert(fg.root[0] == n - 2 && fg.dist_to_cycle[0] == n - 2);
    assert(fg.cycle_length(0) == 2 && fg.dist(0, n - 1) == n - 1);
    assert(fg.dist(n - 1, 0) == -1 && fg.jump(0, n - 3) == n - 3);
    assert(fg.jump(0, std::numeric_limits<long>::max()) == n - 1);
    FunctionalGraph single(std::vector<int>{0});
    single.dump();
}
