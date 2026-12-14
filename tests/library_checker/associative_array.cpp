#include "data_structure/fast_unordered_map.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;
    FastUnorderedMap<long, long> map;
    while (q--) {
        int type;
        long key;
        std::cin >> type >> key;
        if (type == 0) {
            long value;
            std::cin >> value;
            map[key] = value;
        } else {
            // 未登録キーの照会では要素を増やさない。
            const auto* value = map.find_ptr(key);
            std::cout << (value ? *value : 0) << '\n';
        }
    }
}
