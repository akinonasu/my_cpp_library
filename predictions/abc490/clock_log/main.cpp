// Source: https://github.com/akinonasu/my_cpp_library/tree/main/predictions/abc490/clock_log
#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include "math/count_mod_less.hpp"

// ABC490 G を想定した独自の練習問題。実際のコンテスト問題ではない。
long count_matches(long n, long m, long a, long b, const std::string& p) {
    int k = int(p.size());
    if (n < k) return 0;

    using Interval = std::pair<long, long>;
    auto intersect = [](Interval x, Interval y) -> Interval {
        return {std::max(x.first, y.first), std::min(x.second, y.second)};
    };
    auto count = [&](Interval x) {
        auto [l, r] = x;
        if (l >= r) return 0L;
        long len = n - k + 1;
        return count_mod_less(len, m, a, b, r) - count_mod_less(len, m, a, b, l);
    };

    // 各接頭辞の周回数が P と一致する位相の区間。
    std::vector<Interval> limits(k);
    int ones = 0;
    for (int i = 0; i < k; ++i) {
        ones += (p[i] == '1');
        long l = m * ones - a * (i + 1);
        limits[i] = {l, l + m};
    }

    // 誤り位置以降の区間の共通部分。ここでは [0,m) で切り取らない。
    auto suffix = limits;
    for (int i = k - 2; i >= 0; --i) suffix[i] = intersect(suffix[i], suffix[i + 1]);

    long ans = 0;
    Interval pre = {0, m};
    for (int i = 0; i < k; ++i) {
        long shift = (p[i] == '0' ? m : -m);
        auto [l, r] = suffix[i];
        ans += count(intersect(pre, {l + shift, r + shift}));
        pre = intersect(pre, limits[i]);
    }
    return ans + count(pre);  // 誤りなしの場合
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    long n, m, a, b;
    int k;
    std::string p;
    std::cin >> n >> m >> a >> b >> k >> p;
    assert(k == int(p.size()));
    std::cout << count_matches(n, m, a, b, p) << '\n';
    return 0;
}
