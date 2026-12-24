#pragma once
#include <cassert>
#include <cstddef>
#include <limits>
#include <vector>

// 0 始まりの順列 p の逆順列を返す。inv[p[i]] == i。空なら空。
// p は [0, n) の全単射、n は int に収まること。時間 O(n)、結果を除く追加空間 O(1)。
inline std::vector<int> inverse_permutation(const std::vector<int>& p) {
    assert(p.size() <= static_cast<std::size_t>(std::numeric_limits<int>::max()));
    int n = int(p.size());
    std::vector<int> inv(n, -1);
    for (int i = 0; i < n; ++i) {
        assert(0 <= p[i] && p[i] < n);
        assert(inv[p[i]] == -1);
        inv[p[i]] = i;
    }
    return inv;
}
