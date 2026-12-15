#include "data_structure/segtree/persistent_lazy_segtree.hpp"
#include "math/modint.hpp"

#include <algorithm>
#include <cassert>
#include <functional>
#include <limits>
#include <numeric>
#include <random>
#include <string>
#include <vector>

int main() {
    PersistentLazySegTree<RangeAddSum<>> empty;
    empty.reserve_updates(2);
    int same = empty.apply(0, 0, 0, 7);
    assert(empty.size() == 0 && same == 1 && empty.all_prod(same).sum == 0);
    assert(empty.copy_range(0, same, 0, 0) == 2 && empty.prod(2, 0, 0).size == 0);

    // 長さ指定の葉は 0。代入 0 と作用なしが区別される。
    PersistentLazySegTree<RangeUpdateSum<>> zeros(5);
    int full = zeros.apply(0, 0, 5, 3);
    int cleared = zeros.apply(full, 1, 4, 0);
    assert(zeros.all_prod(full).sum == 15 && zeros.all_prod(cleared).sum == 6);

    // 両方の根に遅延作用がある状態で区間をコピーし、元の版が変わらないことも調べる。
    PersistentLazySegTree<RangeAffineSum<>> seg(std::vector<long>{2, 3, 5, 7});
    int a = seg.apply(0, 0, 4, {2, 1});
    int b = seg.apply(a, 0, 4, {3, 4});
    int c = seg.copy_range(a, b, 1, 3);
    assert(seg.get(b, 0).sum == 19 && seg.all_prod(a).sum == 38);
    assert(seg.prod(c, 1, 3).sum == 62 && seg.all_prod(c).sum == 82);
    seg.dump();

    // 右側の更新を左側の遅延作用に合成してはならない。対象外の値を 2 倍するとあふれる。
    PersistentLazySegTree<RangeAffineSum<>> large(2);
    int first = large.apply(0, 0, 1, {0, std::numeric_limits<long>::max()});
    int second = large.apply(first, 1, 2, {2, 0});
    assert(large.all_prod(second).sum == std::numeric_limits<long>::max());

    // 可換でない区間積でも左からの順序を保つ。
    using Text = LazySegTree<std::string, std::plus<std::string>{}, [] { return std::string{}; }, bool,
                             [](bool flip, std::string s) {
                                 if (flip)
                                     for (auto& x : s) x = x == '0' ? '1' : '0';
                                 return s;
                             },
                             std::bit_xor<bool>{}, [] { return false; }>;
    PersistentLazySegTree<Text> text(std::vector<std::string>{"0", "0", "1", "0", "1"});
    int flipped = text.apply(0, 0, 5, true);
    int mixed = text.copy_range(flipped, 0, 1, 4);
    assert(text.all_prod(mixed) == "10100" && text.prod(mixed, 1, 5) == "0100");

    // 全版を配列として保存し、任意の版から分岐する更新・コピーとその後の読み出しを照合する。
    constexpr long mod = mint::mod();
    std::mt19937 rng(126510);
    for (int n = 0; n <= 40; ++n) {
        std::vector<std::vector<long>> ref(1, std::vector<long>(n));
        for (long& x : ref[0]) x = rng() % mod;
        PersistentLazySegTree<RangeAffineSum<mint>> tree(ref[0]);
        if (n % 2) tree.reserve_updates(500);
        for (int i = 0; i < 500; ++i) {
            int v = int(rng() % ref.size()), s = int(rng() % ref.size());
            int l = int(rng() % (n + 1)), r = int(rng() % (n + 1));
            if (l > r) std::swap(l, r);
            auto next = ref[v];
            int id;
            if (rng() & 1) {
                long mul = rng() % mod, add = rng() % mod;
                for (int j = l; j < r; ++j) next[j] = (mul * next[j] + add) % mod;
                id = tree.apply(v, l, r, {mul, add});
            } else {
                std::copy(ref[s].begin() + l, ref[s].begin() + r, next.begin() + l);
                id = tree.copy_range(v, s, l, r);
            }
            ref.push_back(next);
            assert(id == i + 1 && tree.versions() == i + 2);
            for (int k : {v, s, id, int(rng() % ref.size())}) {
                int x = int(rng() % (n + 1)), y = int(rng() % (n + 1));
                if (x > y) std::swap(x, y);
                const auto& row = ref[k];
                auto result = tree.prod(k, x, y);
                assert(result.sum == std::accumulate(row.begin() + x, row.begin() + y, 0L) % mod && result.size == y - x);
                assert(tree.all_prod(k).sum == std::accumulate(row.begin(), row.end(), 0L) % mod);
                if (n) {
                    int p = int(rng() % n);
                    assert(tree.get(k, p).sum == row[p]);
                }
            }
        }
    }
}
