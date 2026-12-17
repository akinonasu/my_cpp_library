#include "data_structure/fenwick_tree.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    long k;
    std::cin >> n >> k;
    std::vector<int> p(n);
    for (int& x : p) {
        std::cin >> x;
        --x;
    }

    // 転倒数が上限以下の区間を数え、上限 k と k - 1 の差を取る。時間 O(n log n)、空間 O(n)。
    auto count_at_most = [&](long limit) {
        if (limit < 0) return 0L;
        FenwickTree<int> freq(n);
        long inversions = 0, count = 0;
        int l = 0;
        for (int r = 1; r <= n; ++r) {
            // 右に足すときは自分より大きい値、左から外すときは小さい値が転倒の相手。
            int x = p[r - 1];
            inversions += freq.sum(x + 1, n);
            freq.add(x, 1);
            while (inversions > limit) {
                int y = p[l++];
                inversions -= freq.sum(y);
                freq.add(y, -1);
            }
            // [l, r) が条件を満たせば、左端をさらに右へ動かしてもよい。
            count += r - l;
        }
        return count;
    };
    std::cout << count_at_most(k) - count_at_most(k - 1) << '\n';
}
