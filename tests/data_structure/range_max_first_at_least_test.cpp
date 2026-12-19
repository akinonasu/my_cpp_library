#include "data_structure/segtree/segtree.hpp"

#include <cassert>
#include <climits>
#include <cstdint>
#include <vector>

template <class Tree, class T>
constexpr bool has_first_at_least = requires(const Tree& tree, T x) { tree.first_at_least(0, 0, x); };

static_assert(has_first_at_least<RangeMax<long>, int>);
static_assert(has_first_at_least<MonoidSegTree<monoid::Max<int>>, unsigned long long>);
static_assert(has_first_at_least<RangeMax<signed char>, unsigned short>);
static_assert(!has_first_at_least<RangeSum<int>, int> && !has_first_at_least<RangeMin<int>, int>);
using OtherIdentity = SegTree<int, monoid::Max<int>::op, monoid::Sum<int>::e>;
static_assert(!has_first_at_least<OtherIdentity, int>);
static_assert(!has_first_at_least<RangeMax<double>, int> && !has_first_at_least<RangeMax<int>, double>);
static_assert(!has_first_at_least<RangeMax<bool>, int> && !has_first_at_least<RangeMax<int>, bool>);
static_assert(!has_first_at_least<RangeMax<char>, int> && !has_first_at_least<RangeMax<int>, char16_t>);

// 符号・幅が異なる場合も、両方の値を表せる型で 1 点ずつ照合する。
template <class T, class X>
void check(const std::vector<T>& a, const RangeMax<T>& mx, X x) {
    int n = int(a.size());
    for (int l = 0; l <= n; ++l) {
        for (int r = l; r <= n; ++r) {
            int i = l;
            while (i < r && __int128_t(a[i]) < __int128_t(x)) ++i;
            assert(mx.first_at_least(l, r, x) == i);
        }
    }
}

int main() {
    // {-1, 0, 1} の全配列・全区間。単位元そのものが実データのときも確認する。
    for (int n = 0, ways = 1; n <= 6; ++n, ways *= 3) {
        for (int mask = 0; mask < ways; ++mask) {
            std::vector<int> a(n);
            int code = mask;
            for (int& v : a) {
                v = code % 3 - 1;
                code /= 3;
            }
            RangeMax<int> mx(a);
            for (int x = -2; x <= 2; ++x) check(a, mx, x);
            check(a, mx, 1U);
            if (n > 0) {
                a[n / 2] = INT_MIN;
                mx.set(n / 2, INT_MIN);
            }
            check(a, mx, INT_MIN);
            check(a, mx, LONG_MIN);
            check(a, mx, 0);
            check(a, mx, long(INT_MAX) + 1);
            check(a, mx, ULLONG_MAX);
        }
    }
    std::vector<unsigned long> a = {0, ULONG_MAX, 0, ULONG_MAX};
    RangeMax mx(a);
    check(a, mx, -1);
    check(a, mx, 0);
    check(a, mx, LONG_MAX);
    check(a, mx, ULONG_MAX);
}
