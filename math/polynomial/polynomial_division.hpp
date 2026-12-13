#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>
#include "../convolution/convolution.hpp"
#include "formal_power_series.hpp"

// 法 998244353 で f = qg + r, deg(r) < deg(g) となる {q, r} を求める。g は零多項式でないこと。
// 昇べき順。入力は末尾に 0 があってもよい。出力は [0, 998244353) に直して末尾の 0 を除き、零多項式は空列。
// n = max(|f|, |g|) <= 2^22。時間 O(n log(n+2))、追加空間 O(n)。
inline std::pair<std::vector<int>, std::vector<int>> polynomial_divmod(const std::vector<int>& f, const std::vector<int>& g) {
    namespace fps = internal::fps;
    assert(std::max(f.size(), g.size()) <= (1 << 22));
    auto trim = [](std::vector<int>& a) {
        while (!a.empty() && !a.back()) a.pop_back();
    };
    auto r = fps::prefix(f, 0, int(f.size()));
    auto b = fps::prefix(g, 0, int(g.size()));
    trim(r);
    trim(b);
    assert(!b.empty());
    if (r.size() < b.size()) return {{}, std::move(r)};

    // 係数を反転すると余りは k 次以上にしか現れない。商の上位から k 項をまとめて求める。
    int k = int(r.size() - b.size()) + 1;
    std::vector<int> a_rev(r.rbegin(), r.rbegin() + k);
    auto q = convolution(a_rev, fps_inv({b.rbegin(), b.rend()}, k));
    q.resize(k);
    std::reverse(q.begin(), q.end());

    auto product = convolution(q, b);
    r.resize(b.size() - 1);
    for (int i = 0; i < int(r.size()); ++i) r[i] = fps::normalize(r[i] - product[i]);
    trim(r);
    return {std::move(q), std::move(r)};
}
