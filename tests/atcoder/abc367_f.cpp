#include "algorithm/zobrist_hash.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n), b(n);
    for (int& x : a) std::cin >> x;
    for (int& x : b) std::cin >> x;

    // 出現回数の偶奇ではなく、重複を含む多重集合を同じ乱数種で比較する。
    const auto seed = zobrist::default_seed();
    const zobrist::RangeZobristMultiset ha(a, seed), hb(b, seed);

    // 前処理 O(n)、各クエリ O(1)。ハッシュが衝突すると誤判定し得る。
    while (q--) {
        int l1, r1, l2, r2;
        std::cin >> l1 >> r1 >> l2 >> r2;
        --l1;
        --l2;
        bool same = r1 - l1 == r2 - l2 && ha.query(l1, r1) == hb.query(l2, r2);
        std::cout << (same ? "Yes" : "No") << '\n';
    }
}
