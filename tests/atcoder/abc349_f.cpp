#include "math/divisor_lattice.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    long m;
    std::cin >> n >> m;
    DivisorLattice lattice(m);
    std::vector<int> count(lattice.size());
    for (int i = 0; i < n; ++i) {
        long a;
        std::cin >> a;
        int j = lattice.index(a);
        if (j != -1) ++count[j];
    }

    // d の約数だけを選ぶと、最小公倍数も d の約数になる。空集合は数えない。
    lattice.divisor_zeta_transform(count);
    std::vector<mint> ways(lattice.size());
    for (int i = 0; i < lattice.size(); ++i) ways[i] = mint(2).pow(count[i]) - 1;

    // 逆変換すると最小公倍数がちょうど d になる選び方が残る。
    lattice.divisor_zeta_transform(ways, true);
    std::cout << ways[lattice.index(m)] << '\n';
}
