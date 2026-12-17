#include "data_structure/compressed_multiset.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<long> score(n), quota(n);
    for (int i = 0; i < n; ++i) std::cin >> score[i] >> quota[i];

    // 得点を変更するクエリだけが新しい値を増やす。枚数分のカードは展開しない。
    int q;
    std::cin >> q;
    struct Query {
        int type, x;
        long y;
    };
    std::vector<Query> queries(q);
    std::vector<long> values = score;
    for (auto& [type, x, y] : queries) {
        std::cin >> type >> x;
        if (type != 3) std::cin >> y;
        if (type == 1) values.push_back(y);
    }

    CompressedMultiset cards(values);
    for (int i = 0; i < n; ++i) cards.add(score[i], quota[i]);
    for (auto [type, x, y] : queries) {
        if (type == 3) {
            // 選ぶ枚数・得点がともに 10^9 以下なので答えは long に収まる。
            std::cout << (x > cards.size() ? -1 : long(cards.sum_largest(x))) << '\n';
            continue;
        }
        int i = x - 1;
        if (type == 1) {
            cards.add(score[i], -quota[i]);
            score[i] = y;
            cards.add(score[i], quota[i]);
        } else {
            cards.add(score[i], y - quota[i]);
            quota[i] = y;
        }
    }
}
