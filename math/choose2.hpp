#pragma once
#include <cassert>

// n 個の相異なる要素から順序を区別せず 2 個を選ぶ組数 nC2。
// 0 <= n <= 2^32 (LP64 の long に結果が収まる範囲)。n = 0, 1 なら 0。
// 時間 O(1)、追加空間 O(1)。
constexpr long choose2(long n) {
    assert(0 <= n && n <= (1L << 32));
    // n <= 2^32 なら 2 で割る前の積も unsigned long に収まる。
    // n = 0 の場合も符号なし整数演算なので 0 になる。
    auto m = static_cast<unsigned long>(n);
    return long(m * (m - 1) / 2);
}
