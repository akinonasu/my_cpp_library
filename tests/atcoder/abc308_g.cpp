#include "algorithm/neighbor_contribution_set.hpp"

#include <functional>
#include <iostream>

// a < b < c のとき、a と c が異なる最上位ビットで b は片方と一致し、その組の XOR は a と c の XOR より小さい。
// 同じ値も昇順で隣り合うので、右隣との XOR だけを見る。末尾はどの XOR よりも大きくする。
struct AdjacentXor {
    long operator()(const int*, int x, const int* right) const {
        return right ? (x ^ *right) : (1L << 30);
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    std::cin >> q;
    // 重複を許し、各要素の寄与の最小値を追跡する。総和も内部で持つため long を使う。
    NeighborContributionSet<int, long, AdjacentXor, std::less<int>, true, true> values;
    while (q--) {
        int type;
        std::cin >> type;
        if (type == 3) {
            std::cout << values.min_contrib().second << '\n';
        } else {
            int x;
            std::cin >> x;
            if (type == 1) {
                values.insert(x);
            } else {
                values.erase(x);
            }
        }
    }
}
