#include "data_structure/interval_set.hpp"
#include "math/count_mod_less.hpp"
#include "math/ext_gcd.hpp"

#include <iostream>
#include <iterator>
#include <map>
#include <numeric>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    long m, c, k;
    std::cin >> n >> m >> c >> k;

    // 各 t (0 <= t < K) の mex は、開始点 (-C*t) mod M から連続して存在する値の個数。
    // まず [0, M) の右端 M を欠けた値とみなし、周期をまたがない長さの総和を持つ。
    IntervalSet<long> present;
    std::map<long, int> freq;
    long a = (m - c) % m, sum = 0;
    long g = std::gcd(a, m), p = m / g;
    long inv = p == 1 ? 0 : mod_inv(a / g, p);
    auto count_starts = [&](long l, long r) {
        // 開始点は g の倍数。x = g*j となる t は t ≡ inv*j (mod p)。
        l = (l + g - 1) / g;
        r = (r + g - 1) / g;
        return (k / p) * (r - l) + count_mod_less(r - l, p, inv, inv * l % p, k % p);
    };
    auto change_point = [&](long x, int delta) {
        auto [has_left, left] = present.find(x - 1);
        auto [has_right, right] = present.find(x + 1);
        long l = has_left ? left.first : x;
        long r = has_right ? right.second : x + 1;
        // x の追加・削除で変わる開始点は [l, x+1) のみ。変化する長さは全て r-x。
        sum += delta * (r - x) * count_starts(l, x + 1);
        if (delta > 0)
            present.insert(x);
        else
            present.erase(x);
    };
    auto change = [&](long x, int delta) {
        if (delta > 0) {
            if (freq[x]++ > 0) return;
        } else {
            if (--freq[x] > 0) return;
            freq.erase(x);
        }
        change_point(x, delta);
    };

    std::vector<long> v(n);
    for (auto& x : v) {
        std::cin >> x;
        change(x, 1);
    }
    std::cin >> q;
    while (q--) {
        int i;
        long x;
        std::cin >> i >> x;
        --i;
        if (v[i] != x) {
            change(v[i], -1);
            change(x, 1);
            v[i] = x;
        }
        if (present.total_length() == m) {
            std::cout << m * k << '\n';
            continue;
        }
        // 末尾の区間から開始した場合だけ、先頭の区間の長さを周期越えの分として足す。
        auto [l1, r1] = *present.begin();
        auto [l2, r2] = *std::prev(present.end());
        long wrap = l1 == 0 && r2 == m ? r1 * count_starts(l2, m) : 0;
        std::cout << sum + wrap << '\n';
    }
}
