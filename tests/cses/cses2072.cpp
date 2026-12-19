#include "data_structure/lazy_reversible_treap.hpp"
#include "data_structure/monoid.hpp"

#include <iostream>
#include <string>
#include <vector>

// 文字の順序だけを扱う。区間積には既存の Min を使い、文字への作用は恒等写像とする。
using M = monoid::Min<char>;
struct Identity {};
char mapping(Identity, char c, int) { return c; }
Identity composition(Identity, Identity) { return {}; }
Identity id() { return {}; }
using Sequence = LazyReversibleTreap<char, M::op, M::e, Identity, mapping, composition, id, M::commutative>;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::string s;
    std::cin >> n >> m >> s;
    Sequence seq(std::vector<char>(s.begin(), s.end()));
    while (m--) {
        int a, b;
        std::cin >> a >> b;
        // 1 始まりの [a, b] は [a-1, b)。切り取る部分と、その後ろの部分を入れ替える。
        seq.rotate(a - 1, b, n);
    }
    for (char c : seq.to_vector()) std::cout << c;
    std::cout << '\n';
}
