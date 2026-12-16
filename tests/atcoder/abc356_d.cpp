#include "math/count_mod_less.hpp"
#include "math/modint.hpp"

#include <iostream>

int main() {
    long n, m;
    std::cin >> n >> m;

    mint answer = 0;
    for (long bit = 1; bit <= m; bit *= 2) {
        if (!(m & bit)) continue;
        // このビットが 0 なのは、k を 2*bit で割った余りが bit 未満のとき。
        long zeros = count_mod_less(n + 1, 2 * bit, 1, 0, bit);
        answer += n + 1 - zeros;
    }
    std::cout << answer << '\n';
}
