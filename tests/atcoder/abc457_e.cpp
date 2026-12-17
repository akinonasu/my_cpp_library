#include "data_structure/wavelet_matrix.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> by_left(n);
    for (int i = 0; i < m; ++i) {
        int l, r;
        std::cin >> l >> r;
        by_left[l - 1].push_back(r);
    }

    // 半開区間 [l, r) の布を左端順に並べ、左端が [a, b) の布の右端を [offset[a], offset[b]) に集める。
    std::vector<int> offset(n + 1), right;
    right.reserve(m);
    for (int l = 0; l < n; ++l) {
        right.insert(right.end(), by_left[l].begin(), by_left[l].end());
        offset[l + 1] = int(right.size());
    }
    WaveletMatrix<int, void> wm(right);
    auto can_cover = [&](int s, int t) {
        // 1 枚目は s から始まり t を越えない最長の布でよい。
        auto [ok, r] = wm.prev_value_le(offset[s], offset[s + 1], t);
        if (!ok) return false;
        // 全体を覆えたら、範囲内に収まる布が自身を含めて 2 枚以上あればよい。
        if (r == t) return wm.count_less_eq(offset[s], m, t) >= 2;
        // それ以外では、左端が s 以上 r 以下で右端が t の布を探す。
        return wm.rank(t, offset[s], offset[r + 1]) > 0;
    };
    int q;
    std::cin >> q;
    while (q--) {
        int s, t;
        std::cin >> s >> t;
        std::cout << (can_cover(s - 1, t) ? "Yes" : "No") << '\n';
    }
}
