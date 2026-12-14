#include "data_structure/ordered_set.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    OrderedMultiset<int> s;
    s.reserve(n + q);
    for (int i = 0; i < n; ++i) {
        int x;
        std::cin >> x;
        s.insert(x);
    }
    while (q--) {
        int type;
        std::cin >> type;
        if (type == 0) {
            int x;
            std::cin >> x;
            s.insert(x);
        } else {
            // 最小値または最大値を取り出し、同じ値が複数あっても 1 個だけ消す。
            int x = s.kth(type == 1 ? 0 : s.size() - 1);
            s.erase(x);
            std::cout << x << '\n';
        }
    }
}
