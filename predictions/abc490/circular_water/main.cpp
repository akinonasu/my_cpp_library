// Source: https://github.com/akinonasu/my_cpp_library/tree/main/predictions/abc490/circular_water
#include "math/floor_sum_moments.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

long solve(long n, long m, long a, long b, std::vector<long> s) {
    using I = __int128_t;
    std::sort(s.begin(), s.end());
    long origin = s.front();
    b = (b - origin + m) % m;
    for (long& x : s) x -= origin;
    s.push_back(m);

    auto p = floor_sum_moments(n, m, a, b);
    // 位置が x 未満の来場者の個数と位置の総和。
    auto prefix = [&](long x) -> std::pair<I, I> {
        auto d = floor_sum_moments(n, m, a, b - x);
        I c = p.sum - d.sum;
        I w = a * (p.weighted_sum - d.weighted_sum) + b * c
              - m * ((p.square_sum - d.square_sum + c) / 2);
        return {c, w};
    };

    I ans = 0;
    auto [cl, wl] = prefix(0);
    for (int j = 0; j + 1 < int(s.size()); ++j) {
        long l = s[j], r = s[j + 1], t = l + (r - l + 1) / 2;
        auto [ct, wt] = prefix(t);
        auto [cr, wr] = prefix(r);
        ans += wt - wl - l * (ct - cl); // [l, t): 左の給水所へ
        ans += r * (cr - ct) - (wr - wt); // [t, r): 右の給水所へ
        cl = cr;
        wl = wr;
    }
    assert(0 <= ans && ans <= I(n) * (m / 2));
    return long(ans);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    long n, m, a, b;
    int k;
    std::cin >> n >> m >> k >> a >> b;
    std::vector<long> s(k);
    for (auto& x : s) std::cin >> x;
    std::cout << solve(n, m, a, b, std::move(s)) << '\n';
    return 0;
}
