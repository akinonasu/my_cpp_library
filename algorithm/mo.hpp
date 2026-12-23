#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <concepts>
#include <utility>
#include <vector>

// 符号付き整数座標の点の元の添字を、x の帯ごとに y が蛇行する順で返す。点数は int に収まり、block_width > 0。
// 帯番号 floor(x / block_width) の昇順、同じ帯では偶数なら y の昇順、奇数なら降順。同じ帯・y なら元の添字順。
// 負座標・重複点も可。q 点に対して時間 O(q log(q+1))、追加空間 O(q)。
template <std::signed_integral T>
std::vector<int> mo_order(const std::vector<std::pair<T, T>>& points, long block_width) {
    assert(block_width > 0);
    int q = int(points.size());
    struct Key {
        T block, y;
        int id;
    };
    std::vector<Key> keys;
    keys.reserve(q);
    for (int i = 0; i < q; ++i) {
        auto [x, y] = points[i];
        T block = x / block_width - (x % block_width < 0);
        keys.push_back({block, y, i});
    }
    std::sort(keys.begin(), keys.end(), [](const Key& a, const Key& b) {
        if (a.block != b.block) return a.block < b.block;
        if (a.y != b.y) return a.block % 2 != 0 ? a.y > b.y : a.y < b.y;
        return a.id < b.id;
    });
    std::vector<int> order;
    order.reserve(q);
    for (const auto& key : keys) order.push_back(key.id);
    return order;
}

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

    assert(std::all_of(queries.begin(), queries.end(), [n](const auto& query) {
        auto [l, r] = query;
        return 0 <= l && l <= r && r <= n;
    }));
    int l = 0, r = 0;
    for (int id : mo_order(queries, width)) {
        auto [x, y] = queries[id];
        // 離れた区間へ移るときも、先に広げてから縮めれば区間外の要素を削除しない。
        while (l > x) add_left(--l);
        while (r < y) add_right(r++);
        while (l < x) remove_left(l++);
        while (r > y) remove_right(--r);
        report(id);
    }
}

// 頻度の集計など、左右で操作が同じ場合。
template <class Add, class Remove, class Report>
void mo(int n, const std::vector<std::pair<int, int>>& queries, Add add, Remove remove, Report report) {
    mo(n, queries, add, add, remove, remove, report);
}
