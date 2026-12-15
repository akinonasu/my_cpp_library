#include "math/q_binomial_coefficient.hpp"

#include <cassert>
#include <vector>

// q-Pascal の漸化式を整数の剰余演算だけで計算し、全要素を比較する。
void check(int p, int q, int limit) {
    dmint::set_mod(p);
    QBinomialCoefficient<dmint> comb(limit, q);
    std::vector<long> power(limit + 1, 1), row(limit + 1);
    row[0] = 1;
    for (int n = 0; n <= limit; ++n) {
        if (n > 0) power[n] = power[n - 1] * q % p;
        for (int k = n; k > 0; --k) row[k] = (row[k - 1] + power[k] * row[k]) % p;
        for (int k = 0; k <= n; ++k) assert(comb.C(n, k).val() == row[k]);
        assert(comb.C(n, -1) == 0);
        assert(comb.C(n, n + 1) == 0);
    }
}

int main() {
    for (int p = 2; p <= 97; ++p) {
        bool prime = true;
        for (int i = 2; i * i <= p; ++i)
            if (p % i == 0) prime = false;
        if (prime) {
            for (int q = 0; q < p; ++q) check(p, q, p - 1);
        }
    }
    for (int q : {0, 1, 2, 3, 911660635, 998244352}) check(998244353, q, 512);
    check(2147483647, 2147483645, 512);
    check(7, 2, 0);

    // 法 7 で 2 の位数は 3。q 階乗が 0 になる範囲も扱う。
    QBinomialCoefficient<StaticModInt<7>> comb(6, 2);
    assert(comb.C(6, 3) == 2);
    assert(comb.C(4, 2) == 0);
    assert(comb.C(5, 1) == 3);
    comb.dump();
}
