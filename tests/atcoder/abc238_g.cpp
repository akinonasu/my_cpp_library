#include "algorithm/mo.hpp"
#include "math/prime.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    int limit = *std::max_element(a.begin(), a.end());
    PrimeSieve sieve(limit);
    // 100 以下の素数は累積指数 mod 3 を持つ。両端が等しければ、区間内では全て 3 の倍数。
    std::vector<std::array<unsigned char, 101>> small(n + 1);
    // 101^3 > 10^6 なので、それより大きい素因数は各要素に高々 2 個。Mo で動かすのはこの分だけ。
    std::vector<std::pair<int, int>> factors;
    std::vector<int> offset(n + 1);
    for (int i = 0; i < n; ++i) {
        small[i + 1] = small[i];
        for (auto [p, e] : sieve.factorize(a[i])) {
            if (p <= 100) small[i + 1][p] = (small[i][p] + e) % 3;
            else factors.emplace_back(p, e);
        }
        offset[i + 1] = int(factors.size());
    }

    std::vector<std::pair<int, int>> queries(q);
    for (auto& [l, r] : queries) {
        std::cin >> l >> r;
        --l;
    }
    std::vector<int> residue(limit + 1);
    std::vector<bool> answer(q);
    int bad = 0;
    auto change = [&](int i, bool add) {
        for (int j = offset[i]; j < offset[i + 1]; ++j) {
            auto [p, e] = factors[j];
            int old = residue[p], next = old + (add ? e : 3 - e);
            if (next >= 3) next -= 3;
            bad += (next != 0) - (old != 0);
            residue[p] = next;
        }
    };
    // 積は作らない。指数が 3 の倍数でない素数が 0 種類なら立方数。
    mo(n, queries, [&](int i) { change(i, true); }, [&](int i) { change(i, false); }, [&](int id) {
        auto [l, r] = queries[id];
        answer[id] = bad == 0 && small[l] == small[r];
    });
    for (bool yes : answer) std::cout << (yes ? "Yes" : "No") << '\n';
}
