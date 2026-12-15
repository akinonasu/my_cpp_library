#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <utility>
#include <vector>
#include "combination.hpp"

// 各 (n, k) について Σ_{i=0}^k C(n,i) を入力順に返す。k < 0 なら 0、k >= n なら 2^n。
// Mint の法 p は奇素数、0 <= n < p。Q = 問い合わせ数は int に収まり、N = n の最大値。
// Mo 法で時間 O(N√Q + Q log(Q+1) + log p)、追加空間 O(N+Q)。問い合わせがなければ空。
template <class Mint = mint>
std::vector<Mint> binomial_prefix_sum(const std::vector<std::pair<int, int>>& queries) {
    if (queries.empty()) return {};
    int q = int(queries.size()), limit = 0;
    for (auto [n, k] : queries) {
        assert(0 <= n && n < long(Mint::mod()));
        limit = std::max(limit, n);
    }
    std::vector<Mint> pow2(long(limit) + 1, Mint(1)), ans(q);
    // C(n,k) / 2^n = scaled[n] * inv[k] * inv[n-k]。各方向で動かない因子はループの外に出す。
    std::vector<Mint> scaled(long(limit) + 1), inv(long(limit) + 1);
    Mint half = Mint(2).inv(), power = 1;
    Combination<Mint> comb(long(limit) + 1);
    for (int i = 0; i <= limit; ++i) {
        if (i) pow2[i] = pow2[i - 1] + pow2[i - 1];
        scaled[i] = comb.fact(i) * power;
        inv[i] = comb.inv_fact(i);
        power *= half;
    }

    // C(n,i) = C(n,n-i) なので、後半の和は反対側から数えて全体から引く。
    struct Query {
        int n, k, id;
    };
    std::vector<Query> order;
    order.reserve(q);
    for (int i = 0; i < q; ++i) {
        auto [n, k] = queries[i];
        if (k < 0) continue;
        if (k >= n)
            ans[i] = pow2[n];
        else
            order.push_back({n, std::min(k, n - k - 1), i});
    }

    int width = std::max(1, int(limit / std::sqrt(2.0L * q)));
    std::sort(order.begin(), order.end(), [&](Query a, Query b) {
        int x = a.k / width, y = b.k / width;
        if (x != y) return x < y;
        return x % 2 ? a.n > b.n : a.n < b.n;
    });

    // S(n,k) = Σ C(n,i) / 2^n とおくと S(n+1,k) = S(n,k) - C(n,k) / 2^(n+1)。
    int n = 0, k = 0;
    Mint sum = 1;
    for (auto [a, b, id] : order) {
        Mint delta = 0;
        while (n < a) {
            delta += scaled[n] * inv[n - k];
            ++n;
        }
        sum -= delta * inv[k] * half;

        // n を減らす前に k を合わせ、常に k <= n を保つ。
        delta = 0;
        while (k < b) {
            ++k;
            delta += inv[k] * inv[n - k];
        }
        while (k > b) {
            delta -= inv[k] * inv[n - k];
            --k;
        }
        sum += delta * scaled[n];

        delta = 0;
        while (n > a) {
            --n;
            delta += scaled[n] * inv[n - k];
        }
        sum += delta * inv[k] * half;
        ans[id] = (b == queries[id].second ? sum : Mint(1) - sum) * pow2[n];
    }
    return ans;
}
