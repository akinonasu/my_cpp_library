#include "data_structure/segtree/lazy_segtree.hpp"

#include <cassert>
#include <climits>
#include <cstdint>
#include <random>
#include <type_traits>
#include <utility>
#include <vector>

template <class Tree, class X>
constexpr bool has_first_at_least = requires(Tree& tree, X x) { tree.first_at_least(0, 0, x); };

template <class Tree, class X>
constexpr bool has_first_at_most = requires(Tree& tree, X x) { tree.first_at_most(0, 0, x); };

static_assert(has_first_at_least<RangeAddMax<long>, int> && has_first_at_least<RangeUpdateMax<int>, unsigned long long>);
static_assert(has_first_at_most<RangeAddMin<int>, long> && has_first_at_most<RangeUpdateMin<unsigned long>, int>);
static_assert(has_first_at_least<RangeUpdateMax<unsigned long>, long> && has_first_at_least<RangeAddMax<signed char>, unsigned short>);
static_assert(!has_first_at_most<RangeAddMax<int>, int> && !has_first_at_most<RangeUpdateMax<int>, int>);
static_assert(!has_first_at_least<RangeAddMin<int>, int> && !has_first_at_least<RangeUpdateMin<int>, int>);
static_assert(!has_first_at_least<RangeAddSum<int>, int> && !has_first_at_most<RangeAddSum<int>, int>);
static_assert(!has_first_at_least<RangeUpdateSum<int>, int> && !has_first_at_most<RangeUpdateSum<int>, int>);
static_assert(!has_first_at_least<RangeAffineSum<int>, int> && !has_first_at_most<RangeAffineSum<int>, int>);
static_assert(!has_first_at_least<RangeAddMax<unsigned>, int> && !has_first_at_most<RangeAddMin<unsigned>, int>);
static_assert(!has_first_at_least<RangeAddMax<double>, int> && !has_first_at_most<RangeAddMin<bool>, int>);
static_assert(!has_first_at_least<RangeUpdateMax<int>, double> && !has_first_at_most<RangeUpdateMin<int>, char>);
static_assert(!has_first_at_least<RangeAddMax<int>, bool> && !has_first_at_most<RangeUpdateMin<char16_t>, int>);
static_assert(!has_first_at_least<const RangeUpdateMax<int>, int> && !has_first_at_most<const RangeAddMin<int>, int>);
using AddMax = internal::lazy_ops::AddMax<int>;
using ExplicitMax = LazySegTree<int, AddMax::op, AddMax::e, int, AddMax::mapping, AddMax::composition, AddMax::id>;
static_assert(std::is_same_v<RangeAddMax<int>, ExplicitMax>);
using DifferentLeaf = LazySegTree<int, AddMax::op, AddMax::e, int, AddMax::mapping, AddMax::composition, AddMax::id, [] { return 0; }>;
static_assert(!has_first_at_least<DifferentLeaf, int>);

// 符号・幅の混在を含め、各要素を直接判定する独立な参照実装。
template <bool Max, class Tree, class T, class X>
void check(const std::vector<T>& a, Tree& tree, int l, int r, X x) {
    int i = l;
    if constexpr (Max) {
        while (i < r && __int128_t(a[i]) < __int128_t(x)) ++i;
        assert(tree.first_at_least(l, r, x) == i);
    } else {
        while (i < r && __int128_t(a[i]) > __int128_t(x)) ++i;
        assert(tree.first_at_most(l, r, x) == i);
    }
}

template <bool Max, class Tree, class T, class X>
void check_all(const std::vector<T>& a, Tree& tree, X x) {
    int n = int(a.size());
    for (int l = 0; l <= n; ++l)
        for (int r = l; r <= n; ++r) check<Max>(a, tree, l, r, x);
}

template <bool Max, bool Add, class Tree>
void check_random(std::mt19937& rng) {
    for (int trial = 0; trial < 100; ++trial) {
        int n = int(rng() % 27);
        std::vector<long> a(n);
        for (long& v : a) v = int(rng() % 21) - 10;
        Tree tree(a);
        for (int q = 0; q < 200; ++q) {
            int l = int(rng() % (n + 1)), r = int(rng() % (n + 1));
            if (l > r) std::swap(l, r);
            long v = int(rng() % 21) - 10;
            switch (rng() % 5) {
              case 0:
                tree.apply(l, r, v);
                for (int i = l; i < r; ++i) {
                    if constexpr (Add) a[i] += v;
                    else a[i] = v;
                }
                break;
              case 1:
                if (l < n) {
                    tree.set(l, v);
                    a[l] = v;
                }
                break;
              case 2:
                if (l < n) {
                    tree.apply(l, v);
                    if constexpr (Add) a[l] += v;
                    else a[l] = v;
                }
                break;
              default:
                check<Max>(a, tree, l, r, v);
                break;
            }
            // 更新直後（get による先行 push なし）も検索する。
            check<Max>(a, tree, l, r, v);
            check<Max>(a, tree, l, r, unsigned(rng() % 21));
            check<Max>(a, tree, l, r, LONG_MIN);
            check<Max>(a, tree, l, r, ULLONG_MAX);
            if (q % 25 == 0)
                for (int i = 0; i < n; ++i) assert(tree.get(i) == a[i]);
        }
    }
}

int main() {
    // 全配列・全区間。0 要素、1 要素、等値、区間外にのみ該当する場合も含む。
    for (int n = 0, ways = 1; n <= 5; ++n, ways *= 3) {
        for (int mask = 0; mask < ways; ++mask) {
            std::vector<int> a(n);
            int code = mask;
            for (int& v : a) {
                v = code % 3 - 1;
                code /= 3;
            }
            RangeAddMax<int> add_max(a);
            RangeAddMin<int> add_min(a);
            RangeUpdateMax<int> update_max(a);
            RangeUpdateMin<int> update_min(a);
            for (int x = -2; x <= 2; ++x) {
                check_all<true>(a, add_max, x);
                check_all<false>(a, add_min, x);
                check_all<true>(a, update_max, x);
                check_all<false>(a, update_min, x);
            }
        }
    }

    // 加算系の単位元をまたぐしきい値と未設定の葉。INT / LONG の幅の違いも確認。
    constexpr int inf = INT_MAX / 4;
    RangeAddMax<int> add_max(5);
    RangeAddMin<int> add_min(5);
    assert(add_max.first_at_least(1, 4, -inf) == 1);
    assert(add_min.first_at_most(1, 4, inf) == 1);
    assert(add_max.first_at_least(1, 4, -inf + 1) == 4);
    assert(add_min.first_at_most(1, 4, inf - 1) == 4);

    std::vector<int> a{1 - inf, 0, inf - 1, -1, 7};
    RangeAddMax<int> mx(a);
    RangeAddMin<int> mn(a);
    for (long x : {LONG_MIN, long(INT_MIN), long(-inf), long(1 - inf), -1L, 0L,
                   long(inf - 1), long(inf), long(INT_MAX), LONG_MAX}) {
        check_all<true>(a, mx, x);
        check_all<false>(a, mn, x);
    }
    check_all<true>(a, mx, ULLONG_MAX);
    check_all<false>(a, mn, ULLONG_MAX);
    check_all<true>(a, mx, 0U);
    check_all<false>(a, mn, 0U);

    constexpr long long_inf = LONG_MAX / 4;
    std::vector<long> near_limits{1 - long_inf, long_inf - 1, 0};
    RangeAddMax<long> long_max(near_limits);
    RangeAddMin<long> long_min(near_limits);
    for (long x : {LONG_MIN, -long_inf, 1 - long_inf, long_inf - 1, long_inf, LONG_MAX}) {
        check_all<true>(near_limits, long_max, x);
        check_all<false>(near_limits, long_min, x);
    }
    check_all<true>(near_limits, long_max, ULLONG_MAX);
    check_all<false>(near_limits, long_min, ULLONG_MAX);

    // 代入系は要素型全域、単位元と同値の実データにも作用できる。
    std::vector<long> b{LONG_MIN, LONG_MAX, 0, -2, LONG_MIN};
    RangeUpdateMax max_tree(b);
    RangeUpdateMin min_tree(b);
    static_assert(std::is_same_v<decltype(max_tree), RangeUpdateMax<long>>);
    max_tree.apply(0, 3, LONG_MAX);
    min_tree.apply(0, 3, LONG_MAX);
    for (int i = 0; i < 3; ++i) b[i] = LONG_MAX;
    for (long x : {LONG_MIN, -1L, 0L, LONG_MAX}) {
        check_all<true>(b, max_tree, x);
        check_all<false>(b, min_tree, x);
    }
    check_all<true>(b, max_tree, ULLONG_MAX);
    check_all<false>(b, min_tree, ULLONG_MAX);
    max_tree.apply(0, 5, LONG_MIN);
    min_tree.apply(0, 5, LONG_MIN);
    b.assign(5, LONG_MIN);
    check_all<true>(b, max_tree, LONG_MIN);
    check_all<false>(b, min_tree, LONG_MIN);
    check_all<true>(b, max_tree, 0U);
    check_all<false>(b, min_tree, 0U);

    std::vector<unsigned long> u{0, ULONG_MAX, 0, 17, ULONG_MAX};
    RangeUpdateMax<unsigned long> umx(u);
    RangeUpdateMin<unsigned long> umn(u);
    umx.apply(2, 4, ULONG_MAX);
    umn.apply(2, 4, ULONG_MAX);
    u[2] = u[3] = ULONG_MAX;
    check_all<true>(u, umx, -1L);
    check_all<false>(u, umn, -1L);
    check_all<true>(u, umx, LONG_MAX);
    check_all<false>(u, umn, LONG_MAX);
    check_all<true>(u, umx, ULONG_MAX);
    check_all<false>(u, umn, ULONG_MAX);

    std::mt19937 rng(389);
    check_random<true, true, RangeAddMax<long>>(rng);
    check_random<false, true, RangeAddMin<long>>(rng);
    check_random<true, false, RangeUpdateMax<long>>(rng);
    check_random<false, false, RangeUpdateMin<long>>(rng);

    // 公式使用例と同じ規模。末尾直前で範囲を区切っても、結果は r を超えない。
    constexpr int n = 500000;
    RangeAddMax<int> big_add(std::vector<int>(n, 0));
    RangeUpdateMin<int> big_update(std::vector<int>(n, INT_MAX));
    for (int i = 1; i <= 200000; ++i) {
        big_add.apply(0, n - 1, 1);
        big_update.apply(1, n, i);
        assert(big_add.first_at_least(0, n, i) == 0);
        assert(big_add.first_at_least(n - 1, n, i) == n);
        assert(big_update.first_at_most(0, 1, i) == 1);
        assert(big_update.first_at_most(0, n, i) == 1);
    }

    // 遅延更新を含む小さな木の dump() も通常ビルドでは無出力。
    RangeAddMax<int> demo(std::vector<int>{0, 1, 2, 3});
    demo.apply(0, 4, 2);
    demo.dump();
}
