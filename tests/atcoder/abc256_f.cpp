#include "data_structure/segtree/arithmetic.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<mint998244353> a(n), c(n);
    mint998244353 b = 0, sum = 0;
    for (int i = 0; i < n; ++i) {
        long v;
        std::cin >> v;
        a[i] = v;
        b += a[i];
        sum += b;
        c[i] = sum;
    }
    RangeArithmetic<mint998244353> seg(c);
    while (q--) {
        int type, x;
        std::cin >> type >> x;
        --x;
        if (type == 1) {
            long v;
            std::cin >> v;
            mint998244353 delta = mint998244353(v) - a[x];
            // B[x..] には一律 delta、したがって C[x..] には delta, 2*delta, ... が加わる。
            seg.apply_arithmetic_add(x, n, delta, delta);
            a[x] = v;
        } else {
            // 3 段目の D[x] は、木に保持した 2 段目 C の区間 [0, x+1) の和。
            std::cout << seg.prod_sum(0, x + 1).val() << '\n';
        }
    }
}
