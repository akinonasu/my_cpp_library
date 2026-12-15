#pragma once
#include <cassert>
#include <vector>

// 長さ 0 から n までの撹乱順列の個数（モンモール数）を mod で割った余り。
// n >= 0、mod > 0（合成数や 1 も可）。時間・空間ともに O(n + 1)。
inline std::vector<int> montmort_numbers_mod(int n, int mod) {
    assert(n >= 0 && mod > 0);
    std::vector<int> d(long(n) + 1);
    d[0] = 1 % mod;
    // D_i = i D_{i-1} + (-1)^i。奇数のときは -1 を mod - 1 に置き換える。
    for (int k = 0; k < n; ++k) {
        int i = k + 1;
        d[i] = int((long(i) * d[k] + (i % 2 == 0 ? 1 : mod - 1)) % mod);
    }
    return d;
}
