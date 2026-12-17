#pragma once
#include <cassert>
#include <vector>

// 時刻 0 の量を initial とし、毎回全頂点が to[v] に全量を同時に渡す。
// 時刻 [0, k) の量を頂点ごとに合計する。k = 0 なら全要素が零。
// to, initial の長さは同じ n、0 <= to[v] < n、k >= 0。
// T{} を零とする加算 (+=) は結合的かつ可換で、途中の和も T に収まること。
// 時間 O(n log(k+2))、追加空間 O(n)。
template <class T>
std::vector<T> functional_graph_push_sum(const std::vector<int>& to, const std::vector<T>& initial, long k) {
    assert(to.size() == initial.size() && k >= 0);
    int n = int(to.size());
    for (int v = 0; v < n; ++v) assert(0 <= to[v] && to[v] < n);
    if (k == 0 || n == 0) return std::vector<T>(n);

    std::vector<int> jump = to, twice(n);
    std::vector<T> ans(n), block = initial, buf(n);
    // block は残りの先頭 1 区間の和。jump で 1 区間先に移した量を buf に足す。
    auto push = [&] {
        for (int v = 0; v < n; ++v) buf[jump[v]] += block[v];
        block.swap(buf);
    };
    while (k > 0) {
        if (k & 1) {
            // 奇数個なら先頭の 1 区間を確定し、次の区間から始める。
            for (int v = 0; v < n; ++v) ans[v] += block[v];
            if (k == 1) break;
            buf.assign(n, T{});
            push();
        }
        // 残りを 2 区間ずつまとめ、移動先も 2 倍先にする。
        buf = block;
        push();
        for (int v = 0; v < n; ++v) twice[v] = jump[jump[v]];
        jump.swap(twice);
        k /= 2;
    }
    return ans;
}
