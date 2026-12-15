#include "graph/three_edge_connected_components.hpp"

#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

// 0, 1, 2 本の削除を全列挙し、残った辺の両端のラベルを順にそろえて連結性を判定する。
void check(int n, const std::vector<std::pair<int, int>>& edges, std::mt19937& rng) {
    std::vector<std::vector<int>> g(n);
    for (auto [u, v] : edges) {
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for (auto& adj : g) std::shuffle(adj.begin(), adj.end(), rng);
    auto groups = three_edge_connected_components(g);
    std::vector<int> id(n, -1);
    for (int i = 0; i < int(groups.size()); ++i) {
        assert(!groups[i].empty() && std::is_sorted(groups[i].begin(), groups[i].end()));
        for (int v : groups[i]) {
            assert(0 <= v && v < n && id[v] == -1);
            id[v] = i;
        }
    }
    assert(std::find(id.begin(), id.end(), -1) == id.end());

    int m = int(edges.size());
    std::vector<std::vector<char>> same(n, std::vector<char>(n, true));
    std::vector<int> label(n);
    for (int a = -1; a < m; ++a) {
        for (int b = a; b < m; ++b) {
            std::iota(label.begin(), label.end(), 0);
            for (int j = 0; j < m; ++j) {
                if (j == a || j == b) continue;
                auto [u, v] = edges[j];
                int from = label[u], to = label[v];
                std::replace(label.begin(), label.end(), from, to);
            }
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < i; ++j) {
                    if (label[i] != label[j]) same[i][j] = false;
                }
            }
        }
    }
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < i; ++j) assert((id[i] == id[j]) == same[i][j]);
    }
}

int main() {
    std::mt19937 rng(28513);
    check(0, {}, rng);
    check(1, {{0, 0}}, rng);
    check(5, {{0, 1}, {0, 1}, {1, 2}, {1, 2}, {1, 2}, {0, 0}, {2, 2}, {3, 4}}, rng);
    check(5, {{0, 2}, {2, 1}, {0, 3}, {3, 1}, {0, 4}, {4, 1}}, rng);
    for (int t = 0; t < 3000; ++t) {
        int n = 1 + rng() % 9, m = rng() % 16;
        std::vector<std::pair<int, int>> edges(m);
        for (auto& [u, v] : edges) {
            u = rng() % n;
            v = rng() % n;
        }
        check(n, edges, rng);
    }

    // 深い DFS 木。両端に 2 本足すと、途中の頂点を含めず両端だけが同じ成分になる。
    int n = 200000;
    std::vector<std::vector<int>> path(n);
    for (int i = 1; i < n; ++i) {
        path[i - 1].push_back(i);
        path[i].push_back(i - 1);
    }
    for (int i = 0; i < 2; ++i) {
        path.front().push_back(n - 1);
        path.back().push_back(0);
    }
    auto groups = three_edge_connected_components(path);
    assert(int(groups.size()) == n - 1);
    assert(std::count(groups.begin(), groups.end(), std::vector{0, n - 1}) == 1);
}
