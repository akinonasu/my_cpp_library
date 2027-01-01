// ABC491向け独自練習問題（公式問題の解答ではありません）。
// Source: https://github.com/akinonasu/my_cpp_library/blob/main/math/predictions/abc491/one_day_shortcut/solution.cpp
#include <algorithm>
#include <bit>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < n - 1; ++i) {
        int a, b;
        std::cin >> a >> b;
        --a;
        --b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    std::vector<int> parent(n, -1), depth(n), size(n, 1), order{0};
    std::vector<long> total(n);
    order.reserve(n);
    parent[0] = 0;
    for (int i = 0; i < n; ++i) {
        int u = order[i];
        for (int v : g[u]) {
            if (v == parent[u]) continue;
            parent[v] = u;
            depth[v] = depth[u] + 1;
            total[0] += depth[v];
            order.push_back(v);
        }
    }
    for (int i = n - 1; i > 0; --i) {
        int u = order[i];
        size[parent[u]] += size[u];
    }
    for (int i = 1; i < n; ++i) {
        int u = order[i];
        total[u] = total[parent[u]] + n - 2L * size[u];
    }
    int log = std::bit_width(unsigned(n));
    std::vector<std::vector<int>> up(log, std::vector<int>(n));
    up[0] = parent;
    for (int j = 1; j < log; ++j) {
        for (int u = 0; u < n; ++u) up[j][u] = up[j - 1][up[j - 1][u]];
    }
    auto lift = [&](int u, int k) {
        for (int j = 0; k > 0; ++j, k >>= 1) {
            if (k & 1) u = up[j][u];
        }
        return u;
    };
    auto lca = [&](int u, int v) {
        if (depth[u] < depth[v]) std::swap(u, v);
        u = lift(u, depth[u] - depth[v]);
        if (u == v) return u;
        for (int j = log - 1; j >= 0; --j) {
            if (up[j][u] != up[j][v]) {
                u = up[j][u];
                v = up[j][v];
            }
        }
        return parent[u];
    };
    auto dist = [&](int u, int v) {
        return depth[u] + depth[v] - 2 * depth[lca(u, v)];
    };
    // u から v への経路上で u から k 辺進んだ頂点。
    auto kth = [&](int u, int v, int k) {
        int w = lca(u, v);
        int left = depth[u] - depth[w], right = depth[v] - depth[w];
        if (k <= left) return lift(u, k);
        return lift(v, left + right - k);
    };
    while (q--) {
        int s, u, v;
        std::cin >> s >> u >> v;
        --s;
        --u;
        --v;
        int du = dist(s, u), dv = dist(s, v);
        if (du > dv) {
            std::swap(u, v);
            std::swap(du, dv);
        }
        int h = du + 1, d = dv;
        if (h >= d) {
            std::cout << total[s] << '\n';
            continue;
        }
        int k = (d + h) / 2 + 1;
        int t = kth(s, v, k - 1), z = kth(s, v, k);
        // 辺 t-z を切ったときの z 側の頂点数。
        long m = parent[z] == t ? size[z] : n - size[t];
        long benefit = m * (k - h) + (n - m) * (d - k) + total[z] - total[v];
        std::cout << total[s] - benefit << '\n';
    }
}
