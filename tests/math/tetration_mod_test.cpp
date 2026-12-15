#include <cassert>
#include <climits>
#include "math/tetration_mod.hpp"

int main() {
    // 高さ 3 までは指数 a^a を直接計算し、素因数分解を使わずに照合する。
    for (int a = 0; a <= 6; ++a) {
        int power = 1;
        for (int i = 0; i < a; ++i) power *= a;
        for (int m = 1; m <= 128; ++m) {
            assert(tetration_mod(a, 0, m) == 1 % m);
            assert(tetration_mod(a, 1, m) == a % m);
            assert(tetration_mod(a, 2, m) == power % m);
            int want = 1 % m;
            for (int i = 0; i < power; ++i) want = want * a % m;
            assert(tetration_mod(a, 3, m) == want);
        }
    }
    assert(tetration_mod(2, 3, 32) == 16); // 小さい指数に φ(32) を足してはいけない
    assert(tetration_mod(2, 4, 32) == 0);  // 指数がちょうど φ(32)
    assert(tetration_mod(2, 4, 1 << 30) == 65536);
    assert(tetration_mod(2, 5, 1 << 30) == 0);
    assert(tetration_mod(0, INT_MAX, 2) == 0);
    assert(tetration_mod(0, INT_MAX - 1, 2) == 1);
    assert(tetration_mod(1, INT_MAX, 1) == 0);
    assert(tetration_mod(INT_MAX, INT_MAX, INT_MAX) == 0);
    assert(tetration_mod(INT_MAX - 1, INT_MAX, INT_MAX) == 1);
}
