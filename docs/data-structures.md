# 配列と集合

[トップ](../README.md) · [ヘッダ・機能一覧](library-index.md#section-data-structures)

初期値を配列で持っているときは、次のように渡せます。例えば `a = {4, 1, 1, 8}` の場合、重複を残すかどうかで 2 番目の値が変わります。

| 構築例（`a` は `std::vector<int>`） | 問い合わせ | 結果 |
|---|---|---|
| [`OrderedSet<int> s(a);`](../data_structure/ordered_set.hpp) | `s[1]` | 4 |
| [`OrderedMultiset<int> s(a);`](../data_structure/ordered_set.hpp) | `s[1]` | 1 |
| [`KSmallestSum small(2, a);`](#example-k-smallest-sum) | `small.sum()` | 2 |
| [`KLargestSum large(2, a);`](#example-k-smallest-sum) | `large.sum()` | 12 |
| [`BinaryTrie<4> trie(a);`](#example-binary-trie) | `trie.min_xor(5)` | 1 |

<details>
<summary>このページの使用例</summary>

- [一点加算と区間和（Fenwick 木）](#example-fenwick-tree)
- [一点更新と区間最小値（セグメント木）](#example-segtree)
- [定番モノイドを op や e を書かずに使う](#example-standard-monoids)
- [区間加算と区間和（遅延セグメント木）](#example-lazy-segtree)
- [更新のない配列で区間積を求める](#example-sparse-table)
- [一点を更新しながら矩形和を求める](#example-fenwick-tree-2d)
- [盤面の矩形を加算しながら矩形和を求める](#example-range-add-sum-2d)
- [片方の座標を絞って累積和の境界を探す](#example-fenwick-tree-2d-prefix-search)
- [色や種類が異なる上位 K 件を持つ](#example-distinct-top-k)
- [連結した列を展開せずに指定位置を読む](#example-concat-dag)
- [多重集合の小さい方・大きい方から k 個の和を求める](#example-k-smallest-sum)
- [一直線上の点を近さでグループ分けする](#example-gap-components)
- [整数の多重集合で XOR を最小化する](#example-binary-trie)
- [直線・線分を追加して指定した x で最小値を求める](#example-li-chao-tree)
- [指定した連結成分の頂点だけを列挙する](#example-enumerable-unionfind)
- [連結判定（Union-Find）](#example-unionfind)
- [置換や行列の積の制約を追加する（非可換群）](#example-group-unionfind)
- [区間に写像を作用させて一点の値を読む（双対セグメント木）](#example-dual-segtree)
- [区間の最大・最小値更新を任意の順で取り消す](#example-retroactive-range-extreme)
- [過去の版を残して一点更新・区間積を求める](#example-persistent-segtree)
- [傾きと問い合わせ位置が単調な直線の最小値](#example-monotone-cht)
- [XOR 制約の矛盾を調べ、追加前の状態に戻す](#example-rollback-parity-unionfind)
- [区間の上限・下限を変更しながら和を求める（Segment Tree Beats）](#example-segtree-beats)
- [配列の区間内で XOR の最小値・最大値を求める（永続 Binary Trie）](#example-persistent-binary-trie)
- [区間の過半数を占める値](#example-range-majority)
- [一点更新しながら区間の過半数を占める値を求める](#example-dynamic-range-majority)
- [未知の座標に点を追加しながら区間積を求める（動的セグメント木）](#example-sparse-segtree)
- [直線・線分の集合を分岐させて最小値を求める](#example-persistent-li-chao-tree)
- [過去の連結状態から分岐して併合する](#example-persistent-unionfind)
- [差分制約を追加して巻き戻す](#example-rollback-weighted-unionfind)
- [更新のない二次元配列の矩形最小値・最大値・GCD](#example-sparse-table-2d)
- [一点を代入しながら矩形の最小値を求める](#example-segtree-2d)
- [区間内でしきい値以下の値の和を求める](#example-wavelet-matrix-sum)
- [過去の版を残して区間更新・区間コピーを行う](#example-persistent-lazy-segtree)
- [添字の一次式を区間に加えて最小値を求める](#example-range-linear-add-range-min)
- [区間ソート後の順序で一次関数を合成する](#example-sortable-segtree)
- [矩形内の点をまとめてアフィン変換し、和を求める](#example-rectangle-affine-sum)

- [代入前の値を区間ごとに列挙する](#example-interval-map)

- [同じ値をまとめて増減し順位や順位和を求める](#example-compressed-multiset)

- [同じ長さの区間を位置ごとにまとめて併合する](#example-range-parallel-unionfind)

</details>

<a name="example-fenwick-tree"></a>

## 一点加算と区間和（Fenwick 木）
```cpp
#include "data_structure/fenwick_tree.hpp"
#include <cassert>
#include <vector>

int main() {
    FenwickTree bit(std::vector<long>{2, 3, 5});
    bit.add(1, 4);  // [2, 7, 5]
    assert(bit.sum(2) == 9);
    assert(bit.sum(1, 3) == 12);
    assert(bit.get(1) == 7);
    // 各要素が非負のとき、先頭からの和が初めて 10 以上になる要素の添字
    assert(bit.lower_bound(10) == 2);
    assert(bit.lower_bound(15) == -1);
    bit.dump();  // -DLOCAL で [2 7 5] を標準エラーに出力
}
```

[ABC380 G](../tests/atcoder/abc380_g.cpp) ではシャッフル窓の外と中をまたぐ転倒数の総和は変わりません。`inversion_number` で全体の転倒数を求め、Fenwick 木で窓をずらして窓内の転倒数を集計し、その増減の期待値を足します。

<a name="example-segtree"></a>

## 一点更新と区間最小値（セグメント木）
```cpp
#include "data_structure/segtree/segtree.hpp"
#include <cassert>
#include <vector>

int main() {
    RangeMin<> seg(std::vector<long>{4, 1, 3});
    seg.set(1, 6);
    assert(seg.prod(0, 2) == 4);
    assert(seg.all_prod() == 3);
}
```

整数の `RangeMax` では、`mx.first_at_least(l, r, x)` は `[l, r)` で値が `x` 以上の最初の添字を O(log(n+1)) で返します。該当なし・空区間なら `r`、空でなく `x` が要素型の最小値以下なら `l` です。要素としきい値には標準の符号付き・符号なし整数型を混在させられます（例：`int` と `unsigned long`）。[ABC368 G](../tests/atcoder/abc368_g.cpp) では、次に乗算を試す位置を `mx.first_at_least(l, r, 2)` で探します。

<a name="example-standard-monoids"></a>

## 定番モノイドを op や e を書かずに使う

欲しい操作の型名があれば、まずそれを使います。区間和だけなら `RangeSum<>`、区間加算と区間和なら `RangeAddSum<>` です。

| やりたいこと | 型 |
|---|---|
| 一点更新・区間和 | `RangeSum<>` |
| 区間加算・区間和 | `RangeAddSum<>` |
| 区間加算・一点取得 | `DualRangeAdd<>` |
| 過去の版を残しながら一点更新・区間和 | `PersistentRangeSum<>` |
| 広い座標範囲で一点更新・区間和 | `SparseRangeSum<>` |
| 二次元の一点更新・矩形最小値／最大値／和／GCD | `RangeMin2D<>`, `RangeMax2D<>`, `RangeSum2D<>`, `RangeGcd2D<>` |

同じ集約を別のデータ構造で使いたいときは `monoid::Sum<>` や `monoid::Max<>` を渡せます。演算と空区間の値はセットなので、たとえば最大値の単位元を誤って 0 にする心配がありません。和は通常の Sparse Table ではなく、Disjoint Sparse Table に載せます。二次元セグメント木には可換な演算だけを載せます。

```cpp
#include "data_structure/monoid.hpp"
#include "data_structure/segtree/segtree.hpp"
#include "data_structure/disjoint_sparse_table.hpp"
#include "data_structure/swag.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<long> a{-7, -2, -5};
    MonoidSegTree<monoid::Max<>> seg(a);
    assert(seg.prod(0, 3) == -2);

    MonoidDisjointSparseTable<monoid::Sum<>> fixed(a);
    assert(fixed.prod(0, 3) == -14 && fixed.prod(2, 2) == 0);

    MonoidAggregateDeque<monoid::Or<int>> window;
    window.push_back(1);
    window.push_back(4);
    assert(window.prod() == 5);
}
```

独自の集約が必要なときは従来どおり `SegTree<S, op, e>` を使えます。`MonoidSegTree<M>` の `M` に `S`、`op`、`e` をまとめて渡すこともできます。

[ABC228 F](../tests/atcoder/abc228_f.cpp) は二次元累積和で小長方形の総和を求め、`MonoidAggregateDeque<monoid::Max<long>>` のスライド窓を横・縦の順に使って長方形範囲の最大値を一括計算します。

<a name="example-lazy-segtree"></a>

## 区間加算と区間和（遅延セグメント木）
`RangeAddSum<>`, `RangeUpdateSum<>`, `RangeAffineSum<>` を長さだけで構築すると各要素は 0 です。区間代入は `apply(l, r, x)` と書きます。更新を行わない作用を明示する場合は `{}` を使います。

```cpp
#include "data_structure/segtree/lazy_segtree.hpp"
#include <cassert>
#include <vector>

int main() {
    RangeAddSum<> seg(std::vector<long>{1, 2, 3});
    seg.apply(0, 2, 5);  // [6, 7, 3]
    assert(seg.prod(1, 3).sum == 10);
    RangeAddSum<> zeros(3);
    zeros.apply(0, 3, 5);
    assert(zeros.all_prod().sum == 15);
}
```

### 区間更新しながらしきい値を満たす位置を探す

`RangeAddMax`・`RangeUpdateMax` は `first_at_least(l, r, x)`（値が x 以上）、`RangeAddMin`・`RangeUpdateMin` は `first_at_most(l, r, x)`（値が x 以下）で、該当する最初の添字を返します。探索範囲は `[l, r)`、該当なし・空区間なら `r`、時間 O(log(n+1)) です。配列が整列している必要はありません。

```cpp
#include "data_structure/segtree/lazy_segtree.hpp"
#include <cassert>
#include <vector>

int main() {
    RangeAddMax<> mx(std::vector<long>{4, 1, 3, 2});
    mx.apply(1, 3, 5);  // [4, 6, 8, 2]
    assert(mx.first_at_least(0, 4, 6) == 1);
    assert(mx.first_at_least(0, 4, 9) == 4);  // 該当なし
    RangeUpdateMin<> mn(std::vector<long>{8, 6, 9, 2});
    mn.apply(0, 2, 3);  // [3, 3, 9, 2]
    assert(mn.first_at_most(1, 4, 3) == 1);
}
```

要素としきい値は標準の整数型を混在させられます。区間加算系の探索は符号付き整数の要素型のみで、要素の絶対値は従来どおり `numeric_limits<T>::max() / 4` 未満、区間代入系は要素型の全域に対応します。

[ABC389 F](../tests/atcoder/abc389_f.cpp) では初期レート順を保つので、`ratings.first_at_least(0, ratings.size(), l)` と `ratings.first_at_least(0, ratings.size(), long(r) + 1)` でレートが `[l, r]` に入る区間の両端を求め、一括で 1 を加算します。

[ABC480 G](../tests/atcoder/abc480_g.cpp) は `previous_greater_indices` で右端を伸ばすと区間の最大値・最小値が変わる開始位置をまとめ、`RangeAddMin<long>` で分割 DP の候補を区間加算・区間最小します。

[ABC256 F](../tests/atcoder/abc256_f.cpp) は2重累積和を `RangeArithmetic<mint998244353>` で管理します。元の列の一点の差分を等差数列の区間加算にすると、3重累積和は `prod_sum(0, x+1)` になります。

<a name="example-sparse-table"></a>

## 更新のない配列で区間積を求める
最小値・最大値・GCD には Sparse Table を使えます。和や関数合成のように同じ要素を二度使えない演算には Disjoint Sparse Table が使えます。どちらも構築は O(n log n)、問い合わせは O(1) です。

```cpp
#include "data_structure/sparse_table.hpp"
#include "data_structure/disjoint_sparse_table.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<long> a{12, 6, 9, 5};
    SparseMin<> mn(a);
    SparseGcd<> gcd(a);
    MonoidDisjointSparseTable<monoid::Sum<>> sum(a);
    assert(mn.prod(1, 4) == 5);
    assert(gcd.prod(0, 3) == 3);
    assert(sum.prod(1, 4) == 20 && sum.prod(2, 2) == 0);
}
```

<a name="example-fenwick-tree-2d"></a>

## 一点を更新しながら矩形和を求める
どちらも `sum(x1, y1, x2, y2)` は `[x1, x2) × [y1, y2)` の和です。格子では x が行、y が列です。座標圧縮版では更新する点だけを事前登録し、矩形の境界は自由に指定できます。

```cpp
#include "data_structure/fenwick_tree_2d.hpp"
#include "data_structure/compressed_fenwick_tree_2d.hpp"
#include <cassert>

int main() {
    FenwickTree2D grid(3, 4);
    grid.add(0, 1, 5);
    grid.set(2, 3, 7);
    assert(grid.sum(0, 1, 3, 4) == 12);

    CompressedFenwickTree2D<> points({{-5, 2}, {4'000'000'000L, 3}});
    points.add(-5, 2, 8);
    points.set(4'000'000'000L, 3, 9);
    assert(points.sum(-10, 0, 100, 4) == 8);
}
```

<a name="example-range-add-sum-2d"></a>

## 盤面の矩形を加算しながら矩形和を求める
[RangeAddSum2D](../data_structure/range_add_sum_2d.hpp) は密な盤面で、矩形内の全マスの加算と矩形和を交互に行います。全マスを 0 から始めるなら `RangeAddSum2D grid(h, w);`、長方形の二次元配列があるなら `RangeAddSum2D<long> grid(a);` と書けます。配列からは二次元差分を行・列の順に集計するので、幅が正なら構築は O(hw) です。引数は行・列の順で、どちらも半開矩形 `[r1, r2) × [c1, c2)` です。

```cpp
#include "data_structure/range_add_sum_2d.hpp"
#include <cassert>

int main() {
    RangeAddSum2D grid(3, 4);  // 3 行 4 列（既定型 long）
    grid.add_rect(1, 1, 3, 4, 5);   // 6 マスに +5
    grid.add_rect(2, 0, 3, 2, -2);  // 2 マスに -2
    assert(grid.sum(0, 0, 3, 4) == 26);
    assert(grid.sum(2, 1, 3, 3) == 8);
}
```

[洛谷 P4514](https://www.luogu.com.cn/problem/P4514) はこの操作を直接使う問題です。1 始まり・両端を含む矩形 `(a, b), (c, d)` は `grid.add_rect(a - 1, b - 1, c, d, delta)`、`grid.sum(a - 1, b - 1, c, d)` とします。 この問題は答えが符号付き 32 bit に収まるため、`RangeAddSum2D<int>` ならデータ本体を約 64 MiB に抑えられます。

構築・空間 O(HW+1)、更新・問い合わせ O(log(H+2) log(W+2))。空矩形への更新は無視し、和は 0 です。データ本体は各マスに 4 係数分必要で、2048 × 2048 の `long` なら約 128 MiB。実際には他の領域も使うため、128 MiB 制限ではこのサイズの `long` は使えません。広い疎な座標には向きません。

整数型は問い合わせた矩形の和が表現範囲に収まれば、中間和・差分係数のオーバーフローを気にせず使えます（内部は符号なし剰余演算）。小さい整数型の係数も最低 `unsigned int` の幅です。ModInt などは型本来の加減乗算を行い、途中の計算もその型に収まる必要があります。`dump()` で表示するには各マスの値が表現範囲に収まることも必要です。

<a name="example-fenwick-tree-2d-prefix-search"></a>

## 片方の座標を絞って累積和の境界を探す
`CompressedFenwickTree2D::prefix_search(y1, y2, pred)` は、`y ∈ [y1, y2)` の登録点だけを座標 `(x, y)` の辞書順で見て、累積値が初めて条件を満たさなくなる点を O(log² n) で探します。`pred(T{})` は真で、条件は途中で偽から真に戻らないようにします。見つからなければ `found == false` で、`prefix` は対象の全体和です。 端点に `__int128_t` を使えるので、`long` の最大値と同じ y の点も含められます。

```cpp
#include "data_structure/compressed_fenwick_tree_2d.hpp"
#include <cassert>

int main() {
    CompressedFenwickTree2D<> points({{2, 1}, {2, 3}, {5, 0}});
    points.add(2, 1, 7);
    points.add(2, 3, 8);
    points.add(5, 0, 9);

    // y = 0 の点を除き、合計が初めて 10 以上になる点を探す。
    auto b = points.prefix_search(1, 4, [](long sum) { return sum < 10; });
    assert(b.found && b.point.first == 2 && b.point.second == 3 && b.prefix == 7);
}
```

[ABC467 G](../tests/atcoder/abc467_g.cpp) は `(-値, 添字)` に合計と個数を持たせます。添字区間を固定し、大きい値から足して目標に届く直前の個数に 1 を足せば、必要な最少個数を求められます。

<a name="example-distinct-top-k"></a>

## 色や種類が異なる上位 K 件を持つ
`monoid::DistinctTopK<K>` は、キーごとに最大のスコアを 1 件だけ残し、その中の上位 K 件を固定長配列で持ちます。得点が同じならキーの昇順です。空を単位元として区間集約にも使えます。 候補の追加は O(K)、2 つの集約の結合は O(K²) です。

```cpp
#include "data_structure/distinct_top_k.hpp"
#include <cassert>

int main() {
    using Top = monoid::DistinctTopK<2>;
    Top a, b;
    a.add(1, 30);
    a.add(2, 10);
    b.add(1, 20);
    b.add(3, 15);
    auto best = Top::op(a, b);
    assert(best.size() == 2 && best[0].first == 1 && best[1].first == 3);
}
```

候補から F 種類を除外して上位 R 件が欲しい場合は、全体で上位 F + R 種類を残せば足ります。[ABC447 G](../tests/atcoder/abc447_g.cpp) は 2 種類を除いて上位 2 件、[ABC345 E](../tests/atcoder/abc345_e.cpp) は直前と異なる色の最大値を求める例です。

[ABC445 E](../tests/atcoder/abc445_e.cpp) は素因数分解した指数を添字ごとに上位2件にして、各要素を除いた LCM を求めます。最大指数が同点なら、除外しても最大指数は下がりません。

<a name="example-concat-dag"></a>

## 連結した列を展開せずに指定位置を読む
`ConcatDag<T>` は、1要素の列と既存の列どうしの連結を ID で管理します。連結後も元の列は残ります。設定した上限で長さを打ち切り、`get(id, pos)` はその範囲内の 0 始まりの位置を読みます。

```cpp
#include "data_structure/concat_dag.hpp"
#include <cassert>

int main() {
    ConcatDag<int> dag(100);
    int a = dag.singleton(3), b = dag.singleton(7);
    int ab = dag.concat(a, b);
    int abab = dag.concat(ab, ab);
    assert(dag.length(abab) == 4 && dag.get(abab, 3) == 7);
}
```

[ABC417 G](../tests/atcoder/abc417_g.cpp) では、最大 10^18 の位置を読むだけなので、その位置より後ろの要素を実際に作る必要はありません。

<a name="example-compressed-multiset"></a>

## 同じ値をまとめて増減し順位や順位和を求める
`CompressedMultiset` には使う値の候補を先に渡します。初期状態は空で、`add(x, delta)` で登録済みの値の個数をまとめて増減できます。各値の個数は非負、総個数は `long` の範囲です。`kth(k)` は小さい方から 0 始まり、`sum_largest(k)` と `sum_smallest(k)` はちょうど k 個の和を `__int128_t` で返します。

```cpp
#include "data_structure/compressed_multiset.hpp"
#include <cassert>

int main() {
    CompressedMultiset values({1, 5});
    values.add(5, 2000000000);
    values.add(1, 3);
    assert(values.kth(3) == 5 && values.sum_largest(4) == 20);
}
```

更新・順位検索・順位和は、異なる候補値の数を U として O(log(U+2)) です。候補値を先に登録できない場合は `KSmallestSum` を使えます。[ABC287 G](../tests/atcoder/abc287_g.cpp) ではカードを1枚ずつ持たずに種類ごとの枚数を更新します。

<a name="example-k-smallest-sum"></a>

## 多重集合の小さい方・大きい方から k 個の和を求める
`erase(x)` は 1 個だけ削除します。[ABC306 E](../tests/atcoder/abc306_e.cpp) のように点数を更新するときは `replace(old_value, new_value)` で 1 個だけ置き換えられます。元の値がなければ変更せず `false` を返します。要素数が k 未満なら `sum()` は全要素の和です。

```cpp
#include "data_structure/k_smallest_sum.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{4, 1, 1, 8};
    KSmallestSum small(2, a);
    KLargestSum large(2, a);
    assert(small.sum() == 2 && large.sum() == 12);
    small.erase(1);
    assert(small.sum() == 5);
    small.set_k(1);
    assert(small.sum() == 1);
}
```

[ABC314 G](../tests/atcoder/abc314_g.cpp) では無効化する攻撃の種類数を必要なときだけ増やし、`set_k` を使います。

<a name="example-gap-components"></a>

## 一直線上の点を近さでグループ分けする
`GapComponents` は最初に座標候補をすべて登録し、空集合から始めます。`insert(x)` と `erase(x)` で点を増減させ、`component(x, k)` は隣り合う点の距離が `k` 以下でつながる成分の最小座標、最大座標、点数を返します。`x` は集合に含まれる点です。`k` は問い合わせごとに変えられます。[ABC356 F の使用例](../tests/atcoder/abc356_f.cpp)もあります。

```cpp
#include "data_structure/gap_components.hpp"
#include <cassert>

int main() {
    GapComponents points({3, 7, 10});
    points.insert(3);
    points.insert(10);
    assert(points.component(3, 5).size == 1);
    points.insert(7);
    auto [left, right, size] = points.component(3, 5);
    assert(left == 3 && right == 10 && size == 3);
    assert(points.component(3, 3).size == 1);
}
```

<a name="example-binary-trie"></a>

## 整数の多重集合で XOR を最小化する
`BinaryTrie<B>` は B ビットの非負整数を扱います。既定は 63 ビットです。`min_xor(x)` と `max_xor(x)` は XOR を取った結果を返し、空なら `-1` です。
`count_less(upper)` は今の要素のうち upper 未満の個数、`count_less(upper, x)` は今の各要素 y との XOR が `(y ^ x) < upper` になる個数を返します。重複する要素もそれぞれ数え、問い合わせで集合や一括 XOR の状態は変わりません。x は B ビット以内、upper は long 全域で、upper が 0 以下なら 0、全ての値より大きければ size() を返します。

```cpp
#include "data_structure/binary_trie.hpp"
#include <cassert>

int main() {
    BinaryTrie<30> trie;
    trie.insert(3);
    trie.insert(6);
    trie.insert(6);
    assert(trie.min_xor(7) == 1);
    assert(trie.count_less(3, 7) == 2); // XOR 後は 4, 1, 1。3 未満は 2 個。
    assert(trie.count_less(3) == 0);    // 元の要素は 3, 6, 6 のまま。
    trie.xor_all(2);  // 現在の要素は 1, 4, 4
    assert(trie.count_less(3, 5) == 2); // 一括 XOR 適用後の要素に、検索時だけさらに 5 を XOR。
    trie.erase(4);
    assert(trie.count(4) == 1 && trie.kth_smallest(0) == 1);
}
```

[ABC451 G](../tests/atcoder/abc451_g.cpp) は閉路の XOR 基底で頂点ごとの値を正規化し、`count_less(long(k) + 1, z)` で XOR が k 以下の頂点ペアを数えます。
[CF 817E](../tests/codeforces/cf817e.cpp) は `count_less(l, p)` で XOR が l 未満になる現在の戦士の個数を直接求めます。

<a name="example-li-chao-tree"></a>

## 直線・線分を追加して指定した x で最小値を求める
問い合わせる x を最初に登録します。未登録の座標や、直線・線分が 1 本も通らない座標への `query` は `{false, 0}` を返します。

```cpp
#include "data_structure/li_chao_tree.hpp"
#include <cassert>

int main() {
    LiChaoTree lines({-1, 0, 2, 3});
    lines.add_line(2, 1);            // y = 2x + 1
    lines.add_segment(0, 3, -1, 4);  // [0, 3) だけ y = -x + 4
    auto [ok, y] = lines.query(2);
    assert(ok && y == 2);
    assert(lines.query(3).second == 7);
}
```

<a name="example-range-parallel-unionfind"></a>

## 同じ長さの区間を位置ごとにまとめて併合する
`RangeParallelUnionFind(n)` の `merge(a, b, len)` は `[a, a+len)` と `[b, b+len)` の同じオフセットにある要素をすべて併合し、減った成分数を返します。重なる区間や長さ 0 も扱えます。`merge_with` では個々の併合成功時に、残った根・吸収された根の順でコールバックを呼びます。構築・空間は O(n log(n+1))、q 回の区間併合は通知を除いて合計 O((n log(n+1)+q) α(n)) です。

```cpp
#include "data_structure/unionfind/range_parallel_unionfind.hpp"
#include <cassert>

int main() {
    RangeParallelUnionFind uf(6);
    assert(uf.merge(0, 3, 3) == 3 && uf.same(1, 4));
}
```

[ABC349 G](../tests/atcoder/abc349_g.cpp) は、逆順のコピーを用意して回文の左右を同じ向きの区間に直します。

<a name="example-unionfind"></a>

## 連結判定（Union-Find）

辺リストがあるときは `UnionFind uf(n, edges);`、隣接リストがあるときは `UnionFind uf(g);` で初期辺を併合できます。有向辺を渡した場合も向きに関係なく両端を結びます。[ABC266 F](../tests/atcoder/abc266_f.cpp) では `UnionFind uf(n, lowlink(g).bridges);` で橋だけを結びます。

```cpp
#include "data_structure/unionfind/unionfind.hpp"
#include <cassert>

int main() {
    UnionFind uf(4);
    uf.merge(0, 2);
    uf.merge(2, 3);
    assert(uf.same(0, 3));
    assert(uf.size(0) == 3);
    assert(uf.count() == 2);
}
```

黒頂点数など、連結成分の代表に情報を持たせる場合は `merge_with(u, v, f)` を使います。併合に成功した直後だけ `f(残る根, 吸収された元の根)` を呼ぶので、同じ成分をつなぎ直しても二重に集計しません。単に連結を管理する場合は、従来どおり `merge` で十分です。

```cpp
#include "data_structure/unionfind/unionfind.hpp"
#include <cassert>
#include <vector>

int main() {
    UnionFind uf(3);
    std::vector<int> black{1, 0, 1};
    auto combine = [&](int root, int old_root) { black[root] += black[old_root]; };
    uf.merge_with(0, 2, combine);
    uf.merge_with(2, 0, combine);  // 同じ成分なので combine は呼ばれない
    assert(black[uf.leader(2)] == 2);
}
```

実戦例：[ABC420 E のコード](../tests/atcoder/abc420_e.cpp)。

[ABC470 F](../tests/atcoder/abc470_f.cpp) は `groups()` で交換可能な連結成分を列挙し、各成分の文字数から多重集合の並べ方を `multinomial` で数えます。

<a name="example-enumerable-unionfind"></a>

## 指定した連結成分の頂点だけを列挙する
`EnumerableUnionFind(n)` は通常の Union-Find と同じように頂点を併合でき、`members(v)` で頂点 `v` を含む成分の全頂点を取得できます。列挙は成分の大きさを k として O(k) です。順序は保証せず、返した配列は次の併合でも変わりません。

[第10回PAST H の使用例](../tests/atcoder/past202203_h.cpp)では、辺が追加されるたびに併合し、問い合わせのたびに指定された成分だけを列挙して昇順に並べます。最後に全成分をまとめて取り出すなら `UnionFind::groups()`、成分に属する頂点の個数や値の和だけなら `size(v)` や `merge_with` で足ります。

<a name="example-group-unionfind"></a>

## 置換や行列の積の制約を追加する（非可換群）
`merge(u, v, w)` は `a[v] = a[u] * w` と矛盾しないときに限り制約を受理します。既に同じ成分でも矛盾しなければ `true` です。`same(u, v)` のとき、`diff(u, v)` は `a[u]⁻¹ * a[v]` を返します。群演算が O(1) なら各操作は償却 O(α(n)) です。

```cpp
#include "data_structure/unionfind/group_unionfind.hpp"
#include <array>
#include <cassert>

using Perm = std::array<int, 3>;
Perm mul(Perm p, Perm q) { return {p[q[0]], p[q[1]], p[q[2]]}; }
Perm id() { return {0, 1, 2}; }
Perm inv(Perm p) {
    Perm q;
    for (int i = 0; i < 3; ++i) q[p[i]] = i;
    return q;
}

int main() {
    GroupUnionFind<Perm, mul, id, inv> uf(3);
    Perm p{1, 0, 2}, q{0, 2, 1};
    uf.merge(0, 1, p);
    uf.merge(1, 2, q);
    assert(uf.diff(0, 2) == mul(p, q));
    assert(!uf.merge(0, 2, mul(q, p))); // 順序を逆にすると矛盾
}
```

<a name="example-dual-segtree"></a>

## 区間に写像を作用させて一点の値を読む（双対セグメント木）
区間の集約が不要なら、`LazySegTree` と違って値同士の演算を定義せずに使えます。`composition(f, g)` の順序は「先に g、後に f」です。`apply`・`set`・`get` は O(log(n+2)) です。

```cpp
#include "data_structure/segtree/dual_segtree.hpp"
#include <cassert>

struct Affine { long a, b; };
long mapping(Affine f, long x) { return f.a * x + f.b; }
Affine composition(Affine f, Affine g) { return {f.a * g.a, f.a * g.b + f.b}; }
Affine id() { return {1, 0}; }

int main() {
    DualSegTree<long, Affine, mapping, composition, id> a(4, 1);
    a.apply(0, 4, {2, 3});  // [5, 5, 5, 5]
    a.apply(1, 3, {3, 1});  // [5, 16, 16, 5]
    a.set(2, 0);
    assert(a.get(1) == 16 && a.get(2) == 0 && a.get(3) == 5);
}
```

<a name="example-retroactive-range-extreme"></a>

## 区間の最大・最小値更新を任意の順で取り消す
`RetroactiveRangeExtreme` は、初期値と各点を覆う有効な更新値から最大値を返します。`add(l, r, x)` が返す ID を `erase(id)` に渡すと、その更新だけ取り消せます。`std::greater<T>` を指定すれば最小値です。[ABC342 G の使用例](../tests/atcoder/abc342_g.cpp)では、質問番号から更新 ID を引いて取り消します。

```cpp
#include "data_structure/segtree/retroactive_range_extreme.hpp"
#include <cassert>

int main() {
    RetroactiveRangeExtreme tree(4, 0L);
    int first = tree.add(0, 3, 5L);
    tree.add(1, 4, 8L);
    assert(tree.get(0) == 5 && tree.get(1) == 8);
    tree.erase(first);  // 後から加えた 8 は残る
    assert(tree.get(0) == 0 && tree.get(1) == 8);
}
```

<a name="example-persistent-segtree"></a>

## 過去の版を残して一点更新・区間積を求める
初期版は 0 です。`set(v, p, x)` は版 `v` の位置 `p` を `x` にした新しい版番号を返します。どの版からでも分岐でき、更新は償却 O(log(n+2))、区間積は O(log(n+2)) です。長さだけ指定した場合は全要素が単位元で、更新するまで節点を展開しません。

```cpp
#include "data_structure/segtree/persistent_segtree.hpp"
#include <cassert>
#include <vector>

int main() {
    PersistentRangeSum<> a(std::vector<long>{2, 3, 5});
    int v1 = a.set(0, 1, 7);  // [2, 7, 5]
    int v2 = a.set(0, 2, 0);  // [2, 3, 0]
    assert(a.all_prod(0) == 10);
    assert(a.prod(v1, 1, 3) == 12);
    assert(a.prod(v2, 1, 3) == 3);
}
```

<a name="example-monotone-cht"></a>

## 傾きと問い合わせ位置が単調な直線の最小値
傾きが大きい順に直線を追加し、`x` が小さい順に問い合わせるなら、`MonotoneCHT` はどちらも償却 O(1) です。等しい傾き・同じ位置への問い合わせも可能です。`LiChaoTree` と違い、座標の事前登録は不要です。空のときは `{false, 0}`、直線があるときの最小値は `__int128_t` で返します。

```cpp
#include "data_structure/monotone_cht.hpp"
#include <cassert>

int main() {
    MonotoneCHT cht;
    cht.add_line(3, -1);  // 3x - 1
    cht.add_line(1, 2);   // x + 2
    auto [ok, y] = cht.query(1);
    assert(ok && y == 2);
    cht.add_line(-1, 7);  // -x + 7
    assert(cht.query(2).second == 4);
    assert(cht.query(5).second == 2);
}
```

<a name="example-rollback-parity-unionfind"></a>

## XOR 制約の矛盾を調べ、追加前の状態に戻す
`merge(u, v, w)` は 2 頂点の色が同じなら `w = 0`、異なるなら `w = 1` という制約を追加します。矛盾した制約も履歴に残ります。全辺に 1 を指定すると二部グラフ判定に使えます。`parity(u, v)` は未連結またはその成分に矛盾があるとき `-1` です。

```cpp
#include "data_structure/unionfind/rollback_parity_unionfind.hpp"
#include <cassert>

int main() {
    RollbackParityUnionFind uf(4);
    uf.merge(0, 1, 1);
    uf.merge(1, 2, 1);
    int t = uf.snapshot();
    assert(uf.parity(0, 2) == 0);
    uf.merge(2, 0, 1);  // 三角形ができる
    assert(!uf.consistent() && uf.consistent(3));
    uf.rollback(t);
    assert(uf.consistent() && uf.parity(0, 2) == 0);
}
```

<a name="example-segtree-beats"></a>

## 区間の上限・下限を変更しながら和を求める（Segment Tree Beats）
`chmin(l, r, x)` は各要素を `x` 以下に、`chmax(l, r, x)` は `x` 以上にします。加算後の各要素は `long` に収めてください。区間和は `__int128_t` で返します。更新は償却 O(log²(n+2))、区間和の取得は O(log(n+2)) です。

```cpp
#include "data_structure/segtree/segtree_beats.hpp"
#include <cassert>

int main() {
    SegTreeBeats t({6, -2, 1, 8});
    t.chmin(0, 4, 5);  // [5, -2, 1, 5]
    t.chmax(1, 3, 0);  // [5, 0, 1, 5]
    t.add(2, 4, 2);    // [5, 0, 3, 7]
    assert(t.sum(1, 4) == 10 && t.all_prod() == 15);
}
```

<a name="example-persistent-binary-trie"></a>

## 配列の区間内で XOR の最小値・最大値を求める（永続 Binary Trie）
版 0 を空とし、版 i に配列の先頭 i 個を入れると、版 r から版 l を引いた多重集合が区間 `[l, r)` に対応します。過去の版から分岐する場合、**全ての値について版 l の個数が版 r 以下**のときだけ差を取れます。値とマスクは非負の B ビット整数（1 ≤ B ≤ 63）です。挿入は償却 O(B)、検索は O(B) で、空の検索や範囲外の順位は `-1` を返します。

```cpp
#include "data_structure/persistent_binary_trie.hpp"
#include <cassert>
#include <vector>

int main() {
    PersistentBinaryTrie<4> t;
    for (long x : std::vector<long>{7, 2, 5, 2})
        t.insert(t.versions() - 1, x);
    // [1, 4) の 2, 5, 2 と 3 の XOR は 1, 6, 1
    assert(t.min_xor(1, 4, 3) == 1);
    assert(t.max_xor(1, 4, 3) == 6);
    assert(t.kth_smallest(1, 4, 1) == 2);  // マスク省略時は元の値。順位は 0 始まり
    assert(t.count(1, 4, 2) == 2);
}
```

[ABC218 G](../tests/atcoder/abc218_g.cpp) は根から各頂点までの値を永続 Binary Trie の版にし、親の版を変更せず子へ分岐します。葉で経路の中央値を求めて木のゲームを解きます。

<a name="example-range-majority"></a>

## 区間の過半数を占める値
`RangeMajority(a)` を構築すると、`query(l, r)` は `[l, r)` の長さの半分**より多く**現れる値の、区間内で最初の添字を返します。ちょうど半分では足りません。該当なし・空区間は `-1` です。値は `<` で比較し、構築 O(n log(n+2))、問い合わせ O(log(n+2))、空間 O(n) です。更新はできません。

```cpp
#include "data_structure/range_majority.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{8, 3, 8, 8, 1};
    RangeMajority rm(a);
    int i = rm.query(1, 4);
    assert(i == 2 && a[i] == 8);
    assert(rm.query(1, 5) == -1);  // 8 は 4 個中 2 個
    assert(rm.query(3, 3) == -1);
}
```

<a name="example-dynamic-range-majority"></a>

## 一点更新しながら区間の過半数を占める値を求める
`set(p, x)` で位置 `p` を上書きします。更新後の値を事前に登録する必要はありません。[静的版](#example-range-majority)と同じく、`query(l, r)` は `[l, r)` の半分より多く現れる値の**区間内で最初の添字**を返します。空区間・該当なしは `-1` です。値は `get(i)` で取得できます。

値はデフォルト構築・コピーが可能で、`<` で比較できるものとします。構築 O(n log(n+2))、更新は償却 O(log(n+2))、問い合わせ O(log(n+2))、空間 O(n) です。

```cpp
#include "data_structure/dynamic_range_majority.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{8, 3, 8, 8, 1};
    DynamicRangeMajority rm(a);
    assert(rm.query(1, 5) == -1);  // 8 は 4 個中 2 個
    rm.set(4, 8);
    int i = rm.query(1, 5);
    assert(i == 2 && rm.get(i) == 8);
    rm.set(2, 3);
    assert(rm.query(1, 5) == -1);
}
```

<a name="example-sparse-segtree"></a>

## 未知の座標に点を追加しながら区間積を求める（動的セグメント木）
入力を先読みして座標圧縮できないときに使えます。初期値は `e()` で、`prod(l, r)` は半開区間を座標の小さい順に畳み込みます。既定は `long` 全域で、右端に `__int128_t(LONG_MAX) + 1` も指定できます。幅 W に対して更新は償却 O(log(W+2))、取得は O(log(W+2))。更新した異なる座標ごとに 1 節点しか使いません。

```cpp
#include "data_structure/segtree/sparse_segtree.hpp"
#include <cassert>

int main() {
    SparseRangeSum<> t;
    t.set(1'000'000'000'000L, 7);
    t.set(-5, 3);
    t.set(-5, t.get(-5) + 1);
    assert(t.prod(-5, 1'000'000'000'000L) == 4);
    assert(t.all_prod() == 11);
}
```

<a name="example-persistent-li-chao-tree"></a>

## 直線・線分の集合を分岐させて最小値を求める
`PersistentLiChaoTree` は座標を先に登録し、空の版 0 から任意の版に直線や線分を追加できます。未登録の座標や有効な直線がない場合、`query` は `{false, 0}` を返します。座標数を n として、直線追加は償却 O(log(n+2))、半開区間への線分追加は償却 O(log²(n+2))、最小値の取得は O(log(n+2)) です。係数と座標は `long`、最小値は `__int128_t` です。

```cpp
#include "data_structure/persistent_li_chao_tree.hpp"
#include <cassert>

int main() {
    PersistentLiChaoTree tree({0, 1, 2});
    int a = tree.add_line(0, 2, 3);            // y = 2x + 3
    int b = tree.add_segment(a, 0, 2, 0, -1);  // [0, 2) だけ y = -1 を追加
    int c = tree.add_line(a, -1, 3);           // a に戻って y = -x + 3 を追加
    assert(tree.query(b, 1).second == -1 && tree.query(b, 2).second == 7);
    auto [ok, y] = tree.query(c, 1);
    assert(ok && y == 2);
}
```

<a name="example-persistent-unionfind"></a>

## 過去の連結状態から分岐して併合する
`PersistentUnionFind` は版 0 から始まり、`merge(v, a, b)` で好きな版を元に新しい版を作れます。既に連結でも新しい版番号が返ります。過去の状態の参照だけでなく、そこから別の辺を追加したいときに使います。構築は O(1)、併合は償却 O(log²(n+2))、連結判定・代表元・成分サイズの取得は O(log²(n+2))、成分数の取得は O(1) です。

```cpp
#include "data_structure/unionfind/persistent_unionfind.hpp"
#include <cassert>

int main() {
    PersistentUnionFind uf(4);
    int a = uf.merge(0, 0, 1);
    int b = uf.merge(a, 1, 2);
    int c = uf.merge(a, 2, 3);  // b ではなく a から分岐
    assert(uf.same(b, 0, 2) && !uf.same(c, 0, 2));
    assert(uf.size(b, 1) == 3 && uf.count(c) == 2);
}
```

<a name="example-rollback-weighted-unionfind"></a>

## 差分制約を追加して巻き戻す
`merge(u, v, w)` で `x[v] - x[u] = w` を追加します。矛盾した制約も履歴に残り、`rollback(t)` で履歴の長さを `t` に戻せます。未連結か、成分内に矛盾があるときは `diff` の第 1 要素が偽です。差は符号付き 128 bit で返します。

```cpp
#include "data_structure/unionfind/rollback_weighted_unionfind.hpp"
#include <cassert>

int main() {
    RollbackWeightedUnionFind uf(3);
    uf.merge(0, 1, 5);
    uf.merge(1, 2, -2);
    int t = uf.snapshot();
    uf.merge(0, 2, 4);
    assert(!uf.consistent() && !uf.diff(0, 2).first);
    uf.rollback(t);
    auto [ok, d] = uf.diff(0, 2);
    assert(ok && d == 3);
}
```

<a name="example-sparse-table-2d"></a>

## 更新のない二次元配列の矩形最小値・最大値・GCD
`prod(r1, c1, r2, c2)` は `[r1, r2) × [c1, c2)` の値を O(1) で返します。空矩形は単位元です。GCD には非負整数を渡します。表の領域は 1000 行 1000 列・`int` 型で 1 個あたり約 308 MiB になるので、メモリ制限に注意してください。

```cpp
#include "data_structure/sparse_table_2d.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> a{{3, 8, 6}, {5, 4, 2}};
    SparseMin2D<int> mn(a);
    SparseMax2D<int> mx(a);
    SparseGcd2D<int> gcd(a);
    assert(mn.prod(0, 1, 2, 3) == 2);
    assert(mx.all_prod() == 8);
    assert(gcd.prod(0, 1, 2, 2) == 4);
    assert(gcd.prod(0, 1, 0, 3) == 0);
}
```

<a name="example-segtree-2d"></a>

## 一点を代入しながら矩形の最小値を求める

[SegTree2D](../data_structure/segtree/segtree_2d.hpp) は、二次元配列を一点ずつ更新し、半開矩形 `[r1, r2) × [c1, c2)` の最小値・最大値・GCD などを求めます。演算は結合的かつ可換で、単位元が必要です。正の行列サイズ H, W に対し構築・空間は O(HW)、更新と矩形の問い合わせは O(log(H+1) log(W+1))。1000 × 1000 の `int` なら、木の要素は約 15.3 MiB です。足し算だけなら二次元 Fenwick 木、更新がなく最小値の問い合わせを速くしたいなら二次元 Sparse Table も使えます。

```cpp
#include "data_structure/segtree/segtree_2d.hpp"
#include <cassert>
#include <vector>

int main() {
    RangeMin2D<int> tree(std::vector<std::vector<int>>{{3, 8, 6}, {5, 4, 2}});
    assert(tree.prod(0, 1, 2, 3) == 2);
    tree.set(1, 2, 9);
    assert(tree.prod(0, 1, 2, 3) == 4);
}
```

<a name="example-wavelet-matrix-sum"></a>

## 区間内でしきい値以下の値の和を求める
`sum_less(l, r, x)` は `[l, r)` の各値が x 未満、`sum_less_eq(l, r, x)` は x 以下の要素の重み和を返します。個数と和を同時に使うなら、`count_sum_less(l, r, x)` / `count_sum_less_eq(l, r, x)` が一度の走査で `{個数, 重み和}` を返します。重複も数え、空区間ならどちらも 0。整数の上限でも x+1 に直す必要はありません。計算量は O(log(σ+2))（σ は異なる値の数）です。

値と別の重みを指定して構築した場合、和は**重みの和**です。`WaveletMatrix<T, void>` では和を取得できません。

[ABC339 G の全体コード](../tests/atcoder/abc339_g.cpp)では、直前の答えで次の入力を復号してから問い合わせます。

```cpp
#include "data_structure/wavelet_matrix.hpp"
#include <cassert>
#include <vector>

int main() {
    WaveletMatrix<long> wm(std::vector<long>{2, 2, 7, 10, 3});
    assert(wm.sum_less(0, 5, 3) == 4);    // 3 未満。
    assert(wm.sum_less_eq(0, 5, 2) == 4); // 2 以下。同じ値も二つとも数える。
    assert(wm.sum_less_eq(2, 2, 100) == 0);
    auto [count, sum] = wm.count_sum_less_eq(0, 5, 7);
    assert(count == 4 && sum == 14);
}
```

[ABC324 G](../tests/atcoder/abc324_g.cpp) では逆順列に Wavelet Matrix を作ります。もとの位置と値の範囲を個別に持つと、値での分割も、左から指定個数での分割も同じ構造で処理できます。

[ABC337 G](../tests/atcoder/abc337_g.cpp) では重軽分解で部分木を連続区間にし、頂点番号が指定値未満の頂点数を求めます。

[ABC379 F](../tests/atcoder/abc379_f.cpp) は単調スタックで直前の高いビルの位置を列に変換し、`WaveletMatrix<int, void>::count_less_eq(r + 1, n, l)` で遮られないビルの個数を数えます。

[ABC438 G](../tests/atcoder/abc438_g.cpp) は周期列の相手の添字を関数グラフのサイクルに並べ、`count_sum_less` でしきい値未満の値の和と個数を同時に取り、min の総和を求めます。

[Static Range Sum with Upper Bound](../tests/library_checker/static_range_sum_with_upper_bound.cpp) は `count_sum_less_eq` で個数・重み和を1回で求めます。

[ABC233 Ex](../tests/atcoder/abc233_h.cpp) はマンハッタン距離のひし形を座標変換で軸平行矩形にし、横座標で整列した点の縦座標を `WaveletMatrix` の区間頻度で数えることで、k 番目の距離を二分探索します。

<a name="example-persistent-lazy-segtree"></a>

## 過去の版を残して区間更新・区間コピーを行う
`RangeAffineSum<>` など、普段使う `LazySegTree` の型を指定します。初期版は 0 です。`copy_range(v, s, l, r)` は版 `v` の区間 `[l, r)` だけを版 `s` の同じ区間で置き換えます。`apply` と `copy_range` はどちらも新しい版番号を返し、元の版は変わりません。構築は O(n+1)、更新・コピーは償却 O(log(n+2))、区間積は O(log(n+2)) です。

```cpp
#include "data_structure/segtree/persistent_lazy_segtree.hpp"
#include <cassert>
#include <vector>

int main() {
    PersistentLazySegTree<RangeAffineSum<>> seg(std::vector<long>{1, 2, 3, 4});
    int a = seg.apply(0, 0, 4, {2, 1});  // x を 2x+1 に変換: [3, 5, 7, 9]
    int b = seg.copy_range(a, 0, 1, 3);  // 中央だけ初期版に戻す: [3, 2, 3, 9]
    assert(seg.prod(a, 1, 3).sum == 12);
    assert(seg.all_prod(b).sum == 17);
    assert(seg.all_prod(0).sum == 10);
}
```

<a name="example-range-linear-add-range-min"></a>

## 添字の一次式を区間に加えて最小値を求める
`apply(l, r, b, c)` は各 `i` に `b*i+c` を足します。`i` は区間の左端からではなく配列全体での添字です。
更新後の各値は `long` に収まる必要があります。空区間の最小値は `long` の最大値です。

```cpp
#include "data_structure/range_linear_add_range_min.hpp"
#include <cassert>

int main() {
    RangeLinearAddRangeMin a({3, 1, 4, 1, 5});
    a.apply(1, 4, -2, 3);  // [3, 2, 3, -2, 5]
    assert(a.prod(0, 3) == 2);
    assert(a.prod(1, 5) == -2);
    assert(a.get(2) == 3);
}
```

<a name="example-sortable-segtree"></a>

## 区間ソート後の順序で一次関数を合成する
`{キー, 値}` を並べ、`sort(l, r)` はキーの昇順、`sort(l, r, true)` は降順に区間を並べ替えます。
`set(i, key, value)` の位置は並べ替え後の添字です。キーは負でも構いませんが、各時点で列内に重複がないようにします。
`prod(l, r)` は現在の左から右へ値を合成します。空区間なら恒等写像です。

```cpp
#include "data_structure/segtree/applied_segtree.hpp"
#include "data_structure/segtree/sortable_segtree.hpp"
#include <cassert>

int main() {
    using F = applied_seg::Affine<>;
    SortableSegTree<F::S, F::op, F::e> seg({{2, {2, 1}}, {1, {3, 4}}});
    assert(seg.all_prod().eval(2) == 19);  // 2 → 5 → 19
    seg.sort(0, 2);
    assert(seg.prod(0, 2).eval(2) == 21);  // 2 → 10 → 21
    seg.set(0, -1, {1, 5});               // 先頭を x+5 に変更
    seg.sort(0, 2, true);
    assert(seg.get(0).first == 2);
    assert(seg.all_prod().eval(2) == 10);  // 2 → 5 → 10
}
```

<a name="example-rectangle-affine-sum"></a>

## 矩形内の点をまとめてアフィン変換し、和を求める
`RectangleAffineSum<T, Coord>` は遅延伝播付き k-d 木です。座標を先に登録し、初期値がある先頭の点だけを有効にします。同じ座標の点も入力順の添字で別々に扱います。`set(i, w)` は未追加ならその時点で追加し、追加済みなら重みを上書きします。

```cpp
#include "data_structure/rectangle_affine_sum.hpp"
#include <cassert>

int main() {
    RectangleAffineSum<> tree({{1, 2}, {4, 2}, {1, 2}}, {3, 7});
    tree.apply(1, 2, 4, 5, 2, 1);  // [1,4) × [2,5) 内の重みを 2 倍して 1 を足す
    assert(tree.get(0) == 7 && tree.get(1) == 7);
    tree.set(2, 5);  // 過去の変換は受けない
    assert(tree.sum(1, 2, 4, 5) == 12);
}
```

登録点数を n とすると、構築は平均 O(n log(n+1))、一点の代入・取得は O(log(n+1))、矩形の更新・和は O(√n + 1)、空間は O(n) です。矩形の境界は未登録でも構いません。重みと座標の既定型はともに `long` です。

<a name="example-interval-map"></a>

## 代入前の値を区間ごとに列挙する

[IntervalMap](../data_structure/interval_map.hpp) は、値が同じ隣接区間を結合して持ちます。`assign(l, r, value, report)` では代入と同時に、上書きされる古い値を `report(l, r, old_value)` で区間ごとに受け取れます。[ABC255 Ex のコード](../tests/atcoder/abc255_h.cpp)では、木の本数が最大 10¹⁸ でも、前回の収穫日が同じ区間だけを管理します。区間に含まれる座標数ではなく、重なる区間の個数に応じて処理時間が増えます。

<a name="example-compressed-segtree-2d"></a>

## 疎な点集合を一点ずつ代入し、矩形の最大値を求める

[CompressedSegTree2D](../data_structure/segtree/compressed_segtree_2d.hpp) は、更新する座標だけを最初に登録する二次元セグ木です。座標が広くても、登録点数を N として構築・メモリは O(N log(N+1))、一点代入と矩形集約は O(log²(N+1)) です。初期値と空の矩形の結果は単位元で、演算は結合的かつ可換である必要があります。密な配列なら [SegTree2D](#example-segtree-2d) を使います。

```cpp
#include "data_structure/segtree/compressed_segtree_2d.hpp"
#include <algorithm>
#include <cassert>
#include <limits>

long op(long a, long b) { return std::max(a, b); }
long e() { return std::numeric_limits<long>::lowest(); }

int main() {
    CompressedSegTree2D<long, op, e> tree({{-8, 7}, {1000000000, 7}});
    tree.set(-8, 7, 4);
    tree.set(1000000000, 7, 9);
    assert(tree.prod(-10, 0, 1000000001, 8) == 9);
    tree.set(1000000000, 7, 2);
    assert(tree.prod(-10, 0, 1000000001, 8) == 4);
}
```

矩形の引数は `prod(x1, y1, x2, y2)` で、範囲は `[x1, x2) × [y1, y2)` です。点の座標は `long`、矩形の境界は `__int128_t` なので、`__int128_t(LONG_MAX) + 1` も右端に指定できます。[ABC266 Ex の使用例](../tests/atcoder/abc266_h.cpp)では、到達可能な過去の状態を座標変換で矩形にまとめ、その最大値で DP を進めます。

<a name="example-merge-history-tree"></a>

## Union-Find の併合履歴から木を作る

[MergeHistoryTree](../data_structure/unionfind/merge_history_tree.hpp) は、異なる成分を併合するたびに新しい親を作り、元の2成分をその子にします。元の頂点 `[0, n)` が葉、併合は `n` 以降の頂点です。併合できたときは新しい頂点番号、すでに同じ成分なら `-1` を返します。連結でなければ森になり、`roots()` で各成分の根を取得できます。

```cpp
#include "data_structure/unionfind/merge_history_tree.hpp"
#include <cassert>

int main() {
    MergeHistoryTree tree(4);
    int first = tree.merge(0, 1, 8);
    int second = tree.merge(1, 2, 5);
    assert(tree.parent(first) == second && tree.size(second) == 3);
    assert(tree.root(3) == 3 && tree.weight(first) == 8);
    assert(tree.merge(0, 2) == -1);
}
```

併合・成分の根の取得は償却 O(α(n))、構築と空間は O(n)。親の番号は子より大きいので、番号を逆順に走査するだけで各根から子に値を渡せます。[ABC314 F の使用例](../tests/atcoder/abc314_f.cpp)は、各併合で得られる勝利数の期待値をこの順で配ります。辺を重み順に渡すと Kruskal 再構築木として使えます。`Tree(tree.parents())` の LCA を取ると、異なる元の頂点が初めて同じ成分になった併合を取得できます。
