#pragma once
#include <cassert>
#include <cstdint>
#include <vector>
#include "prime.hpp"

// [1, n] のうち素因数がすべて p 以下の整数の個数。1 を含み、n = 0 なら 0。
// 0 <= n、0 <= p <= 100（合成数可）。素数を 2 組に分け、それぞれの積を列挙する。
// 各素数の追加直後の更新側の列長の総和を T、最後の 2 列の長さを A, B として
// 時間 O(p + T + 1)、空間 O(p + A + B)。n = 10^16, p = 97 で A + B は約 704 万。
inline long count_smooth_numbers(long n, int p) {
    assert(0 <= n && 0 <= p && p <= 100);
    if (n == 0) return 0;

    PrimeSieve sieve(p);
    std::vector<long> a{1}, b{1};
    for (int q : sieve.primes()) {
        if (q > n) break;
        auto& v = a.size() <= b.size() ? a : b;

        // q で割れない数は元の列、割れる数は新しい列の q 倍。先頭の 1 から順にマージする。
        std::vector<long> next{1};
        next.reserve(2 * v.size());
        int i = 1, j = 0, size = int(v.size());
        while (true) {
            __int128_t y = __int128_t(q) * next[j];
            if (i < size && v[i] < y) {
                next.push_back(v[i++]);
            } else if (y <= n) {
                next.push_back(long(y));
                ++j;
            } else {
                break;
            }
        }
        v.swap(next);
    }

    // 素因数分解の一意性から、積が n 以下の組をそれぞれ 1 回数えればよい。
    long ans = 0;
    int j = int(b.size());
    for (long x : a) {
        while (__int128_t(x) * b[j - 1] > n) --j;
        ans += j;
    }
    return ans;
}
