#include "algorithm/plane_sweap.hpp"

#include <iostream>
#include <numeric>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    RectangleSum<long> plans;
    for (int i = 0; i < n; ++i) {
        int s, len;
        std::cin >> s >> len;
        --s;
        int e = s + len;
        plans.add_point(s, e);

        // [s, e) が覆わない区間 [e, s+m) を丸ごと含む相手を数える。
        // 相手の始点は e 以下、終点は s+m 以上。矩形の右端は含まない。
        // 相手の長さは m 未満なので、その始点は必ず s より後。各組を一度だけ数える。
        plans.add_query(0, e + 1, s + m, 2 * m);
    }

    auto counts = plans.solve();
    std::cout << std::accumulate(counts.begin(), counts.end(), 0L) << '\n';
}
