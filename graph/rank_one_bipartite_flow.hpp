#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <vector>

// 完全二部グラフで s→左 i は a[i]、左 i→右 j は u[i]*v[j]、右 j→t は b[j] とした最大流量。
// 入力は全て非負。係数 0 の頂点は流量 0、片側が空なら答えは 0。積や総和は long を超えてよい。
// n = |a| = |u|、m = |b| = |v|。n+1, m は int に収まること。時間 O((n+m) log(n+2))、追加空間 O(n+1)。
inline __int128_t rank_one_bipartite_flow(const std::vector<long>& a, const std::vector<long>& b, const std::vector<long>& u, const std::vector<long>& v) {
    assert(a.size() == u.size() && b.size() == v.size());
    assert(a.size() < std::numeric_limits<int>::max() && b.size() <= std::numeric_limits<int>::max());
    if (a.empty() || b.empty()) return 0;

    // カットの右側の配置を固定し、t 側の v の和を V とする。左 i は a[i] >= u[i]*V なら s 側でよい。
    // よって a[i]/u[i] の降順に並べると、s 側が接頭辞となる最小カットが存在する。
    std::vector<int> order;
    __int128_t rest = 0;
    for (int i = 0; i < int(a.size()); ++i) {
        assert(a[i] >= 0 && u[i] >= 0);
        if (u[i] == 0) continue;
        order.push_back(i);
        rest += a[i];
    }
    std::sort(order.begin(), order.end(), [&](int i, int j) { return __int128_t(a[i]) * u[j] > __int128_t(a[j]) * u[i]; });

    int n = int(order.size());
    std::vector<__int128_t> prefix(n + 1), drop(n + 1), add(n + 1);
    for (int i = 0; i < n; ++i) prefix[i + 1] = prefix[i] + u[order[i]];

    // 左の接頭辞を固定すると、各右頂点の寄与は min(b[j], v[j]*prefix[k])。
    // 定数 b[j] に切り替わる最初の k に、傾きの減少と定数項の増加をまとめる。
    __int128_t slope = 0;
    for (int j = 0; j < int(b.size()); ++j) {
        assert(b[j] >= 0 && v[j] >= 0);
        if (v[j] == 0) continue;
        slope += v[j];
        long threshold = b[j] / v[j] + (b[j] % v[j] != 0);
        int k = int(std::lower_bound(prefix.begin(), prefix.end(), threshold) - prefix.begin());
        if (k <= n) {
            drop[k] += v[j];
            add[k] += b[j];
        }
    }

    __int128_t ans = rest, fixed = 0;
    for (int k = 0; k <= n; ++k) {
        if (k > 0) rest -= a[order[k - 1]];
        slope -= drop[k];
        fixed += add[k];
        // 切り替えた後に掛けるので、積は b の総和を超えない。
        ans = std::min(ans, rest + fixed + slope * prefix[k]);
    }
    return ans;
}
