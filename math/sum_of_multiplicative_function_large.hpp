#pragma once
#include <algorithm>
#include <cassert>
#include <vector>
#include "kth_root_integer.hpp"

// f(1) = 1、素数 p で f(p) = a + b*p の乗法的関数の Σ_{1<=i<=n} f(i) を返す。
// 0 <= n <= 10^13、n = 0 なら 0。prime_power(p, e) は e >= 2 で f(p^e) を返す。
// 途中の値は T に収まること。演算・prime_power が O(1) なら時間 O(n^(2/3) log(n+2)+1)、追加空間 O(√n+1)。
template <class T, class F>
T sum_of_multiplicative_function_large(long n, T a, T b, F prime_power) {
    assert(0 <= n && n <= 10'000'000'000'000L);
    if (n == 0) return T(0);
    int s = int(kth_root_integer(n)), m = int(n / (s + 1)), size = s + m;
    // 商を昇順に 1 から番号付け。n/k の添字と、x 以上で最初の商の添字を求める。
    auto index = [&](long k) { return k <= m ? size + 1 - int(k) : int(n / k); };
    auto first = [&](long x) { return x <= s ? int(x) : size + 1 - int(n / x); };
    int bound = std::max(1, int(kth_root_integer(n, 6)) / 4);
    long limit = long(s) * bound;
    int end = size - int(n / (limit + 1));

    // 最小素因数と f を √n まで作る。素数の個数・b 倍した和も持つ。
    struct Part {
        int count = 0;
        T sum = 0;
    };
    std::vector<int> least(s + 1), primes;
    std::vector<T> value(s + 1, T(1));
    std::vector<Part> prime(s + 1);
    for (int i = 2; i <= s; ++i) {
        prime[i] = prime[i - 1];
        if (least[i] == 0) {
            primes.push_back(i);
            for (int j = i; j <= s; j += i)
                if (!least[j]) least[j] = i;
            ++prime[i].count;
            prime[i].sum += b * T(i);
        }
        int p = least[i], r = i / p, e = 1;
        while (r % p == 0) {
            r /= p;
            ++e;
        }
        value[i] = value[r] * (e == 1 ? a + b * T(p) : prime_power(p, e));
    }

    // p <= bound では通常の Min_25 篩。x >= p² の商を降順に走査する。
    // x <= s の部分では floor(x/p) が同じ商を一括更新できる。
    auto each = [&](int p, auto update) {
        int i = size;
        for (long k = p; i > s; k += p, --i) update(i, i, index(k));
        for (int j = s / p; j >= p; --j) {
            update(j * p, i, j);
            i = j * p - 1;
        }
    };

    // p > bound のとき、limit 以下で最小素因数が p の合成数は p*q (q <= s) と一意に書ける。
    // 商 x <= limit の更新は、これらの合成数が初めて入る位置に差分を足して Fenwick 木で管理する。
    auto composites = [&](int p, auto add) {
        int mx = int(limit / p);
        for (int q = p; q <= mx; ++q)
            if (least[q] >= p) add(first(long(p) * q), q);
    };
    std::vector<Part> bit(end + 1);
    std::vector<long> count(size + 1);
    std::vector<T> sum(size + 1);
    for (int i = 1; i <= size; ++i) {
        long x = i <= s ? i : n / (size + 1 - i);
        count[i] = x - 1;
        sum[i] = (x % 2 == 0 ? b * T(x / 2) * T(x + 1) : b * T(x) * T((x + 1) / 2)) - b;
    }

    // [2,x] から合成数を除き、素数の個数と和を求める。
    for (int p : primes) {
        auto [c, t] = prime[p - 1];
        T factor = T(p);
        if (p <= bound) {
            each(p, [&](int l, int r, int j) {
                long dc = count[j] - c;
                T ds = factor * (sum[j] - t);
                for (int i = l; i <= r; ++i) {
                    count[i] -= dc;
                    sum[i] -= ds;
                }
            });
            continue;
        }
        int lo = first(long(p) * p), stop = std::max(end, lo - 1);
        long k = p;
        for (int i = size; i > stop; --i, k += p) {
            int j = index(k);
            // floor(x/p) < p² なら、篩に残るのは素数だけ。
            if (j <= s && j < lo) {
                count[i] -= prime[j].count - c;
                sum[i] -= factor * (prime[j].sum - t);
                continue;
            }
            long u = count[j];
            T v = sum[j];
            if (j <= end)
                for (; j; j &= j - 1) {
                    u -= bit[j].count;
                    v -= bit[j].sum;
                }
            count[i] -= u - c;
            sum[i] -= factor * (v - t);
        }
        composites(p, [&](int j, int q) {
            T y = b * T(long(p) * q);
            for (; j <= end; j += j & -j) {
                ++bit[j].count;
                bit[j].sum += y;
            }
        });
    }
    // Fenwick 木を添字の小さい順に累積和へ戻す。
    for (int i = 1; i <= end; ++i) {
        int j = i & (i - 1);
        bit[i].count += bit[j].count;
        bit[i].sum += bit[j].sum;
        count[i] -= bit[i].count;
        sum[i] -= bit[i].sum;
    }
    for (int i = 1; i <= size; ++i) sum[i] += a * T(count[i]);
    std::fill(bit.begin(), bit.end(), Part{});

    // 最小素因数の大きい順に、p^e * r (r の素因数はすべて p より大きい) と p^(e+1) を戻す。
    std::vector<T> power;
    for (int h = int(primes.size()) - 1; h >= 0; --h) {
        int p = primes[h], lo = first(long(p) * p);
        power = {T(1), a + b * T(p)};
        for (long q = p; q <= n / p; q *= p) power.push_back(prime_power(p, int(power.size())));
        T prefix = sum[p];
        auto contribution = [&](int j) {
            T res = 0;
            for (int e = 1;; ++e) {
                T v = sum[j];
                if (p > bound && j <= end && j >= lo)
                    for (int k = j; k; k &= k - 1) v += bit[k].sum;
                res += power[e] * (v - prefix) + power[e + 1];
                if (j < lo) return res;
                j = j <= s ? j / p : index(long(size + 1 - j) * p);
            }
        };
        if (p <= bound) {
            each(p, [&](int l, int r, int j) {
                T delta = contribution(j);
                for (int i = l; i <= r; ++i) sum[i] += delta;
            });
            continue;
        }
        int stop = std::max(end, lo - 1);
        long k = p;
        for (int i = size; i > stop; --i, k += p) sum[i] += contribution(index(k));
        composites(p, [&](int j, int q) {
            int e = 1;
            while (least[q] == p) {
                q /= p;
                ++e;
            }
            T y = power[e] * value[q];
            for (; j <= end; j += j & -j) bit[j].sum += y;
        });
        // 小さい p の処理に移る直前に、保留していた合成数の寄与を反映する。
        if (h == prime[bound].count) {
            for (int i = 1; i <= end; ++i) {
                bit[i].sum += bit[i & (i - 1)].sum;
                sum[i] += bit[i].sum;
            }
        }
    }
    return sum[size] + T(1);
}
