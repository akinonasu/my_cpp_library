#include "data_structure/monoid.hpp"

#include <cassert>
#include <climits>
#include <functional>
#include <iostream>
#include <numeric>
#include <sstream>
#include <type_traits>
#include <vector>

#include "data_structure/disjoint_sparse_table.hpp"
#include "data_structure/segtree/applied_segtree.hpp"
#include "data_structure/segtree/segtree.hpp"
#include "data_structure/segtree/segtree_2d.hpp"
#include "data_structure/swag.hpp"

template <class M, class F>
void check(const std::vector<typename M::S>& a, typename M::S e, F fold) {
    using T = typename M::S;
    MonoidSegTree<M> seg(a);
    MonoidDisjointSparseTable<M> tab(a);
    MonoidSegTree2D<M> grid(std::vector<std::vector<T>>{a});
    int n = int(a.size());
    for (int l = 0; l <= n; ++l) {
        MonoidAggregateDeque<M> q;
        T x = e;
        for (int r = l; r <= n; ++r) {
            assert(seg.prod(l, r) == x && tab.prod(l, r) == x);
            assert(grid.prod(0, l, 1, r) == x && q.prod() == x);
            if (r == n) break;
            q.push_back(a[r]);
            x = fold(x, a[r]);
        }
    }
}

template <class M>
constexpr bool supports_2d = requires { typename MonoidSegTree2D<M>; };

int main() {
    check<monoid::Sum<>>({}, 0, std::plus<>());
    check<monoid::Sum<>>({-4, 1L << 40, -2, -2}, 0, std::plus<>());
    check<monoid::Min<>>({LONG_MAX, -2, -2, LONG_MIN}, LONG_MAX, [](long a, long b) { return a < b ? a : b; });
    check<monoid::Max<>>({LONG_MIN, -2, -2, LONG_MAX}, LONG_MIN, [](long a, long b) { return a > b ? a : b; });
    check<monoid::Gcd<>>({0, 6, 12, 0, 8}, 0, [](long a, long b) { return std::gcd(a, b); });
    check<monoid::Xor<int>>({-1, 8, 8, 5}, 0, std::bit_xor<>());
    check<monoid::Xor<bool>>({false, true, true}, false, std::not_equal_to<>());
    check<monoid::And<int>>({-1, -8, 7}, -1, std::bit_and<>());
    check<monoid::And<unsigned>>({UINT_MAX, 3, 7, 4}, UINT_MAX, std::bit_and<>());
    check<monoid::And<bool>>({true, false, true}, true, std::logical_and<>());
    check<monoid::Or<bool>>({false, true, false}, false, std::logical_or<>());
    check<monoid::Or<>>({0, 3, 8, -1}, 0, std::bit_or<>());

    // 演算名からの短縮形と共通モノイド版は同じ型。vector<int> からの型推論も保つ。
    RangeSum s(std::vector<int>{4, 1});
    RangeSum2D g(std::vector<std::vector<int>>{{4, 1}, {2, -5}});
    static_assert(std::is_same_v<decltype(s), MonoidSegTree<monoid::Sum<int>>>);
    static_assert(std::is_same_v<RangeMin<>, MonoidSegTree<monoid::Min<>>>);
    static_assert(std::is_same_v<RangeMax<>, MonoidSegTree<monoid::Max<>>>);
    static_assert(std::is_same_v<RangeGcd<>, MonoidSegTree<monoid::Gcd<>>>);
    static_assert(std::is_same_v<RangeXor<>, MonoidSegTree<monoid::Xor<>>>);
    static_assert(std::is_same_v<RangeAnd<>, MonoidSegTree<monoid::And<>>>);
    static_assert(std::is_same_v<RangeOr<>, MonoidSegTree<monoid::Or<>>>);
    static_assert(std::is_same_v<decltype(g), MonoidSegTree2D<monoid::Sum<int>>>);
    static_assert(std::is_same_v<RangeMin2D<>, MonoidSegTree2D<monoid::Min<>>>);
    static_assert(std::is_same_v<RangeMax2D<>, MonoidSegTree2D<monoid::Max<>>>);
    static_assert(std::is_same_v<RangeGcd2D<>, MonoidSegTree2D<monoid::Gcd<>>>);
    s.set(1, -3);
    g.set(1, 1, -3);
    assert(s.all_prod() == 1 && g.all_prod() == 4);
    std::ostringstream out;
    auto old = std::cerr.rdbuf(out.rdbuf());
    s.dump();
    g.dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "SegTree (n=2): [4, -3]\n[4 1]\n[2 -3]\n");
#else
    assert(out.str().empty());
#endif

    // 非可換な演算は一次元の 3 種で使える。同値なら列の左側が優先。
    using A = applied_seg::ArgMin<>;
    static_assert(!supports_2d<A>);
    MonoidSegTree<A> seg({{4, 0}, {-1, 1}, {-1, 2}});
    MonoidDisjointSparseTable<A> tab({{4, 0}, {-1, 1}, {-1, 2}});
    MonoidAggregateDeque<A> q;
    q.push_back({-1, 2});
    q.push_front({-1, 1});
    assert(seg.all_prod().idx == 1 && tab.all_prod().idx == 1 && q.prod().idx == 1);
    q.pop_front();
    assert(q.prod().idx == 2 && tab.prod(0, 0).idx == -1);
}
