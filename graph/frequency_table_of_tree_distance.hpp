#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <vector>
#include "../math/convolution/convolution_mod.hpp"
#include "centroid_decomposition.hpp"

namespace internal::tree_distance {

// 重心までの距離の度数分布を畳み込み、重心を通る頂点対を加算する。
inline void add_pairs(const std::vector<int>& a, const std::vector<int>& b, int vertices, std::vector<long>& ans) {
    if (a.size() <= 128) {
        for (int i = 0; i < int(a.size()); ++i)
            for (int j = 1; j < int(b.size()); ++j) ans[i + j] += long(a[i]) * b[j];
        return;
    }
    int n = int(a.size() + b.size() - 1);
    int size = int(std::bit_ceil(unsigned(n)));
    auto multiply = [&]<int mod>() {
        auto x = a, y = b;
        x.resize(size);
        y.resize(size);
        convolution_mod_ntt<mod, 3>(x, false);
        convolution_mod_ntt<mod, 3>(y, false);
        for (int i = 0; i < size; ++i) x[i] = int(long(x[i]) * y[i] % mod);
        convolution_mod_ntt<mod, 3>(x, true);
        return x;
    };
    // 各係数は max(a) × sum(b) 以下。1 素数で足りなければ 2 素数の積まで復元する。
    constexpr int p = 469762049, q = 998244353;
    auto x = multiply.template operator()<p>();
    for (int d = 1; d < n; ++d) ans[d] += x[d];
    if (long(*std::max_element(a.begin(), a.end())) * vertices < p) return;
    auto y = multiply.template operator()<q>();
    constexpr long inv_p = convolution_mod_power<q>(p, q - 2);
    for (int d = 1; d < n; ++d) ans[d] += p * ((y[d] - x[d] + q) * inv_p % q);
}

} // namespace internal::tree_distance

// 重みなし無向森で、距離 d の頂点対 (u, v), u < v の個数を長さ n の配列で返す。
// 各辺は両方向に記録し、n <= 2^23。別成分の対は対象外。空なら空、他は ans[0] = 0。
// 時間 O(n log²(n+1))、追加空間 O(n)。深い木でも再帰を使わない。
inline std::vector<long> frequency_table_of_tree_distance(const std::vector<std::vector<int>>& g) {
    assert(g.size() <= (1 << 23));
    int n = int(g.size());
    std::vector<long> ans(n);
    auto cd = centroid_decomposition(g);
    struct Visit {
        int v, parent, dist;
    };
    std::vector<Visit> stack;
    std::vector<std::vector<int>> branches;
    for (int c = 0; c < n; ++c) {
        if (cd.component_size[c] == 1) continue;
        // より浅い重心を除き、c を取り除いた各枝で距離を集計する。
        branches.clear();
        for (int s : g[c]) {
            if (cd.depth[s] <= cd.depth[c]) continue;
            auto& count = branches.emplace_back(1, 0);
            stack.push_back({s, c, 1});
            while (!stack.empty()) {
                auto [v, parent, d] = stack.back();
                stack.pop_back();
                if (int(count.size()) == d) count.push_back(0);
                ++count[d];
                for (int u : g[v])
                    if (u != parent && cd.depth[u] > cd.depth[c]) stack.push_back({u, v, d + 1});
            }
        }
        // 短い枝から合流すると、各畳み込みの長さは追加する枝の長さの 2 倍以下。
        std::sort(branches.begin(), branches.end(), [](const auto& a, const auto& b) { return a.size() < b.size(); });
        std::vector<int> seen{1};
        for (const auto& count : branches) {
            internal::tree_distance::add_pairs(seen, count, cd.component_size[c], ans);
            seen.resize(count.size());
            for (int d = 1; d < int(count.size()); ++d) seen[d] += count[d];
        }
    }
    return ans;
}
