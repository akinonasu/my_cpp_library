#include "data_structure/segtree/dual_segtree.hpp"
#include "data_structure/segtree/persistent_segtree.hpp"
#include "data_structure/segtree/sparse_segtree.hpp"

#include <cassert>
#include <climits>
#include <type_traits>
#include <vector>

int main() {
    constexpr long big = 3'000'000'000L;

    // 同じ版から分岐しても、元の版・他方の版は変化しない。
    PersistentRangeSum<> history(3);
    int a = history.set(0, 0, big);
    int b = history.set(a, 2, big);
    int c = history.set(a, 0, -1);
    assert(history.all_prod(0) == 0 && history.all_prod(a) == big);
    assert(history.prod(b, 0, 3) == 2 * big && history.prod(b, 2, 2) == 0);
    assert(history.get(c, 0) == -1 && history.get(c, 2) == 0);
    history.dump();

    // 両端を含む long 全域。未設定点・空区間の和は 0。
    SparseRangeSum<> points;
    points.set(LONG_MIN, big);
    points.set(LONG_MAX, big);
    assert(points.all_prod() == 2 * big && points.get(0) == 0);
    assert(points.prod(LONG_MIN, LONG_MAX) == big && points.prod(0, 0) == 0);
    points.set(LONG_MAX, -1);
    assert(points.prod(LONG_MAX, __int128_t(LONG_MAX) + 1) == -1);
    points.dump();

    // 重なる加算の後、一点だけを上書きする。
    DualRangeAdd<> values(std::vector<long>{1, 2, 3, 4});
    values.apply(0, 4, big);
    values.apply(0, 4, big);
    values.apply(1, 3, -1);
    values.apply(0, 0, big);
    values.set(2, 7);
    assert(values.get(0) == 2 * big + 1 && values.get(1) == 2 * big + 1);
    assert(values.get(2) == 7 && values.get(3) == 2 * big + 4);
    values.dump();

    // 区間最大値では、長さ指定の初期値・未設定点は 0 でなく最小値。
    MonoidPersistentSegTree<monoid::Max<>> versions(2);
    int v = versions.set(0, 1, -5);
    assert(versions.all_prod(0) == LONG_MIN && versions.prod(v, 0, 2) == -5);
    MonoidSparseSegTree<monoid::Max<>> coords;
    coords.set(-100, -3);
    assert(coords.prod(-101, -100) == LONG_MIN && coords.prod(-101, 0) == -3);

    PersistentRangeSum inferred(std::vector<int>{1, 2});
    static_assert(std::is_same_v<decltype(inferred), MonoidPersistentSegTree<monoid::Sum<int>>>);
    static_assert(std::is_same_v<SparseRangeSum<int>, MonoidSparseSegTree<monoid::Sum<int>>>);
    static_assert(std::is_same_v<decltype(DualRangeAdd<int>().get(0)), int>);
}
