#include "algorithm/digit_dp.hpp"
#include "string/aho_corasick.hpp"

#include <iostream>
#include <string>
#include <vector>

struct Counts {
    long ways = 0, hits = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        std::string s;
        long l, r;
        std::cin >> s >> l >> r;
        AhoCorasick<10, '0'> ac;
        ac.add(s);
        ac.build();

        // 未開始だけを別状態にし、桁 DP の 0 埋めを文字列の一致に含めない。
        int unstarted = ac.state_count();
        std::vector<Counts> empty(unstarted + 1), init = empty;
        init[unstarted].ways = 1;
        auto result = digit_dp_fold(l, r + 1, init, empty, [&](const auto& cur, auto& next, int d, int) {
            for (int v = 0; v <= unstarted; ++v) {
                auto [ways, hits] = cur[v];
                if (ways == 0) continue;
                if (v == unstarted && d == 0) {
                    next[unstarted].ways += ways;
                    continue;
                }
                int u = ac.next(v == unstarted ? 0 : v, char('0' + d));
                next[u].ways += ways;
                // この桁で終わる一致を各経路に加える。重なる出現も別々に数える。
                next[u].hits += hits + ways * ac.match_count(u);
            }
        });
        long ans = 0;
        for (const auto& state : result) ans += state.hits;
        std::cout << ans << '\n';
    }
}
