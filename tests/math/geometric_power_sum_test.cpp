#include "math/geometric_power_sum.hpp"
#include "math/modint.hpp"

#include <cassert>
#include <climits>

int main() {
    static_assert(geometric_power_sum(0, 0) == std::pair(1, 0));
    static_assert(geometric_power_sum(-2, 5) == std::pair(-32, 11));
    static_assert(geometric_power_sum(1L, LONG_MAX) == std::pair(1L, LONG_MAX));

    // 法 1、公比 0・1、r - 1 の逆元がない場合も含めて逐次計算と比較する。
    for (int m = 1; m <= 40; ++m) {
        dmint::set_mod(m);
        for (int r = 0; r < m; ++r) {
            int p = 1 % m, s = 0;
            for (int n = 0; n <= 64; ++n) {
                auto [power, sum] = geometric_power_sum(dmint(r), n);
                assert(power == dmint(p) && sum == dmint(s));
                s = (s + p) % m;
                p = p * r % m;
            }
        }
    }

    // 10 ≡ 1 (mod 9) なので各項の剰余は 1。
    using M = StaticModInt<9>;
    static_assert(geometric_power_sum(M(10), LONG_MAX) == std::pair(M(1), M(LONG_MAX)));
}
