#include "data_structure/wavelet_matrix.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> pos(n);
    for (int i = 0; i < n; ++i) {
        int a;
        std::cin >> a;
        pos[a - 1] = i;
    }
    // 逆順列を使うと、値の範囲 [lo, hi) の中で元の位置が小さい順に取り出せる。
    WaveletMatrix<int, void> wm(pos);
    struct Rect {
        int l, r, lo, hi;  // 元の位置 [l, r) と 0 始まりの値 [lo, hi) の両方に入る要素だけを残す。
    };
    auto size = [&](const Rect& a) { return wm.range_freq(a.lo, a.hi, a.l, a.r); };

    int q;
    std::cin >> q;
    std::vector<Rect> seq(q + 1);
    seq[0] = {0, n, 0, n};
    for (int i = 1; i <= q; ++i) {
        int t, s, x;
        std::cin >> t >> s >> x;
        auto& [l, r, lo, hi] = seq[s];
        seq[i] = seq[s];
        if (t == 1) {
            // l より前の位置を飛ばし、先頭 x 個を残す。全て残すときは r で分割する。
            int cut = r;
            if (x < size(seq[s])) cut = wm.kth_smallest(lo, hi, wm.count_less(lo, hi, l) + x);
            r = seq[i].l = cut;
        } else {
            // 元の値が x 以下なら、0 始まりに直した値は x 未満。
            int cut = std::clamp(x, lo, hi);
            hi = seq[i].lo = cut;
        }
        std::cout << size(seq[i]) << '\n';
    }
}
