#include "algorithm/max_disjoint_subarray_sum.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <vector>

// 全部分集合を列挙し、選んだ添字が何区間に分かれるかを直接数える。
void check(const std::vector<long>& a) {
    int n = int(a.size());
    std::vector<long> expected(n + 1);
    for (int mask = 0; mask < (1 << n); ++mask) {
        long sum = 0;
        int runs = 0;
        for (int i = 0; i < n; ++i) {
            if (!(mask >> i & 1)) continue;
            sum += a[i];
            if (i == 0 || !(mask >> (i - 1) & 1)) ++runs;
        }
        expected[runs] = std::max(expected[runs], sum);
    }
    for (int k = 0; k <= n; ++k) {
        if (k > 0) expected[k] = std::max(expected[k], expected[k - 1]);
        assert(max_disjoint_subarray_sum(a, k) == expected[k]);
    }
}

int main() {
    assert(max_disjoint_subarray_sum({}, INT_MAX) == 0);
    assert(max_disjoint_subarray_sum({LONG_MIN}, 1) == 0);
    assert(max_disjoint_subarray_sum({7, -2, 6, -10, 5}, 2) == 16);
    assert(max_disjoint_subarray_sum({7, -2, 6, -10, 5}, INT_MAX) == 18);
    // 答え以外の部分集合の和は long の範囲を超えてもよい。
    assert(max_disjoint_subarray_sum({LONG_MAX, LONG_MIN, LONG_MIN, LONG_MAX}, 1) == LONG_MAX);
    for (int n = 0, count = 1; n <= 8; ++n, count *= 3) {
        std::vector<long> a(n);
        for (int code = 0; code < count; ++code) {
            int t = code;
            for (long& x : a) {
                x = t % 3 - 1;
                t /= 3;
            }
            check(a);
        }
    }
}
