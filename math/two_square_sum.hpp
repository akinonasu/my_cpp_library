#pragma once
#include <cassert>
#include <utility>
#include <vector>
#include "gaussian_gcd.hpp"
#include "mod_sqrt.hpp"
#include "prime.hpp"

// 0 <= n <= 10^18 に対し、x² + y² = n を満たす非負整数の順序対を重複なく列挙する。順不同。
// 解の個数を K とする。素因数分解と各 p ≡ 1 (mod 4) での mod_sqrt に加え、
// 時間・空間 O(log(n+2) + K)。解がなければ空、n = 0 なら {(0, 0)}。
inline std::vector<std::pair<long, long>> two_square_sum(long n) {
    assert(0 <= n && n <= 1'000'000'000'000'000'000L);
    if (n == 0) return {{0, 0}};
    auto factors = prime::factorize(n);
    long scale = 1;
    bool diagonal = false;
    // 4k+3 型の素数は偶数乗が必要。2 だけは奇数乗なら 1+i が残る。
    for (auto [p, e] : factors) {
        if (p % 4 == 1) continue;
        if (e % 2) {
            if (p != 2) return {};
            diagonal = true;
        }
        for (int j = 0; j < e / 2; ++j) scale *= p;
    }

    using Gaussian = std::pair<long, long>;
    auto mul = [](Gaussian a, Gaussian b) {
        auto [x, y] = a;
        auto [u, v] = b;
        return Gaussian{x * u - y * v, x * v + y * u};
    };
    std::vector<Gaussian> ans{{scale, diagonal ? scale : 0}};
    for (auto [p, e] : factors) {
        if (p % 4 != 1) continue;
        // p = g * 共役(g)。x+iy に含める g と共役(g) の指数を j と e-j に分ける。
        auto g = gaussian_gcd({p, 0}, {mod_sqrt(-1, p), 1});
        std::vector<Gaussian> power{{1, 0}};
        for (int j = 0; j < e; ++j) power.push_back(mul(power.back(), g));
        std::vector<Gaussian> next;
        next.reserve(ans.size() * (e + 1));
        for (int j = 0; j <= e; ++j) {
            auto [x, y] = power[e - j];
            auto z = mul(power[j], {x, -y});
            for (auto a : ans) next.push_back(mul(a, z));
        }
        ans.swap(next);
    }

    // 単元倍を除いて各解を一度ずつ生成した。軸上だけは非負の代表が 2 個ある。
    long axis = 0;
    for (auto& z : ans) {
        while (z.first <= 0 || z.second < 0) z = {z.second, -z.first};
        if (z.second == 0) axis = z.first;
    }
    if (axis) ans.emplace_back(0, axis);
    return ans;
}
