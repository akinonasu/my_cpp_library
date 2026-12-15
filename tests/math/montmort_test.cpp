#include "math/montmort.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <numeric>
#include <vector>

int main() {
    // 空順列を含め、9 要素まで全列挙する。
    for (int n = 0; n <= 9; ++n) {
        std::vector<int> p(n);
        std::iota(p.begin(), p.end(), 0);
        int count = 0;
        do {
            bool ok = true;
            for (int i = 0; i < n; ++i) {
                if (p[i] == i) ok = false;
            }
            count += ok;
        } while (std::next_permutation(p.begin(), p.end()));
        for (int m = 1; m <= 128; ++m) {
            auto d = montmort_numbers_mod(n, m);
            assert(int(d.size()) == n + 1 && d[n] == count % m);
        }
    }
    // 別の漸化式で各項を確認する。加算前に long に広げる。
    for (int m : {1, 2, 12, 998244353, 1'000'000'000, INT_MAX}) {
        auto d = montmort_numbers_mod(1'000'000, m);
        assert(d[0] == 1 % m && d[1] == 0);
        for (int i = 2; i <= 1'000'000; ++i) {
            assert(d[i] == (i - 1) * (long(d[i - 1]) + d[i - 2]) % m);
        }
    }
}
