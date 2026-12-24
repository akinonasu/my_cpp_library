#include "data_structure/wavelet_matrix.hpp"
#include "graph/functional_graph.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    long k;
    std::cin >> n >> m >> k;
    std::vector<int> a(n), b(m);
    for (int& x : a) std::cin >> x;
    for (int& x : b) std::cin >> x;

    // A[i] を再び使うとき、B の添字は j から (j+N) mod M へ移る。
    FunctionalGraph g(m);
    for (int j = 0; j < m; ++j) g.add_edge(j, (j + n) % m);
    g.build();

    mint ans = 0;
    for (const auto& cycle : g.cycles) {
        int len = int(cycle.size());
        std::vector<int> seq(len);
        for (int p = 0; p < len; ++p) seq[p] = b[cycle[p]];
        WaveletMatrix<int> wm(seq);
        auto capped_sum = [&](int l, int r, int x) {
            // B < x は値をそのまま、それ以外は1個につき x を足す。
            auto [count, sum] = wm.count_sum_less(l, r, x);
            return sum + long(x) * (r - l - count);
        };
        for (int p = 0; p < len; ++p) {
            // 最初の B の添字が cycle[p] となる A[i] を列挙する。
            for (int i = cycle[p]; i < n && i < k; i += m) {
                // 時刻 i, i+N, ... が K 未満である回数を、周回と端数に分ける。
                long terms = 1 + (k - 1 - i) / n;
                long laps = terms / len;
                int end = p + int(terms % len);
                // 端数が末尾をまたぐなら、1周分を足して通らない区間を引く。
                if (end <= len) {
                    ans += capped_sum(p, end, a[i]);
                } else {
                    ++laps;
                    ans -= capped_sum(end - len, p, a[i]);
                }
                if (laps) ans += mint(laps) * capped_sum(0, len, a[i]);
            }
        }
    }
    std::cout << ans << '\n';
}
