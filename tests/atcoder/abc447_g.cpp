#include "data_structure/distinct_top_k.hpp"
#include "data_structure/segtree/segtree.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

using Top = monoid::DistinctTopK<4>;

// 共通 2 問のジャンルを除いて最良の 2 問を選ぶ。除外前の上位 4 ジャンルで足りる。
long best_two(const Top& top, int x, int y) {
    long sum = 0;
    int count = 0;
    for (auto [key, value] : top) {
        if (key == x || key == y) continue;
        sum += value;
        if (++count == 2) return sum;
    }
    return -1;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> k(n), a(n);
    std::vector<Top> left(n + 1), right(n + 1);
    std::vector<std::vector<int>> pos(n + 1), change(n + 1);
    for (int i = 0; i < n; ++i) {
        std::cin >> k[i] >> a[i];
        pos[k[i]].push_back(i);
        left[i + 1] = left[i];
        left[i + 1].add(k[i], a[i]);
        for (auto [key, value] : left[i]) change[key].push_back(i);
    }
    for (int i = n - 1; i >= 0; --i) {
        right[i] = right[i + 1];
        right[i].add(k[i], a[i]);
    }

    // 3 問目が i、4 問目のジャンルが c のときの先頭 3 問の合計。k[i] == c は後で除く。
    auto triple = [&](int i, int c) {
        long sum = best_two(left[i], k[i], c);
        return sum < 0 ? Top{} : Top{k[i], sum + a[i]};
    };
    std::vector<Top> base(n);
    for (int i = 0; i < n; ++i) base[i] = triple(i, 0);
    MonoidSegTree<Top> seg(base);
    long ans = -1;
    for (int c = 1; c <= n; ++c) {
        // c を除く影響は left[i] に c があるときだけ。更新は全ジャンルで O(N) 回。
        for (int i : change[c]) seg.set(i, triple(i, c));
        for (int j : pos[c]) {
            // 4～6 問目を固定すると 3 問目に使えないジャンルは 3 個。上位 4 件で十分。
            for (auto [key, sum] : seg.prod(0, j)) {
                if (key == c) continue;
                long tail = best_two(right[j + 1], key, c);
                if (tail >= 0) ans = std::max(ans, sum + a[j] + tail);
            }
        }
        for (int i : change[c]) seg.set(i, base[i]);
    }
    std::cout << ans << '\n';
}
