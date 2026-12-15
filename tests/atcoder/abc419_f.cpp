#include "math/modint.hpp"
#include "string/aho_corasick.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, length;
    std::cin >> n >> length;
    std::vector<std::string> patterns(n);
    for (auto& s : patterns) std::cin >> s;

    // 各状態は登録語の接頭辞に対応する。その位置で同時に終わる語をすべて記録する。
    AhoCorasick<> ac(patterns);
    int states = ac.state_count();
    std::vector<int> matched(states);
    for (const auto& s : patterns) {
        std::vector<int> state{0};
        for (char c : s) state.push_back(ac.next(state.back(), c));
        ac.for_each_match(s, [&](int id, int, int r) { matched[state[r]] |= 1 << id; });
    }

    // dp[v][mask] は、現在の状態が v で、これまでに出現した語の集合が mask の文字列数。
    int masks = 1 << n;
    std::vector dp(states, std::vector<mint>(masks));
    dp[0][0] = 1;
    for (int i = 0; i < length; ++i) {
        std::vector next(states, std::vector<mint>(masks));
        for (int v = 0; v < states; ++v) {
            for (int mask = 0; mask < masks; ++mask) {
                if (dp[v][mask] == 0) continue;
                for (char c = 'a'; c <= 'z'; ++c) {
                    int u = ac.next(v, c);
                    next[u][mask | matched[u]] += dp[v][mask];
                }
            }
        }
        dp.swap(next);
    }

    mint ans = 0;
    for (int v = 0; v < states; ++v) ans += dp[v][masks - 1];
    std::cout << ans << '\n';
}
