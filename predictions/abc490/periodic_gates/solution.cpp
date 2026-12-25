// 独自の予想練習問題・ライブラリ展開済み。実際のABC490の問題ではありません。
// Source: https://github.com/akinonasu/my_cpp_library/tree/main/predictions/abc490/periodic_gates
#include <cstdint>
#include <iostream>
// --- math/count_mod_less.hpp ---
#include <cassert>
#include <cstdint>
#include <utility>

// i ∈ [0, n) で (a*i + b) mod m が x 未満になる個数。剰余は [0, m) に取る。
// n >= 0、m > 0。a, b, x は負でもよい。時間 O(log(m+1))、追加空間 O(1)。
inline long count_mod_less(long n, long m, long a, long b, long x) {
    assert(n >= 0 && m > 0);
    if (n == 0 || x <= 0) return 0;
    if (x >= m) return n;
    a %= m;
    b %= m;
    if (a < 0) a += m;
    if (b < 0) b += m;

    // 0 <= a < m, -m < b < m。差を取る前の床関数和は long を超え得る。
    auto sum = [](long n, long m, long a, long b) {
        __int128_t ans = 0;
        if (b < 0) b += m, ans -= n;
        while (true) {
            ans += __int128_t(n) * (n - 1) / 2 * (a / m) + __int128_t(n) * (b / m);
            a %= m;
            b %= m;
            __int128_t y = __int128_t(a) * n + b;
            if (y < m) return ans;
            n = long(y / m);
            b = long(y % m);
            std::swap(a, m);
        }
    };
    // floor(t/m) - floor((t-x)/m) は t mod m < x のときだけ 1。
    return long(sum(n, m, a, b) - sum(n, m, a, b - x));
}

// --- math/ext_gcd.hpp ---
#include <cassert>
#include <cstdint>
#include <limits>
#include <utility>
#include <vector>

// 拡張ユークリッドの互除法。a*x + b*y = gcd(a,b) を満たす係数と非負の gcd を返す。
// gcd が long に収まること。両方 0 なら {0, 1, 0}。時間 O(log(max(|a|,|b|)+2))、追加空間 O(1)。
struct ExtGCDResult {
    long gcd, x, y;
};

constexpr ExtGCDResult ext_gcd(long a, long b) {
    __int128_t s = a, t = b, x = 1, y = 0, u = 0, v = 1;
    while (t != 0) {
        __int128_t q = s / t;
        s -= q * t;
        x -= q * u;
        y -= q * v;
        std::swap(s, t);
        std::swap(x, u);
        std::swap(y, v);
    }
    if (s < 0) {
        s = -s;
        x = -x;
        y = -y;
    }
    assert(s <= std::numeric_limits<long>::max());
    return {long(s), long(x), long(y)};
}

// a*x ≡ b (mod m) の解を {最小非負解, 周期} で返す。解なしは {-1, 0}。
// m > 0。時間 O(log(m+1))、追加空間 O(1)。
constexpr std::pair<long, long> linear_congruence(long a, long b, long m) {
    assert(m > 0);
    auto [g, x, y] = ext_gcd(a, m);
    if (b % g != 0) return {-1, 0};
    long period = m / g;
    long r = long(__int128_t(x) * (b / g) % period);
    if (r < 0) r += period;
    return {r, period};
}

// 正の法 m における a の逆元。存在しなければ -1。時間 O(log(m+1))、追加空間 O(1)。
constexpr long mod_inv(long a, long m) {
    return linear_congruence(a, 1, m).first;
}

// 中国剰余定理。すべての x ≡ r[i] (mod m[i]) を満たす {最小非負解, 周期} を返す。
// 解なしは {-1, 0}、空なら {0, 1}。法は正で、最小公倍数が long に収まること。
// 法は互いに素でなくてもよい。法の最大値 M、式の数 n として時間 O(n log(M+1))、追加空間 O(1)。
inline std::pair<long, long> crt(const std::vector<long>& r, const std::vector<long>& m) {
    assert(r.size() == m.size());
    long x = 0, period = 1;
    for (int i = 0; i < int(m.size()); ++i) {
        assert(m[i] > 0);
        long target = r[i] % m[i];
        if (target < 0) target += m[i];
        // 現在の解 x + period*k に次の制約を課す。
        auto [k, step] = linear_congruence(period, target - x, m[i]);
        if (k == -1) return {-1, 0};
        assert(period <= std::numeric_limits<long>::max() / step);
        x += period * k;
        period *= step;
    }
    return {x, period};
}


// ABC490 G を想定した独自の練習問題。実際のコンテスト問題ではない。
void solve() {
    long a_mod, u, v, m, w, z, l, r, h, k;
    std::cin >> a_mod >> u >> v;
    std::cin >> m >> w >> z >> l >> r;
    std::cin >> h >> k;

    auto [t0, d] = linear_congruence(u, v, a_mod);
    if (t0 == -1 || t0 > h) {
        std::cout << -1 << '\n';
        return;
    }

    // ゲート1が開く時刻は t0 + d*i (0 <= i < n)。
    long n = (h - t0) / d + 1;
    long a = long(__int128_t(w) * d % m);
    long b = long((__int128_t(w) * t0 + z) % m);
    auto count = [&](long len) {
        return count_mod_less(len, m, a, b, r) - count_mod_less(len, m, a, b, l);
    };
    if (count(n) < k) {
        std::cout << -1 << '\n';
        return;
    }

    // 先頭 len 個に k 個以上含まれる最小の len を探す。
    long ng = 0, ok = n;
    while (ok - ng > 1) {
        long mid = ng + (ok - ng) / 2;
        if (count(mid) >= k) ok = mid;
        else ng = mid;
    }
    std::cout << t0 + d * (ok - 1) << '\n';
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::cin >> t;
    while (t--) solve();
}
