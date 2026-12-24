#include "math/divisor_lattice.hpp"
#include "math/modint.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
    int n;
    std::string s;
    std::cin >> n >> s;

    DivisorLattice lattice(n);
    const auto& divisors = lattice.divisors();
    std::vector<mint> ways(lattice.size());
    for (int i = 0; i < lattice.size(); ++i) {
        int d = int(divisors[i]);
        // 周期 d の表は、同じ剰余類のどこかで高橋君が欠勤すれば必ず出勤にする。
        std::vector<bool> forced(d);
        for (int j = 0; j < n; ++j)
            if (s[j] == '.') forced[j % d] = true;
        ways[i] = mint(2).pow(std::count(forced.begin(), forced.end(), false));
    }

    // 周期 d を持つ表は、最小周期が d の約数である表の和。逆変換で重複を除く。
    lattice.divisor_zeta_transform(ways, true);
    mint ans = 0;
    for (int i = 0; i < lattice.size(); ++i)
        if (divisors[i] < n) ans += ways[i];
    std::cout << ans << '\n';
}
