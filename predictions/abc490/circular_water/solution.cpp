// 独自の予想練習問題・ライブラリ展開済み。実際のABC490の問題ではありません。
// Source: https://github.com/akinonasu/my_cpp_library/tree/main/predictions/abc490/circular_water
// --- math/floor_sum_moments.hpp ---
#include <cassert>
#include <cstdint>

// i ∈ [0, n)、y = floor((a*i + b) / m) に対し、Σy, Σ(i*y), Σ(y²) を返す。n = 0 ならすべて 0。
// n >= 0、m > 0。a, b は負でもよい。各結果が符号付き 128 bit に収まること。
// 時間・再帰スタック O(log(m+1))。
struct FloorSumMoments {
    __int128_t sum, weighted_sum, square_sum;
};

inline FloorSumMoments floor_sum_moments(long n, long m, long a, long b) {
    assert(n >= 0 && m > 0);
    if (n == 0) return {};
    using I = __int128_t;
    using U = __uint128_t;

    // 大きな項の相殺に備え、集計は mod 2^128。途中で 2 で割らずに済むよう ΣC(y,2) を持つ。
    struct State {
        U sum, weighted, pairs;
    };
    auto choose2 = [](I x) { return U(x * (x - 1) / 2); };
    auto solve = [&](auto& self, I len, I mod, I slope, I offset) -> State {
        // 商から p*i + q を取り出し、残りの傾きと切片を [0, mod) に収める。
        auto extract = [mod](I& x) {
            I whole = x / mod;
            x %= mod;
            if (x < 0) x += mod, --whole;
            return whole;
        };
        I p = extract(slope), q = extract(offset);
        I last = slope * (len - 1) + offset;
        I height = last / mod;
        State r{};
        if (height > 0) {
            // 残りの商を各列の高さとする。上から j 行目 (0 始まり) の長さは
            // 1 + floor((mod*j + last%mod) / slope)。右端から数えた列番号の和は C(行長,2)。
            auto [s, w, c] = self(self, height, slope, mod, last % mod + slope);
            r = {s, U(len - 1) * s - c, U(height - 1) * s - w};
        }

        // Σi = C(len,2)、ΣC(i,2) = C(len,3)。積の前に 3 で割っておく。
        U c2 = choose2(len), c3 = 0;
        if (len >= 3) c3 = len % 3 == 2 ? c2 * U((len - 2) / 3) : c2 / 3 * U(len - 2);

        // 各列に p*i + q を戻す。C(x+y,2) = C(x,2) + x*y + C(y,2)。
        U x = U(p), y = U(q);
        r.pairs += x * r.weighted + y * r.sum;
        r.pairs += x * x * c3 + (choose2(p) + x * y) * c2 + choose2(q) * U(len);
        r.weighted += x * (2 * c3 + c2) + y * c2;
        r.sum += x * c2 + y * U(len);
        return r;
    };
    auto [sum, weighted, pairs] = solve(solve, n, m, a, b);
    return {I(sum), I(weighted), I(2 * pairs + sum)};
}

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
