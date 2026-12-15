#include "math/count_diophantine.hpp"

#include <iostream>

int main() {
    int n;
    long a, b, c, x;
    std::cin >> n >> a >> b >> c >> x;

    // i を固定し、b*j + c*k = x - a*i を満たす (j, k) を [1, n+1) × [1, n+1) で数える。
    long ans = 0;
    for (int i = 1; i <= n; ++i) {
        ans += long(count_diophantine(b, c, x - a * i, 1, n + 1, 1, n + 1));
    }
    std::cout << ans << '\n';
}
