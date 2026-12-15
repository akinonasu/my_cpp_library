#include "data_structure/ordered_set.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;
    OrderedMultiset<long> values;
    while (q--) {
        int type;
        long x;
        std::cin >> type >> x;
        if (type == 1) {
            values.insert(x);
            continue;
        }
        int k;
        std::cin >> k;
        // x 以下の末尾から k 個目、または x 以上の先頭から k 個目を、昇順の 0 始まりの順位に直す。
        int rank = type == 2 ? values.count_le(x) - k : values.order_of_key(x) + k - 1;
        std::cout << (0 <= rank && rank < values.size() ? values.kth(rank) : -1) << '\n';
    }
}
