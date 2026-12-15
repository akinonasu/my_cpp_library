#pragma once
#include <bit>
#include <cassert>
#include <numeric>
#include <vector>
#include "convolution.hpp"

// 添字の積 i*j を長さ n で割った余りごとに a[i]*b[j] を法 998244353 で集計する。
// 入力は同じ長さ n の int 配列。n は 1 以上 2^25 以下の 2 冪。時間 O(n log(n+1))、追加空間 O(n)。
inline std::vector<int> mul_mod2n_convolution(const std::vector<int>& a, const std::vector<int>& b) {
    constexpr int mod = 998244353;
    assert(a.size() == b.size() && a.size() <= (1 << 25) && std::has_single_bit(a.size()));
    int n = int(a.size()), bits = std::countr_zero(unsigned(n));
    auto normalize = [](long x) {
        int r = int(x % mod);
        return r < 0 ? r + mod : r;
    };

    // 添字を 2^d × 奇数に分ける。法 n/2^d が 4 以上なら奇数は ±5^e と一意に表せる。
    // 符号に関して和と差を取り、指数 e に関して巡回畳み込み用の NTT を行う。
    struct Layer {
        std::vector<int> sum, diff;
    };
    auto transform = [&](const std::vector<int>& v) {
        std::vector<Layer> f(bits);
        for (int d = 0; d < bits; ++d) {
            if (d == bits - 1) {
                f[d].sum = {normalize(v[n / 2])};
                continue;
            }
            int len = n >> (d + 2);
            auto& [sum, diff] = f[d];
            sum.resize(len);
            diff.resize(len);
            int i = 1 << d;
            for (int e = 0; e < len; ++e) {
                sum[e] = normalize(long(v[i]) + v[n - i]);
                diff[e] = normalize(long(v[i]) - v[n - i]);
                i = i * 5 & (n - 1);
            }
            ntt(sum);
            ntt(diff);
        }
        return f;
    };
    auto x = transform(a), y = transform(b);
    std::vector<int> c(n);
    for (int d = 0; d < bits; ++d) {
        // 法 2 では奇数は 1 種類。各層の総和は sum の周波数 0 にある。
        if (d == bits - 1) {
            for (int p = 0; p <= d; ++p)
                c[n / 2] = int((c[n / 2] + long(x[p].sum[0]) * y[d - p].sum[0]) % mod);
            continue;
        }
        int len = n >> (d + 2);
        std::vector<int> sum(len), diff(len);
        for (int p = 0; p <= d; ++p) {
            int q = d - p;
            // 第 p 層の指数を長さ len に折り畳む操作は、周波数を 2^q 個おきに読むことと同じ。
            for (int k = 0; k < len; ++k) {
                sum[k] = int((sum[k] + long(x[p].sum[k << q]) * y[q].sum[k << p]) % mod);
                diff[k] = int((diff[k] + long(x[p].diff[k << q]) * y[q].diff[k << p]) % mod);
            }
        }
        ntt(sum, true);
        ntt(diff, true);
        constexpr long inv2 = (mod + 1) / 2;
        int i = 1 << d;
        for (int e = 0; e < len; ++e) {
            c[i] = normalize((sum[e] + diff[e]) * inv2);
            c[n - i] = normalize((sum[e] - diff[e]) * inv2);
            i = i * 5 & (n - 1);
        }
    }
    // 積が 0 になる組だけが未集計。n = 1 の場合も含め、全体から差し引く。
    auto total = [](const std::vector<int>& v) { return std::accumulate(v.begin(), v.end(), 0L) % mod; };
    c[0] = normalize(total(a) * total(b) - total(c));
    return c;
}
