#include "graph/functional_graph.hpp"
#include "math/ext_gcd.hpp"
#include "math/prime.hpp"

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    FunctionalGraph graph(n);
    for (int i = 0; i < n; ++i) {
        int p;
        std::cin >> p;
        graph.add_edge(i, p - 1);
    }
    graph.build();
    std::vector<int> a(n), ans(n);
    for (int& x : a) std::cin >> x;

    PrimeSieve sieve(n);
    // 全サイクルに共通の操作回数 t：素数 p ごとに、判明した最大の法での t の余りを持つ。
    std::vector<int> modulus(n + 1, 1), residue(n + 1);
    for (int i = 0; i < n; ++i) {
        if (ans[i] != 0) continue;
        const auto& cycle = graph.cycles[graph.cycle_id[i]];
        int len = int(cycle.size()), start = graph.pos_in_cycle[i];

        // 長さ len に関係する条件だけを集める。これらの法の積は len の約数。
        std::vector<std::pair<int, int>> powers;
        std::vector<long> r, m;
        for (auto [p, e] : sieve.factorize(len)) {
            int power = 1;
            for (int j = 0; j < e; ++j) power *= p;
            powers.emplace_back(p, power);
            r.push_back(residue[p]);
            m.push_back(std::min(modulus[p], power));
        }
        auto [first, step] = crt(r, m);
        // i はこのサイクルの最小添字。A は置換なので、ここを最小にする回転は一意。
        int best = int(first);
        for (int t = best + int(step); t < len; t += int(step)) {
            if (a[cycle[(start + t) % len]] < a[cycle[(start + best) % len]]) best = t;
        }
        for (int j = 0; j < len; ++j) ans[cycle[j]] = a[cycle[(j + best) % len]];
        for (auto [p, power] : powers) {
            if (power > modulus[p]) {
                modulus[p] = power;
                residue[p] = best % power;
            }
        }
    }
    for (int i = 0; i < n; ++i) std::cout << (i ? " " : "") << ans[i];
    std::cout << '\n';
}
