#pragma once
#include <cassert>
#include <limits>

// floor(n/i) が一定となる極大区間 [l, r) を昇順に列挙し、f(l, r, 商) を呼ぶ。
// 0 <= n < LONG_MAX、対象は 1 <= i <= n。n = 0 なら呼び出さない。
// f が O(1) のとき時間 O(√n)、追加空間 O(1)。
template <class F>
void for_each_quotient(long n, F f) {
    assert(0 <= n && n < std::numeric_limits<long>::max());
    for (long l = 1; l <= n;) {
        long q = n / l;
        long r = n / q + 1;
        f(l, r, q);
        l = r;
    }
}
