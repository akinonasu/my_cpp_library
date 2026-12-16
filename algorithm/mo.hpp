#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <utility>
#include <vector>

// Mo 法で静的な列の q 個の区間 [l, r) を処理する。0 <= l <= r <= n、q は int に収まること。
// [0, 0) の状態から始め、各端で追加・削除する要素の添字を渡す。状態は参照で共有する。
// 空区間も含め、各区間に合わせた時点で report(元の質問番号) を 1 回呼ぶ。終了時に状態は戻さない。
// 各操作が O(1) なら時間 O(n√q + q log(q+1))、追加空間 O(q)。q = 0 なら何もしない。
template <class AddLeft, class AddRight, class RemoveLeft, class RemoveRight, class Report>
void mo(int n, const std::vector<std::pair<int, int>>& queries, AddLeft add_left, AddRight add_right, RemoveLeft remove_left, RemoveRight remove_right, Report report) {
    assert(n >= 0);
    if (queries.empty()) return;
    int q = int(queries.size());
    int width = std::max(1, int(n / std::sqrt(static_cast<long double>(q))));

    // 左端のブロックごとに右端の走査方向を反転する。比較のたびに除算しないようキーを先に作る。
    struct Query {
        int block, key, id;
    };
    std::vector<Query> order;
    order.reserve(q);
    for (int i = 0; i < q; ++i) {
        auto [l, r] = queries[i];
        assert(0 <= l && l <= r && r <= n);
        int block = l / width;
        order.push_back({block, block % 2 == 0 ? r : -r, i});
    }
    std::sort(order.begin(), order.end(), [](const Query& a, const Query& b) {
        if (a.block != b.block) return a.block < b.block;
        return a.key < b.key;
    });

    int l = 0, r = 0;
    for (const auto& query : order) {
        auto [x, y] = queries[query.id];
        // 離れた区間へ移るときも、先に広げてから縮めれば区間外の要素を削除しない。
        while (l > x) add_left(--l);
        while (r < y) add_right(r++);
        while (l < x) remove_left(l++);
        while (r > y) remove_right(--r);
        report(query.id);
    }
}

// 頻度の集計など、左右で操作が同じ場合。
template <class Add, class Remove, class Report>
void mo(int n, const std::vector<std::pair<int, int>>& queries, Add add, Remove remove, Report report) {
    mo(n, queries, add, add, remove, remove, report);
}
