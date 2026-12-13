#pragma once
#include <algorithm>
#include <cassert>
#include <vector>
#include "../convolution/convolution.hpp"
#include "formal_power_series.hpp"

namespace internal::multipoint {

// 各節点に、その下の点についての積 P(t) = ∏(t - x[i]) を持つ。
inline std::vector<std::vector<int>> product_tree(const std::vector<int>& x) {
    int n = int(x.size());
    std::vector<std::vector<int>> tree(2 * n);
    for (int i = 0; i < n; ++i) tree[n + i] = {fps::normalize(-fps::normalize(x[i])), 1};
    for (int i = n - 1; i > 0; --i) tree[i] = convolution(tree[2 * i], tree[2 * i + 1]);
    return tree;
}

inline std::vector<int> evaluate(const std::vector<int>& f, const std::vector<std::vector<int>>& tree) {
    int n = int(tree.size()) / 2, m = int(f.size());
    // 各節点で h[k] = Σ_{j>=k} f[j] [t^(j-k)] 1/rev(P) を 0 <= k < deg(P) について持つ。
    // 葉では rev(P) = 1 - x[i]t なので h[0] = f(x[i])。
    const auto& p = tree[1];
    auto inv = fps_inv({p.rbegin(), p.rend()}, m);
    auto root = convolution(std::vector<int>(f.rbegin(), f.rend()), inv);
    root.resize(m);
    std::reverse(root.begin(), root.end());
    root.resize(n);

    std::vector<int> ans(n);
    auto dfs = [&](auto&& self, int v, const std::vector<int>& h) -> void {
        if (v >= n) {
            ans[v - n] = h[0];
            return;
        }
        // 子の逆元は親の逆元に兄弟の rev(P) を掛けたもの。必要な中央部分だけを取り出す。
        for (int c = 2 * v; c <= 2 * v + 1; ++c) {
            const auto& sibling = tree[c ^ 1];
            auto a = convolution(h, sibling);
            int skip = int(sibling.size()) - 1;
            self(self, c, {a.begin() + skip, a.begin() + h.size()});
        }
    };
    dfs(dfs, 1, root);
    return ans;
}

} // namespace internal::multipoint

// 昇べき順の多項式 f を法 998244353 で各 x[i] に代入し、入力順に返す。点の重複可、空の f は零多項式。
// m = |f|, n = |x| はともに 2^22 以下。時間 O(m log(m+2) + n log²(n+2))、追加空間 O(m + n log(n+2))。
inline std::vector<int> multipoint_evaluation(const std::vector<int>& f, const std::vector<int>& x) {
    namespace fps = internal::fps;
    assert(std::max(f.size(), x.size()) <= (1 << 22));
    if (std::min(f.size(), x.size()) <= 16) {
        std::vector<int> ans(x.size());
        for (int i = 0; i < int(x.size()); ++i) {
            int p = fps::normalize(x[i]);
            for (int j = int(f.size()) - 1; j >= 0; --j) ans[i] = fps::normalize(fps::mul(ans[i], p) + fps::normalize(f[j]));
        }
        return ans;
    }
    namespace mp = internal::multipoint;
    return mp::evaluate(f, mp::product_tree(x));
}

// 法 998244353 で f(x[i]) = y[i] となる次数 n 未満の多項式を、昇べき順で末尾の 0 も含め n 項返す。
// n = |x| = |y| <= 2^22、x[i] は法の下で相異なること。n = 0 なら空列。
// 時間 O(n log²(n+2))、追加空間 O(n log(n+2))。
inline std::vector<int> polynomial_interpolation(const std::vector<int>& x, const std::vector<int>& y) {
    namespace fps = internal::fps;
    namespace mp = internal::multipoint;
    assert(x.size() == y.size() && x.size() <= (1 << 22));
    int n = int(x.size());
    if (!n) return {};

    auto tree = mp::product_tree(x);
    std::vector<int> derivative(n);
    for (int i = 0; i < n; ++i) derivative[i] = fps::mul(i + 1, tree[1][i + 1]);
    auto den = mp::evaluate(derivative, tree);

    // Lagrange 補間の Σ y[i] / P'(x[i]) * P(t) / (t - x[i]) を、葉から兄弟の積を掛けて合成する。
    auto build = [&](auto&& self, int v) -> std::vector<int> {
        if (v >= n) {
            int i = v - n;
            assert(den[i] != 0);
            return {fps::mul(fps::normalize(y[i]), fps::power(den[i], fps::mod - 2))};
        }
        auto a = convolution(self(self, 2 * v), tree[2 * v + 1]);
        auto b = convolution(self(self, 2 * v + 1), tree[2 * v]);
        for (int i = 0; i < int(a.size()); ++i) a[i] = fps::normalize(a[i] + b[i]);
        return a;
    };
    return build(build, 1);
}
