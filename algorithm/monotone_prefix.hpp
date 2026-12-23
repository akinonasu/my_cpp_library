#pragma once
#include <cassert>
#include <functional>

// h, w >= 0。各行 x で ok(x, y) が真の範囲は [0, k)、その長さ k は行を進むほど広義減少すること。
// x の昇順に report(x, k) を 1 回ずつ呼ぶ。h=0 なら呼ばず、w=0 なら各行で k=0。
// ok は領域内で高々 h+w 回。各コールバックが O(1) なら時間 O(h+w)、追加空間 O(1)。
template <class Ok, class Report>
void for_each_monotone_prefix(int h, int w, Ok ok, Report report) {
    assert(h >= 0 && w >= 0);
    int k = w;
    for (int x = 0; x < h; ++x) {
        while (k > 0 && !ok(x, k - 1)) --k;
        report(x, k);
    }
}

// 同じ条件で、真となる組 (x, y) の総数を long で返す。空なら 0。判定回数・追加空間は上と同じ。
template <class Ok>
long count_monotone_prefix(int h, int w, Ok ok) {
    long total = 0;
    for_each_monotone_prefix(h, w, std::ref(ok), [&](int, int k) { total += k; });
    return total;
}
