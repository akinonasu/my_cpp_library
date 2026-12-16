#include "data_structure/interval_map.hpp"
#include "math/modint.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long n;
    int q;
    std::cin >> n >> q;
    IntervalMap<long> last(0, n, 0);
    const mint half = mint(2).inv();
    while (q--) {
        long day, l, r;
        std::cin >> day >> l >> r;
        mint answer = 0;
        last.assign(l - 1, r, day, [&](long a, long b, long prev) {
            // [a, b) は木の番号 a+1 から b。積を取る前に法で割った余りに直す。
            mint sum = mint(a + 1 + b) * mint(b - a) * half;
            answer += mint(day - prev) * sum;
        });
        std::cout << answer << '\n';
    }
}
