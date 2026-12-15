#include "string/subsequence.hpp"

#include <cassert>
#include <climits>
#include <random>
#include <set>
#include <string>
#include <vector>

int main() {
    std::mt19937 rng(113);
    for (int c = 0; c < 400; ++c) {
        int n = rng() % 13;
        std::vector<long> a(n);
        std::string s;
        for (long& x : a) {
            x = long(rng() % 7) - 3;
            s += char(x + 127);
        }
        std::set<std::vector<long>> distinct;
        for (int mask = 1; mask < (1 << n); ++mask) {
            std::vector<long> v;
            for (int i = 0; i < n; ++i)
                if ((mask >> i) & 1) v.push_back(a[i]);
            distinct.insert(v);
        }
        for (int mod : {1, 2, 17, 998244353, INT_MAX}) {
            int want = int(distinct.size() % unsigned(mod));
            assert(count_distinct_subsequences(a, mod) == want);
            assert(count_distinct_subsequences(s, mod) == want);
        }
    }
    std::vector<int> all(500000, -7);
    assert(count_distinct_subsequences(all, 998244353) == 500000);
    std::iota(all.begin(), all.end(), -250000);
    long pow2 = 1;
    for (int i = 0; i < int(all.size()); ++i) pow2 = 2 * pow2 % INT_MAX;
    assert(count_distinct_subsequences(all, INT_MAX) == (pow2 + INT_MAX - 1) % INT_MAX);
    assert(count_distinct_subsequences(std::vector<long>{LONG_MAX, LONG_MIN, LONG_MAX}, 998244353) == 6);
}
