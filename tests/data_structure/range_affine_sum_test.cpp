#include "data_structure/segtree/lazy_segtree.hpp"
#include "math/modint.hpp"

#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <vector>

int main() {
    // 根に 2 回分の作用をためてから葉を読む。合成順が逆なら先頭は 19 ではなく 21 になる。
    RangeAffineSum<> seg(std::vector<long>{2, 5});
    seg.apply(0, 2, {2, 1});
    seg.apply(0, 2, {3, 4});
    assert(seg.all_prod().sum == 56);
    assert(seg.get(0).sum == 19 && seg.get(1).sum == 37);
    seg.dump();

    // Library Checker と同じ型で、重なる区間の更新と区間和を愚直な配列と照合する。
    constexpr long mod = mint::mod();
    std::mt19937 rng(294339);
    for (int n = 0; n <= 32; ++n) {
        RangeAffineSum<mint> tree(n);
        std::vector<long> a(n);
        for (int step = 0; step < 300; ++step) {
            int l = int(rng() % (n + 1)), r = int(rng() % (n + 1));
            if (l > r) std::swap(l, r);
            if (step % 3 != 2) {
                long b = rng() % 5, c = rng() % mod;
                tree.apply(l, r, {b, c});
                for (int i = l; i < r; ++i) a[i] = (b * a[i] + c) % mod;
            } else {
                auto node = tree.prod(l, r);
                assert(node.sum.val() == std::accumulate(a.begin() + l, a.begin() + r, 0L) % mod);
                assert(node.size == r - l);
            }
        }
    }
}
