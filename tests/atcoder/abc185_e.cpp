#include "string/edit_distance.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<int> a(n), b(m);
    for (int& x : a) std::cin >> x;
    for (int& x : b) std::cin >> x;
    // A の削除、B の削除をそれぞれ削除・挿入と見なし、不一致の組は置換する。
    std::cout << edit_distance(a, b) << '\n';
}
