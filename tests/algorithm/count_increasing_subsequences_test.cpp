#include "algorithm/sequence/count_increasing_subsequences.hpp"

#include <algorithm>
#include <cassert>
#include <functional>
#include <limits>
#include <numeric>
#include <random>
#include <vector>
#include "math/modular/modint.hpp"

template <class Comp>
void check(const std::vector<long>& a, bool strict, Comp comp) {
    int n = int(a.size());
    std::vector<long> ways(n + 2);
    for (int mask = 0; mask < (1 << n); ++mask) {
        int prev = -1, len = 0;
        bool ok = true;
        for (int i = 0; i < n; ++i) {
            if (!(mask >> i & 1)) continue;
            if (prev != -1 && (strict ? !comp(a[prev], a[i]) : comp(a[i], a[prev]))) {
                ok = false;
                break;
            }
            prev = i;
            ++len;
        }
        if (ok) ++ways[len];
    }
    for (int k = 0; k <= n + 1; ++k) {
        assert(count_increasing_subsequences(a, k, strict, comp) == ways[k]);
        assert(count_increasing_subsequences<StaticModInt<7>>(a, k, strict, comp) == StaticModInt<7>(ways[k]));
    }
}

int main() {
    using Limits = std::numeric_limits<long>;
    check({}, true, std::less<long>{});
    check({Limits::max(), 0, Limits::min(), 0, Limits::max()}, false, std::less<long>{});
    std::mt19937 gen(314159);
    for (int it = 0; it < 1000; ++it) {
        std::vector<long> a(gen() % 12);
        for (long& x : a) x = long(gen() % 7) - 3;
        for (bool strict : {false, true}) {
            check(a, strict, std::less<long>{});
            check(a, strict, std::greater<long>{});
        }
    }

    // 法を指定して、組合せ数が 64 bit を超える場合も確認する。
    int n = 2000, k = 50;
    std::vector<int> a(n);
    std::vector<mint> choose(k + 1);
    choose[0] = 1;
    for (int i = 0; i < n; ++i) {
        for (int j = k; j > 0; --j) choose[j] += choose[j - 1];
    }
    assert(count_increasing_subsequences<mint>(a, k, false) == choose[k]);
    assert(count_increasing_subsequences(a, k) == 0);
    std::iota(a.begin(), a.end(), 0);
    assert(count_increasing_subsequences<mint>(a, k) == choose[k]);
    a.resize(100);
    assert(count_increasing_subsequences(a, 100) == 1);
    assert(count_increasing_subsequences(a, 99) == 100);
    assert(count_increasing_subsequences(a, std::numeric_limits<int>::max()) == 0);
}
