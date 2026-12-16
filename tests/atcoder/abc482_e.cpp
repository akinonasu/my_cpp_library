#include "graph/bfs.hpp"
#include "graph/tree_diameter.hpp"
#include "utility/input.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    int n = read_val<int>();
    auto g = read_graph(n, n - 1);
    auto color = read_vec<int>(n, true);

    auto centers = tree_centers(g);
    auto dist = bfs(g, centers);
    int deepest = *std::max_element(dist.begin(), dist.end());

    // 中心が 1 頂点ならその頂点、2 頂点なら両者を結ぶ辺を除いて木を分ける。
    // 異なる成分から中心までの距離が最大の頂点を 1 つずつ選ぶと、ちょうど直径になる。
    const auto& roots = centers.size() == 1 ? g[centers[0]] : centers;
    long ans = 0;
    std::vector<int> count(n), component;
    for (int root : roots) {
        component.clear();
        component.push_back(root);
        for (int i = 0; i < int(component.size()); ++i) {
            int v = component[i];
            if (dist[v] == deepest) ans += count[color[v]];
            for (int to : g[v]) {
                if (dist[to] > dist[v]) component.push_back(to);
            }
        }
        // 同じ成分の頂点同士を組にしないよう、色の個数は最後にまとめて更新する。
        for (int v : component) {
            if (dist[v] == deepest) ++count[color[v]];
        }
    }
    std::cout << ans << '\n';
}
