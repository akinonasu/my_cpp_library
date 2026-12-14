# 競技プログラミング用 C++23 ライブラリ

各例を `main.cpp` にコピーし、リポジトリのルートで `g++ -std=c++23 -O2 -I. main.cpp -o main` でビルドできます。入力は不要です。添字は 0 始まり、区間は半開区間 `[l, r)` です。

[Library Checker の検証結果と提出用ソース](tests/library_checker/README.md)と、[ABC の問題での使用例](tests/atcoder/README.md)も公開しています。

## フォルダ構成

用途別のサブフォルダは大分類の直下にだけ作ります。ヘッダは下の使用例にあるパスで読み込んでください。以前のパスを使っている場合は、対応するサブフォルダのパスに変更してください。

| 大分類 | サブフォルダ |
|---|---|
| [algorithm](algorithm/) | [doubling](algorithm/doubling/), [dp](algorithm/dp/), [interval](algorithm/interval/), [range_query](algorithm/range_query/), [rectangle_sum](algorithm/rectangle_sum/), [sequence](algorithm/sequence/), [set](algorithm/set/) |
| [data_structure](data_structure/) | [binary_trie](data_structure/binary_trie/), [convex_hull_trick](data_structure/convex_hull_trick/), [fenwick_tree](data_structure/fenwick_tree/), [interval](data_structure/interval/), [lazy_segtree](data_structure/lazy_segtree/), [map](data_structure/map/), [ordered_set](data_structure/ordered_set/), [range_query](data_structure/range_query/), [segtree](data_structure/segtree/), [sequence](data_structure/sequence/), [sparse_table](data_structure/sparse_table/), [unionfind](data_structure/unionfind/) |
| [geometry](geometry/) | [circle](geometry/circle/), [convex](geometry/convex/), [distance](geometry/distance/), [polygon](geometry/polygon/), [sweep](geometry/sweep/) |
| [graph](graph/) | [connectivity](graph/connectivity/), [constraints](graph/constraints/), [dag](graph/dag/), [flow](graph/flow/), [matching](graph/matching/), [shortest_path](graph/shortest_path/), [spanning_tree](graph/spanning_tree/), [structure](graph/structure/), [traversal](graph/traversal/), [tree](graph/tree/) |
| [grid_graph](grid_graph/) | [core](grid_graph/core/), [rectangle](grid_graph/rectangle/), [search](grid_graph/search/) |
| [heuristic](heuristic/) | [examples](heuristic/examples/) |
| [math](math/) | [combinatorics](math/combinatorics/), [convolution](math/convolution/), [integer](math/integer/), [linear_algebra](math/linear_algebra/), [modular](math/modular/), [polynomial](math/polynomial/), [power](math/power/), [prime](math/prime/) |
| [string](string/) | [matching](string/matching/), [palindrome](string/palindrome/), [periodicity](string/periodicity/), [sequence](string/sequence/), [suffix](string/suffix/) |
| [utility](utility/) | [diagnostics](utility/diagnostics/), [io](utility/io/) |

テストは `tests/<大分類>/` にあり、`bash tests/run_added_library_tests.sh` でまとめて実行できます。 [GitHub Actions](https://github.com/akinonasu/my_cpp_library/actions/workflows/cpp-regression.yml) では main への PR と main の更新時に、GCC 15.2／C++23 で同じ回帰テスト、Library Checker 用ソースのコンパイル、ABC 使用例の入出力確認を行います。外部ジャッジへの自動提出は行いません。個別に実行する例: `g++ -std=c++23 -O2 -I. tests/math/formal_power_series_test.cpp -o check && ./check`

## 配列と集合

| やりたいこと | ヘッダ | 主な型 |
|---|---|---|
| 一点加算・区間和・累積和の境界探索 | [fenwick_tree.hpp](data_structure/fenwick_tree/fenwick_tree.hpp) | `FenwickTree` |
| 二次元の一点加算・矩形和 | [fenwick_tree_2d.hpp](data_structure/fenwick_tree/fenwick_tree_2d.hpp) | `FenwickTree2D` |
| 大きい座標の点集合で矩形和 | [compressed_fenwick_tree_2d.hpp](data_structure/fenwick_tree/compressed_fenwick_tree_2d.hpp) | `CompressedFenwickTree2D` |
| 静的な区間最小値・最大値・GCD | [sparse_table.hpp](data_structure/sparse_table/sparse_table.hpp) | `SparseMin`, `SparseMax`, `SparseGcd` |
| 静的な列で結合的な演算の区間積 | [disjoint_sparse_table.hpp](data_structure/sparse_table/disjoint_sparse_table.hpp) | `DisjointSparseTable` |
| 一点更新・区間積・境界探索 | [segtree.hpp](data_structure/segtree/segtree.hpp) | `SegTree`, `RangeMin`, `RangeSum` |
| 最小値の位置・最大部分列和・関数合成・括弧列 | [applied_segtree.hpp](data_structure/segtree/applied_segtree.hpp) | `RangeArgMin`, `RangeMaxSubarraySum`, `RangeAffine`, `RangeBracket` |
| 区間更新・区間積 | [lazy_segtree.hpp](data_structure/lazy_segtree/lazy_segtree.hpp) | `LazySegTree`, `RangeAddSum`, `RangeUpdateSum`, `RangeAffineSum` |
| 等差数列の加算 | [arithmetic.hpp](data_structure/lazy_segtree/arithmetic.hpp) | `RangeArithmetic` |
| 添字で重み付けした区間和 | [index_sum.hpp](data_structure/lazy_segtree/index_sum.hpp) | `RangeIndexSum` |
| 2 列の区間内積 | [inner_product.hpp](data_structure/lazy_segtree/inner_product.hpp) | `RangeInnerProduct` |
| 挿入・削除・区間反転・区間積 | [lazy_reversible_treap.hpp](data_structure/sequence/lazy_reversible_treap.hpp) | `LazyReversibleTreap` |
| 両端から追加・削除しながら総積 | [swag.hpp](data_structure/sequence/swag.hpp) | `AggregateDeque` |
| 区間内の順位・頻度・重み和 | [wavelet_matrix.hpp](data_structure/range_query/wavelet_matrix.hpp) | `WaveletMatrix` |
| 順位を取得できる集合・多重集合 | [ordered_set.hpp](data_structure/ordered_set/ordered_set.hpp) | `OrderedSet`, `OrderedMultiset` |
| 座標の追加・削除と近接成分 | [gap_components.hpp](data_structure/ordered_set/gap_components.hpp) | `GapComponents` |
| 小さい方・大きい方から k 個の和 | [k_smallest_sum.hpp](data_structure/ordered_set/k_smallest_sum.hpp) | `KSmallestSum`, `KLargestSum` |
| 整数の多重集合・一括 XOR・最小 XOR | [binary_trie.hpp](data_structure/binary_trie/binary_trie.hpp) | `BinaryTrie` |
| 直線・線分の追加と最小値 | [li_chao_tree.hpp](data_structure/convex_hull_trick/li_chao_tree.hpp) | `LiChaoTree` |
| 区間の挿入・削除・mex | [interval_set.hpp](data_structure/interval/interval_set.hpp) | `IntervalSet` |
| 区間の被覆長・重なり | [interval_overlap.hpp](data_structure/interval/interval_overlap.hpp) | `IntervalOverlap` |
| キー順に走査できる連想配列 | [fast_ordered_map.hpp](data_structure/map/fast_ordered_map.hpp) | `FastOrderedMap` |
| ハッシュ表 | [fast_unordered_map.hpp](data_structure/map/fast_unordered_map.hpp) | `FastUnorderedMap` |
| 集合の併合・連結判定・巻き戻し | [unionfind.hpp](data_structure/unionfind/unionfind.hpp) | `UnionFind`, `WeightedUnionFind`, `UndoUnionFind`, `PartiallyPersistentUnionFind` |
| 区間更新・一点取得 | [dual_segtree.hpp](data_structure/segtree/dual_segtree.hpp) | `DualSegTree` |
| 区間 chmax/chmin・個別取り消し・一点取得 | [retroactive_range_extreme.hpp](data_structure/segtree/retroactive_range_extreme.hpp) | `RetroactiveRangeExtreme` |
| 世代を残した一点更新・区間積 | [persistent_segtree.hpp](data_structure/segtree/persistent_segtree.hpp) | `PersistentSegTree` |
| 単調な傾き・質問で直線の最小値 | [monotone_cht.hpp](data_structure/convex_hull_trick/monotone_cht.hpp) | `MonotoneCHT` |
| XOR制約、矛盾判定、巻き戻し | [rollback_parity_unionfind.hpp](data_structure/unionfind/rollback_parity_unionfind.hpp) | `RollbackParityUnionFind` |
| 区間の上下限・加算・総和 | [segtree_beats.hpp](data_structure/segtree/segtree_beats.hpp) | `SegTreeBeats` |
| 永続多重集合と版の差のXOR最小・最大 | [persistent_binary_trie.hpp](data_structure/binary_trie/persistent_binary_trie.hpp) | `PersistentBinaryTrie` |
| 区間の厳密な過半数要素 | [range_majority.hpp](data_structure/range_query/range_majority.hpp) | `RangeMajority` |
| 大きな座標範囲での疎な一点更新・区間積 | [sparse_segtree.hpp](data_structure/segtree/sparse_segtree.hpp) | `SparseSegTree` |
| 版ごとの直線・線分追加と最小値 | [persistent_li_chao_tree.hpp](data_structure/convex_hull_trick/persistent_li_chao_tree.hpp) | `PersistentLiChaoTree` |
| 過去の連結状態から分岐して併合 | [persistent_unionfind.hpp](data_structure/unionfind/persistent_unionfind.hpp) | `PersistentUnionFind` |
| 差分制約・矛盾判定・巻き戻し | [rollback_weighted_unionfind.hpp](data_structure/unionfind/rollback_weighted_unionfind.hpp) | `RollbackWeightedUnionFind` |
| 静的な二次元配列の矩形最小値・最大値・GCD | [sparse_table_2d.hpp](data_structure/sparse_table/sparse_table_2d.hpp) | `SparseMin2D, SparseMax2D, SparseGcd2D` |

### 一点加算と区間和（Fenwick 木）

```cpp
#include "data_structure/fenwick_tree/fenwick_tree.hpp"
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

### 一点更新と区間最小値（セグメント木）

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

### 区間加算と区間和（遅延セグメント木）

`RangeAddSum<>`, `RangeUpdateSum<>`, `RangeAffineSum<>` を長さだけで構築すると各要素は 0 です。区間代入は `apply(l, r, x)` と書きます。更新を行わない作用を明示する場合は `{}` を使います。

```cpp
#include "data_structure/lazy_segtree/lazy_segtree.hpp"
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

### 更新のない配列で区間積を求める

最小値・最大値・GCD には Sparse Table を使えます。和や関数合成のように同じ要素を二度使えない演算には Disjoint Sparse Table が使えます。どちらも構築は O(n log n)、問い合わせは O(1) です。

```cpp
#include "data_structure/sparse_table/sparse_table.hpp"
#include "data_structure/sparse_table/disjoint_sparse_table.hpp"
#include <cassert>
#include <functional>
#include <vector>

int main() {
    std::vector<long> a{12, 6, 9, 5};
    SparseMin<> mn(a);
    SparseGcd<> gcd(a);
    DisjointSparseTable<long, std::plus<long>{}, [] { return 0L; }> sum(a);
    assert(mn.prod(1, 4) == 5);
    assert(gcd.prod(0, 3) == 3);
    assert(sum.prod(1, 4) == 20 && sum.prod(2, 2) == 0);
}
```

### 一点を更新しながら矩形和を求める

どちらも `sum(x1, y1, x2, y2)` は `[x1, x2) × [y1, y2)` の和です。格子では x が行、y が列です。座標圧縮版では更新する点だけを事前登録し、矩形の境界は自由に指定できます。

```cpp
#include "data_structure/fenwick_tree/fenwick_tree_2d.hpp"
#include "data_structure/fenwick_tree/compressed_fenwick_tree_2d.hpp"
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

### 多重集合の小さい方・大きい方から k 個の和を求める

`erase(x)` は 1 個だけ削除します。要素数が k 未満なら `sum()` は全要素の和です。

```cpp
#include "data_structure/ordered_set/k_smallest_sum.hpp"
#include <cassert>
#include <initializer_list>

int main() {
    KSmallestSum small(2);
    KLargestSum large(2);
    for (long x : {4, 1, 1, 8}) {
        small.insert(x);
        large.insert(x);
    }
    assert(small.sum() == 2 && large.sum() == 12);
    small.erase(1);
    assert(small.sum() == 5);
    small.set_k(1);
    assert(small.sum() == 1);
}
```

### 一直線上の点を近さでグループ分けする

`GapComponents` は最初に座標候補をすべて登録し、空集合から始めます。`insert(x)` と `erase(x)` で点を増減させ、`component(x, k)` は隣り合う点の距離が `k` 以下でつながる成分の最小座標、最大座標、点数を返します。`x` は集合に含まれる点です。`k` は問い合わせごとに変えられます。[ABC356 F の使用例](tests/atcoder/abc356_f.cpp)もあります。

```cpp
#include "data_structure/ordered_set/gap_components.hpp"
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

### 整数の多重集合で XOR を最小化する

`BinaryTrie<B>` は B ビットの非負整数を扱います。既定は 63 ビットです。`min_xor(x)` と `max_xor(x)` は XOR を取った結果を返し、空なら `-1` です。

```cpp
#include "data_structure/binary_trie/binary_trie.hpp"
#include <cassert>

int main() {
    BinaryTrie<30> trie;
    trie.insert(3);
    trie.insert(6);
    trie.insert(6);
    assert(trie.min_xor(7) == 1);
    trie.xor_all(2);  // 現在の要素は 1, 4, 4
    trie.erase(4);
    assert(trie.count(4) == 1 && trie.kth_smallest(0) == 1);
}
```

### 直線・線分を追加して指定した x で最小値を求める

問い合わせる x を最初に登録します。未登録の座標や、直線・線分が 1 本も通らない座標への `query` は `{false, 0}` を返します。

```cpp
#include "data_structure/convex_hull_trick/li_chao_tree.hpp"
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

### 連結判定（Union-Find）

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

### 区間に写像を作用させて一点の値を読む（双対セグメント木）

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

### 区間の最大・最小値更新を任意の順で取り消す

`RetroactiveRangeExtreme` は、初期値と各点を覆う有効な更新値から最大値を返します。`add(l, r, x)` が返す ID を `erase(id)` に渡すと、その更新だけ取り消せます。`std::greater<T>` を指定すれば最小値です。[ABC342 G の使用例](tests/atcoder/abc342_g.cpp)では、質問番号から更新 ID を引いて取り消します。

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

### 過去の版を残して一点更新・区間積を求める

初期版は 0 です。`set(v, p, x)` は版 `v` の位置 `p` を `x` にした新しい版番号を返します。どの版からでも分岐でき、更新は償却 O(log(n+2))、区間積は O(log(n+2)) です。長さだけ指定した場合は全要素が単位元で、更新するまで節点を展開しません。

```cpp
#include "data_structure/segtree/persistent_segtree.hpp"
#include <cassert>
#include <functional>
#include <vector>

int main() {
    PersistentSegTree<long, std::plus<long>{}, [] { return 0L; }> a(std::vector<long>{2, 3, 5});
    int v1 = a.set(0, 1, 7);  // [2, 7, 5]
    int v2 = a.set(0, 2, 0);  // [2, 3, 0]
    assert(a.all_prod(0) == 10);
    assert(a.prod(v1, 1, 3) == 12);
    assert(a.prod(v2, 1, 3) == 3);
}
```

### 傾きと問い合わせ位置が単調な直線の最小値

傾きが大きい順に直線を追加し、`x` が小さい順に問い合わせるなら、`MonotoneCHT` はどちらも償却 O(1) です。等しい傾き・同じ位置への問い合わせも可能です。`LiChaoTree` と違い、座標の事前登録は不要です。空のときは `{false, 0}`、直線があるときの最小値は `__int128_t` で返します。

```cpp
#include "data_structure/convex_hull_trick/monotone_cht.hpp"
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

### XOR 制約の矛盾を調べ、追加前の状態に戻す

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

### 区間の上限・下限を変更しながら和を求める（Segment Tree Beats）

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

### 配列の区間内で XOR の最小値・最大値を求める（永続 Binary Trie）

版 0 を空とし、版 i に配列の先頭 i 個を入れると、版 r から版 l を引いた多重集合が区間 `[l, r)` に対応します。過去の版から分岐する場合、**全ての値について版 l の個数が版 r 以下**のときだけ差を取れます。値とマスクは非負の B ビット整数（1 ≤ B ≤ 63）です。挿入は償却 O(B)、検索は O(B) で、空の検索や範囲外の順位は `-1` を返します。

```cpp
#include "data_structure/binary_trie/persistent_binary_trie.hpp"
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

### 区間の過半数を占める値

`RangeMajority(a)` を構築すると、`query(l, r)` は `[l, r)` の長さの半分**より多く**現れる値の、区間内で最初の添字を返します。ちょうど半分では足りません。該当なし・空区間は `-1` です。値は `<` で比較し、構築 O(n log(n+2))、問い合わせ O(log(n+2))、空間 O(n) です。更新はできません。

```cpp
#include "data_structure/range_query/range_majority.hpp"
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

### 未知の座標に点を追加しながら区間積を求める（動的セグメント木）

入力を先読みして座標圧縮できないときに使えます。初期値は `e()` で、`prod(l, r)` は半開区間を座標の小さい順に畳み込みます。既定は `long` 全域で、右端に `__int128_t(LONG_MAX) + 1` も指定できます。幅 W に対して更新は償却 O(log(W+2))、取得は O(log(W+2))。更新した異なる座標ごとに 1 節点しか使いません。

```cpp
#include "data_structure/segtree/sparse_segtree.hpp"
#include <cassert>

int main() {
    SparseSegTree<long, [](long a, long b) { return a + b; }, [] { return 0L; }> t;
    t.set(1'000'000'000'000L, 7);
    t.set(-5, 3);
    t.set(-5, t.get(-5) + 1);
    assert(t.prod(-5, 1'000'000'000'000L) == 4);
    assert(t.all_prod() == 11);
}
```

### 直線・線分の集合を分岐させて最小値を求める

`PersistentLiChaoTree` は座標を先に登録し、空の版 0 から任意の版に直線や線分を追加できます。未登録の座標や有効な直線がない場合、`query` は `{false, 0}` を返します。座標数を n として、直線追加は償却 O(log(n+2))、半開区間への線分追加は償却 O(log²(n+2))、最小値の取得は O(log(n+2)) です。係数と座標は `long`、最小値は `__int128_t` です。

```cpp
#include "data_structure/convex_hull_trick/persistent_li_chao_tree.hpp"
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

### 過去の連結状態から分岐して併合する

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

### 差分制約を追加して巻き戻す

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

### 更新のない二次元配列の矩形最小値・最大値・GCD

`prod(r1, c1, r2, c2)` は `[r1, r2) × [c1, c2)` の値を O(1) で返します。空矩形は単位元です。GCD には非負整数を渡します。表の領域は 1000 行 1000 列・`int` 型で 1 個あたり約 308 MiB になるので、メモリ制限に注意してください。

```cpp
#include "data_structure/sparse_table/sparse_table_2d.hpp"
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

## グラフと木

頂点番号は `int`、辺の重みは `long` です。重みなしの隣接リストには行き先を、重み付きには `{行き先, 重み}` を入れます。無向辺は両方向に記録します。[utility/io/input.hpp](utility/io/input.hpp) の `read_graph(n, m)` と `read_weighted_graph(n, m)` は 1 始まりの入力をこの形式に変換します。有向グラフなら第 3 引数を `true` にします。

| やりたいこと | ヘッダ | 主な関数・型 |
|---|---|---|
| 重みなし・重み 0/1 の最短路 | [bfs.hpp](graph/shortest_path/bfs.hpp) | `bfs`, `zero_one_bfs`, `bfs_path`, `zero_one_bfs_path` |
| 非負重みの最短路 | [dijkstra.hpp](graph/shortest_path/dijkstra.hpp) | `dijkstra`, `Dijkstra` |
| 非負重みの短いウォークを最大 K 本列挙 | [k_shortest_walk.hpp](graph/shortest_path/k_shortest_walk.hpp) | `k_shortest_walk` |
| 負辺があるときの最短路・負閉路の影響範囲 | [bellman_ford.hpp](graph/shortest_path/bellman_ford.hpp) | `bellman_ford` |
| 全点対最短路・辺の追加 | [warshall_floyd.hpp](graph/shortest_path/warshall_floyd.hpp) | `DynamicFloydWarshall` |
| 無向グラフの連結成分 | [connected_components.hpp](graph/connectivity/connected_components.hpp) | `connected_components`, `connected_component_ids` |
| 辺の追加・削除を含む連結性の一括処理 | [offline_dynamic_connectivity.hpp](graph/connectivity/offline_dynamic_connectivity.hpp) | `OfflineDynamicConnectivity` |
| 橋・関節点・二重辺連結成分 | [lowlink.hpp](graph/connectivity/lowlink.hpp) | `lowlink` |
| 強連結成分と縮約グラフ | [scc.hpp](graph/connectivity/scc.hpp) | `StronglyConnectedComponents` |
| DAG の処理順・辞書順最小の処理順 | [topological_sort.hpp](graph/dag/topological_sort.hpp) | `topological_sort` |
| 閉路の復元 | [cycle_detection.hpp](graph/traversal/cycle_detection.hpp) | `CycleDetector` |
| 最小全域木・最小全域森 | [minimum_spanning_tree.hpp](graph/spanning_tree/minimum_spanning_tree.hpp) | `minimum_spanning_tree`, `minimum_spanning_forest` |
| 少数の指定頂点を最小コストで結ぶ | [minimum_steiner_tree.hpp](graph/spanning_tree/minimum_steiner_tree.hpp) | `minimum_steiner_tree`, `MinimumSteinerTree` |
| 最大流・最小カット | [max_flow.hpp](graph/flow/max_flow.hpp) | `MaxFlow` |
| 最小費用流（負費用辺にも対応） | [min_cost_flow.hpp](graph/flow/min_cost_flow.hpp) | `MinCostFlow` |
| 二部グラフの判定・彩色 | [bipartite_coloring.hpp](graph/constraints/bipartite_coloring.hpp) | `bipartite_coloring` |
| 二部グラフの最大マッチング | [bipartite_matching.hpp](graph/matching/bipartite_matching.hpp) | `bipartite_matching` |
| 無向グラフの形状判定 | [graph_type.hpp](graph/structure/graph_type.hpp) | `UndirectedGraphClassifier` |
| 各頂点から出る辺が 1 本のグラフ | [functional_graph.hpp](graph/structure/functional_graph.hpp) | `FunctionalGraph` |
| 一般グラフの同型判定 | [graph_isomorphism.hpp](graph/structure/graph_isomorphism.hpp) | `graph_isomorphism` |
| 木・森の同型判定 | [tree_isomorphism.hpp](graph/tree/tree_isomorphism.hpp) | `tree_isomorphism`, `forest_isomorphism` |
| 親配列から祖先・LCA・経路を取得 | [parent_tree.hpp](graph/tree/parent_tree.hpp) | `Tree` |
| 木のパスを区間に分解 | [heavy_light_decomposition.hpp](graph/tree/heavy_light_decomposition.hpp) | `HeavyLightDecomposition` |
| 木の直径 | [tree_diameter.hpp](graph/tree/tree_diameter.hpp) | `tree_diameter` |
| 木 DP・全方位木 DP | [tree_dp.hpp](graph/tree/tree_dp.hpp) | `tree_dp`, `rerooting` |
| 木の重心分解 | [centroid_decomposition.hpp](graph/tree/centroid_decomposition.hpp) | `centroid_decomposition` |
| 指定頂点と必要なLCAを結ぶ補助木 | [virtual_tree.hpp](graph/tree/virtual_tree.hpp) | `virtual_tree` |
| 二重頂点連結成分とブロックカット森 | [block_cut_forest.hpp](graph/connectivity/block_cut_forest.hpp) | `block_cut_forest` |
| 全ての辺を一度ずつ通る道 | [eulerian_trail.hpp](graph/traversal/eulerian_trail.hpp) | `eulerian_trail` |
| 一般グラフの最大マッチング | [general_matching.hpp](graph/matching/general_matching.hpp) | `general_matching` |
| 2-SATの充足判定・割り当て | [two_sat.hpp](graph/constraints/two_sat.hpp) | `TwoSat` |
| 配列のカルテジアン木 | [cartesian_tree.hpp](graph/tree/cartesian_tree.hpp) | `cartesian_tree` |
| トポロジカル順序の個数 | [count_topological_orders.hpp](graph/dag/count_topological_orders.hpp) | `count_topological_orders` |
| 有向グラフの直接支配点 | [dominator_tree.hpp](graph/structure/dominator_tree.hpp) | `dominator_tree` |
| 辺の追加・削除を含む二部グラフ判定 | [offline_dynamic_bipartiteness.hpp](graph/connectivity/offline_dynamic_bipartiteness.hpp) | `OfflineDynamicBipartiteness` |
| 最大独立集合の復元 | [maximum_independent_set.hpp](graph/constraints/maximum_independent_set.hpp) | `maximum_independent_set` |
| 有向最小全域木の費用 | [minimum_arborescence.hpp](graph/spanning_tree/minimum_arborescence.hpp) | `minimum_arborescence` |
| 長方形の割当問題の最小費用と復元 | [hungarian.hpp](graph/matching/hungarian.hpp) | `hungarian` |
| 希望順から左側に最適な安定マッチング | [stable_matching.hpp](graph/matching/stable_matching.hpp) | `stable_matching` |
| 最小全域森への各辺の採用可否・必須性 | [classify_msf_edges.hpp](graph/spanning_tree/classify_msf_edges.hpp) | `classify_msf_edges` |
| 重み付き DAG の最長路と復元 | [dag_longest_paths.hpp](graph/dag/dag_longest_paths.hpp) | `dag_longest_paths` |
| DAG の頂点を最少本数のパスに分割 | [dag_path_cover.hpp](graph/dag/dag_path_cover.hpp) | `dag_path_cover` |
| 辺の追加・削除と頂点加算を含む連結成分の総和 | [offline_dynamic_component_sum.hpp](graph/connectivity/offline_dynamic_component_sum.hpp) | `OfflineDynamicComponentSum` |
| 辺を張り替えられる木のパス集約 | [link_cut_tree.hpp](graph/tree/link_cut_tree.hpp) | `LinkCutTree` |
| 木の距離区間の重み和・距離区間加算 | [tree_distance_range.hpp](graph/tree/tree_distance_range.hpp) | `TreeDistanceRangeSum`, `TreeDistanceRangeAdd` |

### 最も近い始点からの距離と経路の復元

`bfs`, `zero_one_bfs`, `dijkstra` には始点を 1 つでも複数でも渡せます。到達不能の距離は `-1`、経路は空です。整数の Dijkstra では型の最大値を既定の `inf` として予約するため、有限の最短距離はそれ未満にします。旧 `DIJKSTRA_INF` を参照していた箇所では `Dijkstra<>::default_inf()` を使います。

```cpp
#include "graph/shortest_path/bfs.hpp"
#include "graph/shortest_path/dijkstra.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1}, {2}, {}, {2}};
    assert((bfs(g, {0, 3}) == std::vector{0, 1, 1, 0}));
    assert((bfs_path(g, 0, 2) == std::vector{0, 1, 2}));

    std::vector<std::vector<std::pair<int, long>>> w{{{1, 0}, {2, 1}}, {{2, 0}}, {}};
    assert(zero_one_bfs(w, 0)[2] == 0);
    w[1][0].second = 5;
    Dijkstra d(w);
    d.build(0);
    assert(d.get_dist(2) == 1);
    assert((d.restore_path(2) == std::vector{0, 2}));
}
```

### 短いウォークの長さを列挙する

`k_shortest_walk(g, s, t, k)` は非負重みの有向グラフで、短い順に最大 `k` 本の長さを返します。頂点や辺の再訪を許し、同じ長さでも別のウォークならそれぞれ数えます。始点と終点が同じなら空のウォークを含み、本数が足りなくても `-1` は補いません。[Eppstein の方法](https://ics.uci.edu/~eppstein/pubs/p-kpath.html)に基づき、最短路を外れる辺を永続ヒープで管理します。

```cpp
#include "graph/shortest_path/k_shortest_walk.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    std::vector<std::vector<std::pair<int, long>>> g{
        {{1, 2}, {1, 2}}, {{1, 3}}
    };
    assert((k_shortest_walk(g, 0, 1, 5) == std::vector<long>{2, 2, 5, 5, 8}));
}
```

### 負閉路の影響と到達不能を区別する

```cpp
#include "graph/shortest_path/bellman_ford.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    std::vector<std::vector<std::pair<int, long>>> g{
        {{1, 2}, {3, -1}}, {{1, -1}, {2, 1}}, {}, {}, {}
    };
    auto a = bellman_ford(g, 0);
    assert(a.negative[2]);                      // 1 の負閉路を経由できる
    assert((a.get_dist(3) == std::pair{true, -1L}));  // 有限の距離が -1
    assert(!a.reachable[4]);
}
```

### 全点対最短路を辺の追加後に更新する

```cpp
#include "graph/shortest_path/warshall_floyd.hpp"
#include <cassert>

int main() {
    DynamicFloydWarshall fw(3);
    fw.add_edge(0, 1, 4);        // 既定は無向辺
    fw.build();
    fw.update(1, 2, -1, true);   // 有向辺 1 → 2 を追加
    assert(!fw.has_negative_cycle());
    assert((fw[0, 2] == 3));
    assert(!fw.is_reachable(2, 0));
}
```

### 橋と関節点を求める

```cpp
#include "graph/connectivity/connected_components.hpp"
#include "graph/connectivity/lowlink.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1, 1}, {0, 0, 2}, {1}, {}};
    assert(connected_components(g).size() == 2);
    auto a = lowlink(g);
    assert(a.bridges.size() == 1);  // 1 と 2 の間だけが橋
    assert(a.articulation_points == std::vector{1});
    assert(a.component[0] == a.component[1] && a.component[1] != a.component[2]);
}
```

### 閉路を強連結成分にまとめて処理順を求める

```cpp
#include "graph/connectivity/scc.hpp"
#include "graph/dag/topological_sort.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1}, {0, 2}, {}};
    assert(!topological_sort(g).first);
    StronglyConnectedComponents s(g);
    assert(s[0] == s[1] && s[1] < s[2]);  // 成分 ID 自体がトポロジカル順
    auto [ok, order] = topological_sort(s.build_dag(), true);  // 辞書順最小
    assert(ok && (order == std::vector{0, 1}));
    s.add_edge(2, 0);
    assert(s.size() == 1);  // 辺の追加後は自動で再計算
}
```

### 最小全域木のコストと採用した辺を求める

```cpp
#include "graph/spanning_tree/minimum_spanning_tree.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    std::vector<std::vector<std::pair<int, long>>> g{
        {{1, 4}, {2, 2}}, {{0, 4}, {2, -1}}, {{0, 2}, {1, -1}}
    };
    auto [ok, cost] = minimum_spanning_tree(g);
    assert(ok && cost == 1);
    g.emplace_back();  // 孤立点を追加
    assert(!minimum_spanning_tree(g).first);
    auto forest = minimum_spanning_forest(g);
    assert(forest.components == 2 && forest.cost == 1 && forest.edges.size() == 2);
}
```

### 指定頂点だけを最小コストで結ぶ

`minimum_steiner_tree(n, edges, terminals)` は、非負重みの無向グラフで指定頂点をすべて連結する部分木を求めます。指定されていない頂点も使えます。辺は `{u, v, cost}` を 1 回ずつ渡します。戻り値の `cost` は最小コスト、`edge_ids` は入力順の 0 始まりの辺番号です。指定頂点を結べないときは `{-1, {}}`、異なる指定頂点が 0〜1 個なら `{0, {}}` を返します。端子集合の部分集合 DP なので、指定頂点が少ない場合に向きます。

```cpp
#include "graph/spanning_tree/minimum_steiner_tree.hpp"
#include <cassert>
#include <tuple>
#include <vector>

int main() {
    const std::vector<std::tuple<int, int, long>> edges{
        {0, 3, 1}, {1, 3, 1}, {2, 3, 1}, {0, 1, 2}, {1, 2, 2}, {2, 0, 2}
    };
    auto tree = minimum_steiner_tree(4, edges, {0, 1, 2});
    assert(tree.cost == 3);
    assert(tree.edge_ids.size() == 3);  // 端子ではない頂点 3 を経由
}
```

### 最大流を求めて最小カットを復元する

`flow(s, t, limit)` はその呼び出しで追加した流量を返します。最大流まで流した後、`min_cut(s)` が真の頂点が最小カットの始点側です。

```cpp
#include "graph/flow/max_flow.hpp"
#include <cassert>

int main() {
    MaxFlow f(3);
    int id = f.add_edge(0, 1, 5);
    f.add_edge(1, 2, 4);
    f.add_edge(0, 2, 7);
    long first = f.flow(0, 2, 3);
    long rest = f.flow(0, 2);
    assert(first + rest == 11 && f.get_edge(id).flow == 4);
    auto side = f.min_cut(0);
    assert(side[0] && side[1] && !side[2]);
}
```

### 二部グラフから重複のない組を最大限選ぶ

左側・右側の頂点はそれぞれ 0 から番号を付けます。左側から右側への隣接リストと右側の頂点数を渡すと、`{左, 右}` の組が左の昇順で返ります。

```cpp
#include "graph/matching/bipartite_matching.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{0, 1}, {0}, {1, 2}};
    auto pairs = bipartite_matching(g, 3);
    assert(pairs.size() == 3 && pairs[0].second == 1);
}
```

### グラフの同型判定と頂点の対応

小規模なグラフ向けで、最悪計算時間は O(n! × n² + m) です。有向辺は始点に 1 回、無向辺は両端に 1 回ずつ記録します。自己ループや多重辺の本数も区別します。

```cpp
#include "graph/structure/graph_isomorphism.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1, 1}, {2}, {}};  // 0 → 1 が 2 本、1 → 2 が 1 本
    std::vector<std::vector<int>> h{{}, {2, 2}, {0}};
    auto [ok, p] = graph_isomorphism(g, h);
    assert(ok && p[0] == 1 && p[1] == 2 && p[2] == 0);

    h[1].pop_back();
    assert(!is_isomorphic(g, h));  // 判定だけが必要な場合
}
```

### 根付き木・根なし木・森の同型判定と部分木の分類

重みなし無向木・森を時間 O(n log(n+1))、追加空間 O(n) で比較します。同型なら `p[v]` が `g` の頂点 `v` に対応する `h` の頂点です。

```cpp
#include "graph/tree/tree_isomorphism.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1, 2}, {0}, {0}};
    std::vector<std::vector<int>> h{{1}, {0, 2}, {1}};
    auto [ok, p] = tree_isomorphism(g, h);
    assert(ok && p[0] == 1);
    assert(rooted_tree_isomorphism(g, h, 0, 1).first);
    assert(!rooted_tree_isomorphism(g, h, 0, 0).first);

    auto id = subtree_ids(g, 0);  // 同じ呼び出しで得た ID 同士を比較する
    assert(id[1] == id[2] && id[0] != id[1]);

    g.emplace_back();  // 両方に孤立点を追加
    h.emplace_back();
    assert(forest_isomorphism(g, h).first);
}
```

### 同じ木で二部彩色・直径・部分木サイズを求める

```cpp
#include "graph/constraints/bipartite_coloring.hpp"
#include "graph/tree/tree_diameter.hpp"
#include "graph/tree/tree_dp.hpp"
#include <cassert>
#include <functional>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1}, {0, 2, 3}, {1}, {1}};
    auto [ok, color] = bipartite_coloring(g);
    assert(ok && color[0] != color[1]);
    assert(tree_diameter(g).length == 2);

    // 頂点 0 を根にして、子の部分木サイズの和に自分の分を足す。
    auto size = tree_dp(g, 0, [] { return 0; }, std::plus<>{},
                        [](int sum, int) { return sum + 1; });
    assert(size[0] == 4 && size[1] == 3);
}
```

### 重み付き木の最短距離と直径

```cpp
#include "graph/shortest_path/dijkstra.hpp"
#include "graph/tree/tree_diameter.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    std::vector<std::vector<std::pair<int, long>>> g{
        {{1, 3'000'000'000L}}, {{0, 3'000'000'000L}, {2, 4}}, {{1, 4}}
    };
    auto dist = dijkstra(g, 0);
    assert(dist[2] == 3'000'000'004L);
    assert(tree_diameter(g).length == dist[2]);
}
```

### すべての頂点から最遠点までの距離を求める（全方位木 DP）

```cpp
#include "graph/tree/tree_dp.hpp"
#include <algorithm>
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1}, {0, 2}, {1}};
    auto dist = rerooting(g, [] { return 0; },
                          [](int a, int b) { return std::max(a, b); },
                          [](int d, int, int) { return d + 1; },  // 辺を渡る
                          [](int d, int) { return d; });
    assert((dist == std::vector<int>{2, 1, 2}));
}
```

### 大きな回数だけ遷移する（ダブリング）

```cpp
#include "algorithm/doubling/doubling.hpp"
#include <cassert>
#include <vector>

int main() {
    long k = 1'000'000'000'000L;
    Doubling cycle(std::vector<int>{1, 2, 0}, k);
    assert(cycle.jump(0, k) == 1);

    Doubling path(3, 5);
    path.set_next(0, 1);
    path.set_next(1, 2);  // 頂点 2 から先は未設定
    path.build();
    assert(path.jump(0, 2) == 2);
    assert(path.jump(0, 3) == -1);
}
```

### 予算内で何歩進めるか（重み付きダブリング）

```cpp
#include "algorithm/doubling/doubling.hpp"
#include <cassert>
#include <functional>
#include <vector>

int main() {
    std::vector<int> next{1, 2, 0};
    std::vector<long> cost{2, 3, 4};  // i から next[i] へ進む費用
    Doubling d(next, cost, 10, std::plus<>{}, 0L);
    auto [to, sum] = d.jump(0, 3);
    assert(to == 0 && sum == 9);
    auto best = d.max_jump(0, [](long x) { return x <= 7; });
    assert(best.step == 2 && best.to == 2 && best.val == 5);
}
```

### 辺の追加・削除を挟む連結性の問い合わせ

`query_same`（連結なら 1、非連結なら 0）・`query_size`（成分の頂点数）・`query_count`（成分数）は答えの添字を返します。最後に `solve()` で登録順にまとめて答えを取得します。多重辺と自己ループも使え、`remove_edge` は 1 本だけ削除します。存在しない場合は何もせず `false` を返します。

```cpp
#include "graph/connectivity/offline_dynamic_connectivity.hpp"
#include <cassert>

int main() {
    OfflineDynamicConnectivity dc(4);
    dc.add_edge(0, 1);
    dc.add_edge(1, 2);
    int a = dc.query_same(0, 2);
    int b = dc.query_size(0);
    dc.remove_edge(2, 1);
    int c = dc.query_same(0, 2);
    int d = dc.query_count();
    auto ans = dc.solve();
    assert(ans[a] == 1 && ans[b] == 3 && ans[c] == 0 && ans[d] == 3);
}
```

### 指定量を最小費用で流す

`add_edge(始点, 終点, 容量, 単価)` で有向辺を登録します。単価が負でも使えますが、容量が正の辺だけでできる負閉路は禁止です。辺の追加は最初の `flow` より前に済ませます。頂点数と辺数の 2 倍は `int`、各容量・単価と返す費用は `long`、費用の積・累積は `__int128_t` に収まることが必要です。

`flow(s, t, limit)` は上限まで**追加で流せた量**とその最小追加費用を返します。指定量が必須なら、流量が `limit` と一致したか確認してください。同じ始点・終点で続けて呼べます。

```cpp
#include "graph/flow/min_cost_flow.hpp"
#include <cassert>

int main() {
    MinCostFlow g(3);
    int id = g.add_edge(0, 1, 2, -3);
    g.add_edge(1, 2, 2, 4);
    g.add_edge(0, 2, 1, 5);
    auto [f, c] = g.flow(0, 2, 2);
    assert(f == 2 && c == 2 && g.get_edge(id).flow == 2);
    auto [more, cost] = g.flow(0, 2, 2);
    assert(more == 1 && cost == 5);  // 残りは直通の 1 単位だけ
}
```

### 木を重心で分割する

`centroid_decomposition(g)` は無向森の各木を重心分解します。元の頂点番号をそのまま使い、`parent[v]` は重心木での親（根は `-1`）、`depth[v]` はその深さ、`component_size[v]` は分割時の成分の大きさです。各分割で残る成分は半分以下になるため、重心木で祖先をたどる回数は O(log(n+1)) です。構築は非再帰で、時間 O(n log(n+1))、追加空間 O(n) です。

```cpp
#include "graph/tree/centroid_decomposition.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1}, {0, 2}, {1, 3}, {2, 4}, {3}};
    auto cd = centroid_decomposition(g);
    assert(cd.parent[2] == -1 && cd.depth[2] == 0);
    assert(cd.component_size[2] == 5);
    for (int v = 0; cd.parent[v] != -1; v = cd.parent[v]) {
        int p = cd.parent[v];
        assert(cd.component_size[v] <= cd.component_size[p] / 2);
    }
}
```

### 指定した頂点を結ぶ補助木を作る

`virtual_tree(g, vertices, root)` は無向木の指定頂点とその分岐点だけを残し、経路を圧縮します。`vertex[i]` は元の頂点番号、`parent[i]` は補助木での親の**添字**、`length[i]` は親までの元の辺数です。根では親が `-1`、長さは 0 です。`marked[i]` で指定頂点かどうかが分かります。重複指定は 1 回だけ扱い、空なら空を返します。

```cpp
#include "graph/tree/virtual_tree.hpp"
#include "graph/tree/parent_tree.hpp"
#include <cassert>
#include <numeric>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1, 2}, {0, 3}, {0}, {1}};
    auto a = virtual_tree(g, {2, 3, 3});  // 根は既定で 0
    assert(a.vertex.size() == 3 && a.vertex[0] == 0 && !a.marked[0]);
    // 指定頂点を全て結ぶために必要な元の辺数
    assert(std::accumulate(a.length.begin(), a.length.end(), 0) == 3);

    Tree tree({-1, 0, 0, 1});
    auto b = virtual_tree(tree, {1, 3});
    assert(b.vertex[0] == 1 && b.parent[1] == 0 && b.length[1] == 1);
}
```

隣接リストから 1 回だけ作る場合は n 頂点・k 個の指定に対して時間 O(n+k)、追加空間 O(n) です。何度も作る場合は既存の `Tree` を再利用すると、各回の時間は O(k log(k+1) + k log(n+1))、追加空間は O(k) です。`Tree` に森を渡した場合は木ごとに処理されます。

### 関節点で分かれるブロックと森を求める

`lowlink` が返す二重辺連結成分と違い、関節点は複数のブロックに属します。`forest` では元の頂点をすべて残し、各ブロックを表す頂点と、そのブロックに属する頂点を辺で結びます。橋も 1 つのブロックです。時間 O(n+m)、追加空間 O(n) です。

```cpp
#include "graph/connectivity/block_cut_forest.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1, 2}, {0, 2}, {0, 1, 3}, {2}, {}};
    auto r = block_cut_forest(g);
    assert(r.blocks.size() == 3);  // 三角形、橋、孤立点
    assert(r.articulation_points == std::vector<int>{2});
    assert(r.forest[2].size() == 2);
    int id = r.forest[4][0] - int(g.size());
    assert(r.blocks[id] == std::vector<int>{4});
}
```

### 全辺を 1 回ずつ通るオイラー路を復元する

`eulerian_trail(n, edges, directed, start)` は頂点列と入力順の辺 ID 列を返します。既定は無向で始点は自動選択です。隣接リストも渡せますが、入力時の辺 ID が必要な場合は辺の列を使います。時間・追加空間は O(n+m) です。

```cpp
#include "graph/traversal/eulerian_trail.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    std::vector<std::pair<int, int>> edges{{1, 2}, {0, 1}, {1, 1}};
    auto path = eulerian_trail(3, edges, true, 0);
    assert(path.ok);
    assert((path.vertices == std::vector<int>{0, 1, 1, 2}));
    assert((path.edges == std::vector<int>{1, 2, 0}));
    assert(!eulerian_trail(3, edges, true, 2).ok);  // 2 からは出発できない
}
```

### 奇閉路のあるグラフで最大マッチングを求める

二部グラフでなくても使えます。無向辺を両端に登録すると、端点を共有しない辺を最大本数だけ返します。単純グラフでの時間は O(n³)、追加空間は O(n) です。左右に分かれている場合は `bipartite_matching` の方が高速です。

```cpp
#include "graph/matching/general_matching.hpp"
#include <cassert>
#include <vector>

int main() {
    // 三角形 0-1-2 に、辺 0-3 を追加。
    std::vector<std::vector<int>> g{{1, 2, 3}, {0, 2}, {0, 1}, {0}};
    auto pairs = general_matching(g);
    assert(pairs.size() == 2);  // (0, 3) と (1, 2)
}
```

### 2-SAT で条件をすべて満たす割り当てを求める

`add_clause(i, f, j, g)` は「`x[i] == f` または `x[j] == g`」を追加します。変数 n 個・節 m 個なら判定と復元は O(n+m) です。`answer()` は `satisfiable()` が真を返した後に使います。節を追加したら再判定してください。

```cpp
#include "graph/constraints/two_sat.hpp"
#include <cassert>

int main() {
    TwoSat sat(2);
    sat.add_clause(0, true, 0, true);   // x[0] を真に固定
    sat.add_clause(0, false, 1, true);  // x[0] が真なら x[1] も真
    bool ok = sat.satisfiable();
    assert(ok && sat.answer()[0] && sat.answer()[1]);
    sat.add_clause(1, false, 1, false);
    assert(!sat.satisfiable());
}
```

### 区間の最小要素で再帰的に分割する（Cartesian 木）

各区間で最小値を取る最も左の添字を根とし、その左右を部分木にします。構築時間と空間は O(n) です。空の木の根、存在しない親や子は `-1` です。

```cpp
#include "graph/tree/cartesian_tree.hpp"
#include <cassert>
#include <vector>

int main() {
    auto t = cartesian_tree(std::vector<int>{4, 1, 3, 1, 2});
    assert(t.root == 1);
    assert(t.left[1] == 0 && t.right[1] == 3);
    assert((t.parent == std::vector<int>{1, -1, 3, 1, 3}));
}
```

### トポロジカル順序の個数を数える

順序を 1 つ得るだけなら `topological_sort`、全通りを数えるなら `count_topological_orders` を使います。頂点数は 20 以下で、個数を `long` で正確に返します。閉路があれば 0、空グラフなら 1 です。

```cpp
#include "graph/dag/count_topological_orders.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{2}, {2}, {3}, {}};
    assert(count_topological_orders(g) == 2);  // 0 と 1 の順序のみ自由
    g[3].push_back(0);
    assert(count_topological_orders(g) == 0);
}
```

### 始点から必ず通る頂点を調べる（支配木）

`dominator_tree(g, s)` は有向グラフの支配木の親配列を返します。始点の親は始点自身、到達不能なら `-1` です。到達できる頂点から始点へ親をたどると、全ての経路に共通する頂点が分かります。

```cpp
#include "graph/structure/dominator_tree.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1, 2}, {3}, {3}, {4}, {}, {4}};
    auto parent = dominator_tree(g, 0);
    assert(parent[3] == 0);  // 1 と 2 のどちらも必須ではない
    assert(parent[4] == 3);  // 4 へ進むには 3 を必ず通る
    assert(parent[5] == -1);
}
```

### 辺の追加・削除を挟んで二部グラフかを調べる

`query_all()` はグラフ全体、`query_component(v)` は頂点 `v` を含む連結成分を対象にします。戻り値は回答の添字です。最後に `solve()` を呼ぶと、二部なら 1、そうでなければ 0 が登録順に並びます。自己ループがある成分は二部ではありません。多重辺は 1 本ずつ削除します。

```cpp
#include "graph/connectivity/offline_dynamic_bipartiteness.hpp"
#include <cassert>

int main() {
    OfflineDynamicBipartiteness g(4);
    g.add_edge(0, 1);
    g.add_edge(1, 2);
    int a = g.query_all();
    g.add_edge(2, 0);  // 奇閉路
    int b = g.query_all();
    int c = g.query_component(3);  // 孤立点
    g.remove_edge(0, 2);
    int d = g.query_all();
    auto ans = g.solve();
    assert(ans[a] == 1 && ans[b] == 0 && ans[c] == 1 && ans[d] == 1);
}
```

### 互いに隣接しない頂点を最多でいくつ選べるか調べる

`maximum_independent_set(g)` は 44 頂点以下の無向グラフから、最大独立集合を 1 つ昇順で返します。辺は片方向だけ記録しても構いません。自己ループがある頂点は選べません。半分全列挙を使い、44 頂点のときの DP 表は 16 MiB です。

```cpp
#include "graph/constraints/maximum_independent_set.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1}, {2}, {3}, {4}, {}};
    auto vertices = maximum_independent_set(g);
    assert((vertices == std::vector<int>{0, 2, 4}));
    assert(vertices.size() == 3);
}
```

### 根から全頂点へ届く有向木のコストを最小化する

`minimum_arborescence(g, root)` は各辺を `{行き先, 重み}` として受け取り、成否と最小コスト（`__int128_t`）を返します。根以外の各頂点に入る辺を 1 本ずつ選びます。負辺や負閉路があっても使え、空グラフや根から届かない頂点がある場合は `{false, 0}` です。

```cpp
#include "graph/spanning_tree/minimum_arborescence.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    std::vector<std::vector<std::pair<int, long>>> g{
        {{1, 5}, {2, 8}}, {{2, -2}}, {{1, 1}}
    };
    auto [ok, cost] = minimum_arborescence(g, 0);
    assert(ok && cost == 3);  // 0 -> 1 -> 2。最安の入辺だけだと 1 と 2 が閉路になる
    assert(!minimum_arborescence(g, 1).first);
}
```

### 費用が最小の割り当てを復元する

`hungarian(cost)` は行と列が重ならないように短い側の全員を対応させ、最小費用（`__int128_t`）と各行に割り当てた列の番号を返します。行の方が多い場合、余った行の番号には `-1` が入ります。費用は負でも構いません。短い側を n、長い側を m とすると、空でない表での時間は O(n²m)、追加空間は O(n+m) です。

```cpp
#include "graph/matching/hungarian.hpp"
#include <cassert>
#include <vector>

int main() {
    auto [cost, col] = hungarian({{4, -2, 1}, {2, 0, 5}});
    assert(cost == 0);
    assert((col == std::vector<int>{1, 0}));
}
```

### 双方の希望順から安定な組み合わせを求める

`stable_matching(left, right)` は、今の相手より互いを好むペアが残らない組み合わせのうち、左側の各人にとって最も良いものを返します。各行には相手全員の番号を希望順に並べます。同順位はなく、誰と組んでも未成立より良いものとします。左右の人数 n, m が異なっても使え、時間・追加空間は O(nm+n+m) です。

```cpp
#include "graph/matching/stable_matching.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> left{{0, 1}, {0, 1}, {1, 0}};
    std::vector<std::vector<int>> right{{1, 0, 2}, {0, 2, 1}};
    // 左の 2 番は相手がいないので -1。
    assert((stable_matching(left, right) == std::vector<int>{1, 0, -1}));
}
```

### 最小全域森に必ず使う辺と選択できる辺を区別する

`classify_msf_edges(n, edges)` は無向辺 `{u, v, cost}` を入力順に分類します。`MsfEdge::All` はすべての最小全域森、`Some` は一部の最小全域森に含まれ、`None` はどれにも含まれません。非連結・負の重み・多重辺・自己ループも扱えます。時間 O(n+m log(m+2))、追加空間 O(n+m) です。

```cpp
#include "graph/spanning_tree/classify_msf_edges.hpp"
#include <cassert>
#include <tuple>
#include <vector>

int main() {
    std::vector<std::tuple<int, int, long>> edges{{0, 1, 1}, {0, 2, 2}, {1, 2, 2}, {0, 2, 3}};
    auto type = classify_msf_edges(3, edges);
    assert(type[0] == MsfEdge::All);
    assert(type[1] == MsfEdge::Some && type[2] == MsfEdge::Some);
    assert(type[3] == MsfEdge::None);
}
```

### DAG の最長路と復元

重み付き DAG で始点から全頂点への最長路を求めます。負の重みにも対応し、総距離は符号付き 128 bit です。到達可能な頂点から `parent` をたどれます。始点から届かない閉路も検出します。

```cpp
#include "graph/dag/dag_longest_paths.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    std::vector<std::vector<std::pair<int, long>>> g{
        {{1, -2}, {2, 1}}, {{2, 7}}, {}, {}};
    auto res = dag_longest_paths(g, 0);
    assert(res.acyclic && res.reachable[2] && res.dist[2] == 5);
    assert(res.parent[2] == 1 && !res.reachable[3]);
}
```

### DAG を最少本数のパスに分ける

`dag_path_cover(g)` は、全頂点がちょうど 1 回ずつ現れる有向パスの組を復元します。孤立点も 1 本のパスです。隣り合う頂点には元のグラフの辺が必要です。閉路があれば失敗し、空グラフなら 0 本で成功します。時間 O((n+m)√n)、追加空間 O(n) です。

```cpp
#include "graph/dag/dag_path_cover.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{2}, {3}, {4}, {}, {}};
    auto [ok, paths] = dag_path_cover(g);
    assert(ok && paths.size() == 2);
    assert((paths[0] == std::vector<int>{0, 2, 4}));
    assert((paths[1] == std::vector<int>{1, 3}));
}
```

### 辺の追加・削除と頂点加算を含む連結成分の総和

`OfflineDynamicComponentSum` に操作を順に登録し、最後に `solve()` でまとめて答えを得ます。初期値と加算値は `long`、総和は `__int128_t` です。同じ辺を複数本追加したとき、`remove_edge` は 1 本だけ削除します。存在しなければ何もせず `false` を返します。

```cpp
#include "graph/connectivity/offline_dynamic_component_sum.hpp"
#include <cassert>

int main() {
    OfflineDynamicComponentSum g({2, 5, 10});
    g.add_edge(0, 1);
    g.add_edge(1, 2);
    int a = g.query_sum(0);
    g.add_weight(1, -3);
    g.remove_edge(1, 2);
    int b = g.query_sum(0);
    int c = g.query_sum(2);
    auto ans = g.solve();
    assert(ans[a] == 17);
    assert(ans[b] == 4);
    assert(ans[c] == 10);
}
```

### 辺をつなぎ替えながらパス上の頂点の積を求める（Link-Cut Tree）

`LinkCutTree<S, op, e>` は、頂点の初期値の配列（またはすべて `e()` で初期化する頂点数）から、辺のない森を作ります。`link(u, v)` は既に連結なら、`cut(u, v)` はその辺がなければ、森を変更せず `false` を返します。`same(u, v)` が真のとき、`prod(u, v)` は **u から v へ** 両端を含む順で `op` を適用するので、一次関数の合成など非可換な演算にも使えます。構築・空間 O(n)、`get` は O(1)、`set` と辺の操作・連結判定・パス積は償却 O(log n) です。

```cpp
#include "graph/tree/link_cut_tree.hpp"
#include <cassert>
#include <vector>

long op(long x, long y) { return x + y; }
long e() { return 0; }

int main() {
    LinkCutTree<long, op, e> tree(std::vector<long>{2, 3, 5});
    tree.link(0, 1);
    tree.link(1, 2);
    assert(tree.prod(0, 2) == 10);
    tree.cut(1, 2);
    assert(!tree.same(0, 2));
    tree.link(0, 2);
    tree.set(2, tree.get(2) + 1);
    assert(tree.prod(0, 2) == 8);
}
```

### 木の距離区間の集計と加算

辺の重みがすべて 1 の森で、頂点 `v` からの距離が `[l, r)` の頂点を扱います。別の連結成分は対象外です。点加算と距離区間和なら `TreeDistanceRangeSum`、距離区間加算と点取得なら `TreeDistanceRangeAdd` を使います。どちらも重心分解を使い、構築と空間が O(n log n)、更新と問い合わせが O(log² n) です。

```cpp
#include "graph/tree/tree_distance_range.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1}, {0, 2, 3}, {1}, {1}};
    std::vector<long> a{1, 2, 3, 4};

    TreeDistanceRangeSum sum(g, a);
    assert(sum.sum(0, 1, 3) == 9); // 頂点 1, 2, 3
    sum.add(2, 5);
    assert(sum.sum(0, 2, 3) == 12); // 頂点 2, 3

    TreeDistanceRangeAdd update(g, a);
    update.add(0, 1, 3, 10);
    assert(update.get(2) == 13);
    assert(update.get(0) == 1);
}
```


## 整数幾何

座標は `long` です。外積による向きの判定、面積の 2 倍、距離の二乗は整数のまま計算します。途中の差・積・和は符号付き 128 bit に収まる範囲で使います。各ヘッダは必要な共通型を読み込みます。

| やりたいこと | ヘッダ | 主な型・関数 |
|---|---|---|
| 点・直線・内積・外積・線分交差 | [geometry.hpp](geometry/geometry.hpp) | `Point`, `Line`, `orientation`, `ccw`, `intersect` |
| 点を偏角順に並べる | [arg_sort.hpp](geometry/arg_sort.hpp) | `ArgLess`, `arg_sort`, `arg_sort_indices` |
| 凸包の頂点や元の添字を得る | [convex_hull.hpp](geometry/convex/convex_hull.hpp) | `convex_hull`, `convex_hull_indices` |
| 面積・凸性・点の内外判定 | [polygon.hpp](geometry/polygon/polygon.hpp) | `polygon_area2`, `is_convex`, `point_in_polygon`, `point_in_convex_polygon` |
| 線分上・多角形の境界・内部の格子点数 | [lattice_points.hpp](geometry/polygon/lattice_points.hpp) | `segment_lattice_points`, `boundary_lattice_points`, `interior_lattice_points` |
| 最も近い 2 点 | [closest_pair.hpp](geometry/distance/closest_pair.hpp) | `closest_pair` |
| 最も遠い 2 点・凸多角形の直径 | [farthest_pair.hpp](geometry/distance/farthest_pair.hpp) | `farthest_pair`, `convex_diameter` |
| マンハッタン距離・チェビシェフ距離と座標変換 | [chebyshev_manhattan_dist.hpp](geometry/distance/chebyshev_manhattan_dist.hpp) | `manhattan_dist`, `chebyshev_dist`, `ManhattanFarthest` |
| マンハッタン距離での最小全域木 | [manhattan_mst.hpp](geometry/distance/manhattan_mst.hpp) | `manhattan_mst` |
| 軸平行長方形の和集合の周長 | [rectangle_union_perimeter.hpp](geometry/sweep/rectangle_union_perimeter.hpp) | `rectangle_union_perimeter` |
| 凸多角形のミンコフスキー和 | [minkowski_sum.hpp](geometry/convex/minkowski_sum.hpp) | `minkowski_sum` |
| 長方形に指定回数以上覆われる面積 | [rectangle_coverage_areas.hpp](geometry/sweep/rectangle_coverage_areas.hpp) | `rectangle_coverage_areas` |
| 軸平行線分の直交ペア数 | [count_orthogonal_intersections.hpp](geometry/sweep/count_orthogonal_intersections.hpp) | `count_orthogonal_intersections` |
| 点集合を覆う最小の円 | [minimum_enclosing_circle.hpp](geometry/circle/minimum_enclosing_circle.hpp) | `minimum_enclosing_circle` |
| 直線で切った凸多角形の面積 | [convex_cut_area.hpp](geometry/convex/convex_cut_area.hpp) | `convex_cut_area` |
| 凸多角形で内積最大の頂点 | [convex_support.hpp](geometry/convex/convex_support.hpp) | `convex_support` |
| 円と円・円と直線の交点 | [circle_intersections.hpp](geometry/circle/circle_intersections.hpp) | `circle_intersections, circle_line_intersections` |
| マンハッタン距離が上限以下の点対数 | [count_manhattan_pairs.hpp](geometry/distance/count_manhattan_pairs.hpp) | `count_manhattan_pairs` |

### 点の向きと線分の交差を判定する

`orientation(a, b, c)` は左折・右折・一直線に対してそれぞれ `1`, `-1`, `0` を返します。`ccw` は一直線上の前後関係も区別します。`dot`, `cross`, `Line::eval` の結果が `long` を超える場合は `dot_wide`, `cross_wide`, `eval_wide` を使います。

```cpp
#include "geometry/geometry.hpp"
#include <cassert>

int main() {
    Point a{0, 0}, b{4, 4}, c{0, 4}, d{4, 0};
    assert(orientation(a, b, c) == 1);
    assert(intersect(a, b, c, d));
    assert(on_segment(a, b, {2, 2}));
    assert(!intersect(a, a, b, b));  // 異なる 2 点
    assert(Line(a, b) == Line(1, -1, 0));
    assert(Line(a, b).is_orthogonal(Line(c, d)));
}
```

### 凸包を作り、面積と格子点数を求める

凸包は辞書順最小の点から反時計回りに並び、末尾に始点を重ねません。辺の途中の点も欲しい場合は第 2 引数に `true` を渡します。同じ座標の点は最初の 1 点だけが残ります。

```cpp
#include "geometry/convex/convex_hull.hpp"
#include "geometry/polygon/lattice_points.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<Point> p{{0, 0}, {2, 0}, {4, 0}, {4, 3}, {0, 3}, {1, 2}, {0, 0}};
    auto hull = convex_hull(p);
    assert(hull.size() == 4 && convex_hull(p, true).size() == 5);
    assert((convex_hull_indices(p) == std::vector{0, 2, 3, 4}));
    assert(polygon_area2(hull) == 24);
    assert(boundary_lattice_points(hull) == 14);
    assert(interior_lattice_points(hull) == 6);
    assert(segment_lattice_points({0, 0}, {6, 9}) == 4);  // 両端を含む
}
```

### 点が多角形のどこにあるか調べる

外部は 0、境界は 1、内部は 2 です。単純多角形には O(n) の `point_in_polygon` を使います。辺の途中の点を除いた凸多角形なら、O(log n) の `point_in_convex_polygon` が使えます。

```cpp
#include "geometry/polygon/polygon.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<Point> p{{0, 0}, {4, 0}, {4, 3}, {0, 3}};
    assert(is_convex(p, true));
    assert(point_in_polygon(p, {5, 1}) == 0);
    assert(point_in_convex_polygon(p, {0, 1}) == 1);
    assert(point_in_convex_polygon(p, {1, 1}) == 2);
}
```

### 原点の周りで偏角順に並べる

原点を先頭に置き、正の x 軸から反時計回りに並べます。同じ向きの点は原点に近い順です。

```cpp
#include "geometry/arg_sort.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<Point> p{{0, -1}, {0, 0}, {2, 0}, {-1, 0}, {0, 1}, {1, 0}};
    auto order = arg_sort_indices(p);
    assert((order == std::vector{1, 5, 2, 4, 3, 0}));
    auto sorted = arg_sort(p);
    assert(sorted[1] == Point(1, 0));
}
```

### 最近点対と最遠点対を求める

どちらも O(n log n) で元の添字 `{i, j}`（`i < j`）を返します。2 点未満なら `{-1, -1}`、同距離なら辞書順最小の組です。凸包が計算済みなら `convex_diameter(hull)` で凸包上の添字を O(h) で取得できます。

```cpp
#include "geometry/distance/closest_pair.hpp"
#include "geometry/distance/farthest_pair.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<Point> p{{0, 0}, {3, 4}, {1, 0}, {1, 0}};
    auto [a, b] = closest_pair(p);
    auto [c, d] = farthest_pair(p);
    assert(a == 2 && b == 3);
    assert(c == 0 && d == 1);
    assert(squared_distance(p[c], p[d]) == 25);
}
```

`squared_distance`, `signed_area2`, `polygon_area2` は `__int128_t` を返します。出力時に `long` に収まる場合は `std::cout << long(ans)`、それを超える場合は GCC 15.2.0 で `<print>` の `std::println("{}", ans)` が使えます。

### 点を追加しながらマンハッタン距離の最大値を求める

```cpp
#include "geometry/distance/chebyshev_manhattan_dist.hpp"
#include <cassert>

int main() {
    ManhattanFarthest points;
    points.add(0, 0);
    points.add(3, 4);
    assert(points.diameter() == 7);
    assert(points.max_dist(-1, 0) == 8);
}
```

### マンハッタン距離の最小全域木

`manhattan_mst` はすべての点対を列挙せず、時間 O(n log(n+1))、追加空間 O(n) で最小全域木を求めます。辺の両端は入力の添字です。座標が同じ点も別の頂点として結びます。空または 1 点なら辺はなく、総距離は 0 です。

```cpp
#include "geometry/distance/manhattan_mst.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<Point> p{{0, 0}, {3, 0}, {2, 1}, {2, 1}};
    auto tree = manhattan_mst(p);
    assert(tree.cost == 5);  // 総距離は __int128_t
    assert(tree.edges.size() == 3);
    for (auto [i, j] : tree.edges) assert(i < j);
}
```

### 長方形の和集合の周長を求める

`rectangle_union_perimeter` には各長方形を `{xl, xr, yl, yr}` の順で渡します。重なる部分や共有辺は数えず、穴があればその境界も含めます。幅または高さが 0 の長方形は無視します。時間 O(n log(n+1))、追加空間 O(n) です。

```cpp
#include "geometry/sweep/rectangle_union_perimeter.hpp"
#include <array>
#include <cassert>
#include <vector>

int main() {
    // 3 × 3 の正方形から中央の 1 × 1 をくり抜いた図形
    std::vector<std::array<long, 4>> boxes{
        {0, 3, 0, 1}, {0, 3, 2, 3}, {0, 1, 1, 2}, {2, 3, 1, 2}
    };
    auto length = rectangle_union_perimeter(boxes);  // __int128_t
    assert(length == 12 + 4);
}
```

### 凸多角形同士を足す（ミンコフスキー和）

`minkowski_sum(a, b)` は、各多角形から 1 点ずつ取ったベクトル和の領域を返します。入力は周上の順に並べます。時計回り、辺上の点、点や線分も扱えます。出力の各座標は `long` に収まる必要があります。頂点数を n, m として時間・追加空間 O(n+m) です。

```cpp
#include "geometry/convex/minkowski_sum.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<Point> a{{0, 0}, {2, 0}, {0, 2}};
    std::vector<Point> b{{0, 0}, {1, 0}};
    auto c = minkowski_sum(a, b);
    assert((c == std::vector<Point>{{0, 0}, {3, 0}, {1, 2}, {0, 2}}));
}
```

### 長方形が何枚以上重なるかごとに面積を求める

`rectangle_coverage_areas(rects, k)` の `i` 番目（0 始まり）は、`i+1` 枚以上に覆われる面積です。矩形の順は `{xl, xr, yl, yr}` です。座標は `long`、面積は `__uint128_t` で扱います。矩形数 n、d = min(n, k) として時間 O(k + nd log(n+1))、追加空間 O(k + nd) なので、小さい k に向きます。

```cpp
#include "geometry/sweep/rectangle_coverage_areas.hpp"
#include <array>
#include <cassert>
#include <vector>

int main() {
    std::vector<std::array<long, 4>> rects{{0, 3, 0, 2}, {1, 4, 1, 3}};
    auto area = rectangle_coverage_areas(rects, 3);
    assert(area[0] == 10 && area[1] == 2 && area[2] == 0);
    assert(area[0] - area[1] == 8);  // ちょうど 1 枚で覆われる面積
}
```

### 交わる水平線分と垂直線分の組数を求める

`count_orthogonal_intersections(horizontal, vertical)` に水平線分を `{xl, xr, y}`、垂直線分を `{x, yl, yr}` の順で渡します。両端を含み、長さ 0 の線分も入力した向きで扱います。交点が同じでも組ごとに数え、同方向の線分同士は数えません。座標は `long` 全域で、合計 n 本に対して時間 O(n log(n+1))、追加空間 O(n) です。

```cpp
#include "geometry/sweep/count_orthogonal_intersections.hpp"
#include <array>
#include <cassert>
#include <vector>

int main() {
    std::vector<std::array<long, 3>> h{{0, 2, 1}, {2, 4, 1}};
    std::vector<std::array<long, 3>> v{{2, 0, 1}, {3, 1, 1}};
    // (2, 1) で 2 組、(3, 1) で 1 組
    assert(count_orthogonal_intersections(h, v) == 3);
}
```

### すべての点を含む最小の円を求める

`minimum_enclosing_circle(points)` は中心と半径を `long double` で返します。各座標の絶対値は 10⁹ 以下とし、円の内外は整数で厳密に判定します。重複点や一直線上の点も扱えます。空なら中心は原点、半径は 0 です。ランダムな挿入順で期待時間 O(n)、最悪 O(n³)、追加空間 O(n) です。第 2 引数に乱数のシードを渡すと挿入順を再現できます。

```cpp
#include "geometry/circle/minimum_enclosing_circle.hpp"
#include <cassert>
#include <cmath>

int main() {
    auto [x, y, r] = minimum_enclosing_circle({{0, 0}, {4, 0}, {2, 4}, {1, 1}});
    assert(std::abs(x - 2) < 1e-12L && std::abs(y - 1.5L) < 1e-12L);
    assert(std::abs(r - 2.5L) < 1e-12L);
}
```

### 直線で切った凸多角形の面積を求める

`convex_cut_area(poly, a, b)` は、有向直線 `a → b` の左側に残る面積を `long double` で返します。端点を入れ替えると反対側が求まります。`a != b` で、外積と途中の積が符号付き 128 bit に収まることが必要です。時間は `O(n)`、追加空間は `O(1)` です。

```cpp
#include "geometry/convex/convex_cut_area.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<Point> poly{{0, 0}, {4, 0}, {4, 2}, {0, 2}};
    assert(convex_cut_area(poly, {1, 0}, {1, 2}) == 2);  // x <= 1
    assert(convex_cut_area(poly, {1, 2}, {1, 0}) == 6);  // x >= 1
}
```

### 凸多角形で内積が最大になる頂点を探す

`convex_support(poly, dir)` は、方向 `dir` との内積が最大になる頂点の最小添字を返します。空なら `-1`。辺上の余分な点や重複のない凸包を渡します。時計回り・反時計回りのどちらでも、1 回の問い合わせは時間 `O(log(n+2))`、追加空間 `O(1)` です。

```cpp
#include "geometry/convex/convex_support.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<Point> poly{{0, 0}, {4, 0}, {4, 2}, {0, 2}};
    assert(convex_support(poly, {2, 1}) == 2);
    assert(convex_support(poly, {1, 0}) == 1);  // 右辺の両端のうち添字が小さい方
}
```

### 円と円・円と直線の交点

座標は絶対値が 10^9 以下の整数、半径は 0 以上 10^9 以下の整数です。交点数は誤差なしで判定し、座標は近似値で返します。正の半径の円が一致するときは `count == -1` です。

```cpp
#include "geometry/circle/circle_intersections.hpp"
#include <cassert>
#include <cmath>

int main() {
    auto a = circle_intersections({0, 0}, 5, {6, 0}, 5);
    assert(a.count == 2);
    auto [x, y] = a.points[0];  // 2 点なら中心を結ぶ有向直線の左側が先
    assert(std::abs(x - 3) < 1e-12L && std::abs(y - 4) < 1e-12L);
    auto b = circle_line_intersections({0, 0}, 5, {0, 5}, {1, 5});
    assert(b.count == 1);  // 直線 y = 5 に接する
}
```

### マンハッタン距離が指定値以下の点対数

`count_manhattan_pairs(points, d)` は順序を区別せず、異なる添字の組を数えます。座標は `long` 全域に対応し、距離の上限には 128 bit 整数も渡せます。

```cpp
#include "geometry/distance/count_manhattan_pairs.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<Point> p{{0, 0}, {2, 0}, {0, 0}, {1, 2}};
    assert(count_manhattan_pairs(p, 0) == 1);
    assert(count_manhattan_pairs(p, 2) == 3);
    assert(count_manhattan_pairs(p, 3) == 6);
}
```

## 格子グラフ

下表の個別ヘッダを 1 つ読み込むと、必要な型も一緒に使えます。まとめて使う場合は従来どおり [grid_graph/grid.hpp](grid_graph/grid.hpp) を読み込みます。

入力が `std::vector<std::string> rows` なら `Grid g(rows);`、[utility/io/input.hpp](utility/io/input.hpp) で H 行読むなら `Grid g(read_vec<std::string>(H));` と書けます。

座標 `GridPos` は 0 始まりの `std::pair<int, int>`（行、列）です。`g[p]`、`g(r, c)`、`g[r][c]` で同じマスを参照・更新できます。既定は上下左右の 4 近傍で、`<8>` を付けると斜めにも移動できます。斜め移動の際に両脇の壁は調べません。

| やりたいこと | ヘッダ | 主な操作 |
|---|---|---|
| 座標・方向・近傍列挙 | [neighbors.hpp](grid_graph/core/neighbors.hpp) | `GridPos`, `dir_index`, `in_grid`, `adj4`, `adj8` |
| 盤面の操作・値の検索・回転 | [grid_base.hpp](grid_graph/core/grid_base.hpp) | `Grid<T>`, `g.find`, `g.find_all`, `g.adj<8>`, `g.rotate_cw` |
| 単位コスト・0/1 の最短路 | [bfs.hpp](grid_graph/search/bfs.hpp) | `grid_bfs`, `grid_01bfs`, `grid_bfs_path`, `grid_01bfs_path` |
| 非負コストの最短路 | [dijkstra.hpp](grid_graph/search/dijkstra.hpp) | `grid_dijkstra`, `grid_dijkstra_path` |
| 経路を移動文字列に変換 | [path.hpp](grid_graph/search/path.hpp) | `grid_path_string`（BFS と Dijkstra からも読み込み済み） |
| 島や部屋の個数・大きさ | [connected_components.hpp](grid_graph/search/connected_components.hpp) | `grid_components`, `GridComponents` |
| 通常のグラフに変換 | [to_graph.hpp](grid_graph/core/to_graph.hpp) | `grid_to_graph`, `grid_to_weighted_graph` |
| 2 次元累積和・いもす法 | [prefix_sum_2d.hpp](grid_graph/rectangle/prefix_sum_2d.hpp) | `PrefixSum2D`, `add` → `build` → `sum` または `add_rect` → `build` → `get` |

### 迷路の最短経路を移動文字列にする

文字盤面では `#` が壁です。別の文字を壁にするには `grid_bfs(g, s, 'X')` と書きます。`find` は行優先で最初の座標を返し、見つからなければ `{-1, -1}` を返します。探索の始点と終点には盤内の座標を渡してください。

```cpp
#include "grid_graph/search/bfs.hpp"
#include <cassert>

int main() {
    Grid g{"S#G", "..."};
    auto s = g.find('S'), t = g.find('G');
    auto dist = grid_bfs(g, s);
    assert(dist[t] == 4 && dist(0, 1) == -1);
    auto path = grid_bfs_path(g, s, t);
    assert(grid_path_string(path) == "DRRU");
    assert(grid_bfs<8>(g, s)[t] == 2);
}
```

距離だけなら親配列を確保しません。`_path` は始点と終点を含む最短経路を 1 本返します。未到達なら距離は `-1`、経路は空です。始点と終点が同じ通行可能マスなら経路は 1 要素です。`grid_path_string` は 4 近傍専用です。

### 複数の始点からの距離と連結成分

距離を返す関数は `std::vector<GridPos>` も受け取ります。各マスの距離は最も近い始点から測り、始点がなければすべて `-1` になります。文字盤面の BFS で壁にある始点は無視します。判定関数を渡した場合は始点を距離 0 とし、移動先だけを判定します。

```cpp
#include "grid_graph/search/bfs.hpp"
#include "grid_graph/search/connected_components.hpp"
#include <cassert>

int main() {
    Grid g{"S.#S", "..#.", "##.#"};
    auto dist = grid_bfs(g, g.find_all('S'));
    assert(dist(1, 3) == 1 && dist(2, 2) == -1);

    auto cc = grid_components(g);
    assert(cc.count() == 3 && cc.size({0, 0}) == 4);
    assert(!cc.same({0, 0}, {0, 3}));
    assert(cc.id(0, 2) == -1);  // 壁
    assert(cc.groups()[2].size() == 1);
    assert(grid_components<8>(g).count() == 1);

    // '#' だけを島として数える
    auto islands = grid_components(g, [&](int r, int c) { return g(r, c) == '#'; });
    assert(islands.count() == 3);
}
```

### 壁を壊す回数や移動費用を最小化する

`cost(r, c, nr, nc)` に移動元と移動先が渡ります。負の値は移動不可です。重み付き探索では壁の扱いもこの関数で決めます。盤面を持たない場合は `grid_dijkstra(h, w, start, cost)` のように寸法だけでも距離を求められます。

```cpp
#include "grid_graph/search/bfs.hpp"
#include "grid_graph/search/dijkstra.hpp"
#include <cassert>

int main() {
    Grid g{"S#G", ".#."};
    auto s = g.find('S'), t = g.find('G');
    auto breaks = [&](int, int, int r, int c) { return int(g(r, c) == '#'); };
    assert(grid_01bfs(g, s, breaks)[t] == 1);

    Grid fee{"S9G", "111"};
    auto cost = [&](int, int, int r, int c) -> long {
        char x = fee(r, c);
        if (x == '#') return -1;
        return '0' <= x && x <= '9' ? x - '0' : 0;
    };
    assert(grid_dijkstra(fee, s, cost)[t] == 3);
    assert(grid_path_string(grid_dijkstra_path(fee, s, t, cost)) == "DRRU");
}
```

### 隣接リストに変換してワープ辺を足す

通常の探索は盤面上で直接動きます。[graph/](graph/) の関数を使うときは `g.id(r, c) = r * g.w() + c` の番号で変換できます。壁の分も頂点番号は残ります。`grid_to_graph(g, can_move)` なら移動元と移動先の 4 引数で有向辺を選べます。`grid_to_weighted_graph(g, cost)` は重み付きの `{行き先, 重み}` を返します。

```cpp
#include "grid_graph/core/to_graph.hpp"
#include "graph/shortest_path/bfs.hpp"
#include <cassert>

int main() {
    Grid g{"SA#AG"};
    auto graph = grid_to_graph(g);
    auto a = g.find_all('A');
    graph[g.id(a[0])].push_back(g.id(a[1]));
    auto path = bfs_path(graph, g.id(g.find('S')), g.id(g.find('G')));
    assert(path.size() == 4 && g.pos(path[2]) == a[1]);
}
```

## 文字グリッド

### 小さな盤面にピースを敷き詰める

盤面の `.` を全ピースで過不足なく埋めます。ピース側の `.` は透明です。既定では回転・反転を両方許します。探索時間は最悪でピース数に対して階乗的に増えます。

```cpp
#include "grid_graph/rectangle/grid_tiling.hpp"
#include <cassert>
#include <vector>

int main() {
    StringGrid board{"..#", "..."};
    std::vector<StringGrid> pieces{{"##"}, {"###"}};
    TilingOptions opt{.allow_flip = false};  // 回転だけ許す
    assert(board.can_tile(pieces, opt));

    auto [ok, ans] = board.solve_tiling(pieces, opt);
    if (ok) ans.print();  // AA# と BBB の 2 行

    // ピース番号で取得する場合。障害物は -1。
    auto [found, id] = board.solve_tiling_ids(pieces, opt);
    assert(found && id[0][0] == 0 && id[0][2] == -1 && id[1][0] == 1);

    // 同じピースを必要な個数だけ使う場合
    auto [filled, result] = StringGrid(2, 3).tile_with_single_piece({"##"});
    assert(filled && result.count('.') == 0);
}
```

### 回転・切り出し・衝突を確認して配置

```cpp
#include "grid_graph/rectangle/grid_tiling.hpp"
#include <cassert>

int main() {
    StringGrid board{"...", ".#."};
    StringGrid piece{".XX.", "...."};
    auto vertical = piece.trim().rotate(-1);  // 余白を除いて反時計回りに 90 度
    if (board.can_place(0, 0, vertical)) board.place(0, 0, vertical);
    assert(!board.place(0, 1, vertical));  // 障害物に重なるので変更しない
    auto left = board.subgrid(0, 0, 2, 1);  // 行 [0, 2)、列 [0, 1)
    assert(left == vertical);
    board.dump();  // -DLOCAL で標準エラーに出力
}
```

## 列の探索と数え上げ

### 異なる値が 2 種類以下の最長区間（尺取り法）

```cpp
#include "algorithm/interval/two_pointers.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{1, 2, 1, 3, 3};
    std::vector<int> freq(4);
    int kinds = 0;
    auto can_add = [&](int r) { return kinds < 2 || freq[a[r]] > 0; };
    auto add = [&](int r) { if (++freq[a[r]] == 1) ++kinds; };
    auto remove = [&](int l) { if (--freq[a[l]] == 0) --kinds; };
    assert(max_subarray_length(int(a.size()), can_add, add, remove) == 3);
}
```

### 非負の列で総和が 7 以上の最短区間を探す

```cpp
#include "algorithm/interval/two_pointers.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{2, 3, 1, 2, 4, 3};
    long sum = 0;
    auto add = [&](int r) { sum += a[r]; };
    auto remove = [&](int l) { sum -= a[l]; };
    int len = min_subarray_length(int(a.size()), [&] { return sum >= 7; }, add, remove);
    assert(len == 2);  // 末尾の 4, 3
}
```

### 非負の列で総和が 10 以下の区間を数える

```cpp
#include "algorithm/interval/two_pointers.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{10, 5, 2, 6};
    long sum = 0;
    auto can_add = [&](int r) { return sum + a[r] <= 10; };
    auto add = [&](int r) { sum += a[r]; };
    auto remove = [&](int l) { sum -= a[l]; };
    assert(count_subarrays_max(int(a.size()), can_add, add, remove) == 6);
}
```

### 負の値を含む列で総和が指定範囲に入る区間の個数と最短長

```cpp
#include "algorithm/interval/zero_sum_ranges.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{2, -2, 1};
    assert(count_subarray_sum_in_range(a, 0, 1) == 3);
    assert(min_len_subarray_sum_in_range(a, 0, 0) == 2);
}
```

### 転倒数と最長増加部分列の復元

```cpp
#include "algorithm/sequence/inversion_num.hpp"
#include "algorithm/sequence/lis.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{3, 1, 2, 4};
    assert(inversion_number(a) == 2);
    auto indices = lis_restore(a);
    assert((indices == std::vector<int>{1, 2, 3}));  // 値は 1, 2, 4
}
```

### 長方形の一括加算と領域の総和

```cpp
#include "algorithm/rectangle_sum/cumulative_sum_2D.hpp"
#include <cassert>

int main() {
    Imos2D<> grid(2, 3);
    grid.add(0, 1, 2, 3, 5);  // 行 [0, 2)、列 [1, 3) に 5 を加算
    grid.build();
    auto sums = grid.to_cumulative_sum();
    assert(sums.sum(0, 0, 2, 3) == 20);
}
```

### 絶対誤差の合計を最小にして非減少列に直す（Slope Trick）

[algorithm/dp/slope_trick.hpp](algorithm/dp/slope_trick.hpp) の `SlopeTrick` は初期値が全点で 0 の凸関数を管理します。次の例では、末尾を `x` にしたときの最小コストを `f(x)` とします。直前の値は `x` 以下なので、`prefix_min()` でその最小値を取り、今回の変更コスト `|x - a|` を足します。全体で時間 O(n log(n+2))、空間 O(n) です。

```cpp
#include "algorithm/dp/slope_trick.hpp"
#include <cassert>
#include <initializer_list>

int main() {
    SlopeTrick dp;
    for (long a : {5, 1, 2}) {
        dp.prefix_min();
        dp.add_abs(a);
    }
    assert(dp.min() == 4);  // 例: [1, 1, 2] に直す
    auto [l, r] = dp.argmin();
    assert(l == 2 && r == 2);
    assert(dp.get(3) == 5);  // 末尾を 3 に固定した場合
}
```

前後の差の絶対値を 1 以下にするなら `prefix_min()` を `shift(-1, 1)` に置き換えます。`shift(a, b)` は「現在値 − 直前の値」が a 以上 b 以下となる遷移です。`argmin()` は両端を含み、無限に続く側には `long` の下限・上限を返します。折れ点と取得する値は `long` の範囲内にしてください。`min()`・`argmin()` は O(1)、`get(x)` は全折れ点を走査します。

### 各区間に含まれる値の種類数

`range_distinct` は、配列を変更しない場合の問い合わせをまとめて処理します。区間は 0 始まりの半開区間で、答えは問い合わせ順に並びます。長さ n、問い合わせ数 q に対して時間 O((n+q) log(n+2))、追加空間 O(n+q) です。

```cpp
#include "algorithm/range_query/range_distinct.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{3, 1, 3, 2, 1};
    auto ans = range_distinct(a, {{1, 4}, {0, 3}, {2, 2}});
    assert((ans == std::vector<int>{3, 2, 0}));
}
```

### 各区間の転倒数

`range_inversions` は Mo 法と Fenwick 木で、各半開区間の転倒数をまとめて求めます。等しい値の組は数えません。長さ n、問い合わせ数 q に対して時間 O((n√(q+1)+q) log(n+2) + q log(q+1))、追加空間 O(n+q) です。配列全体を 1 回だけ調べる場合は `inversion_number` が使えます。

```cpp
#include "algorithm/range_query/range_inversions.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{3, 1, 3, 2, 1};
    auto ans = range_inversions(a, {{1, 4}, {0, 5}, {2, 2}});
    assert((ans == std::vector<long>{1, 6, 0}));
}
```

### 区間に含まれない最小の非負整数（mex）

`range_mex` は更新のない整数列について、各区間 `[l, r)` の mex を問い合わせ順に返します。負数は無視し、空区間の答えは 0 です。長さ n、問い合わせ数 q に対して時間 O((n+q) log(n+2))、追加空間 O(n+q) です。

```cpp
#include "algorithm/range_query/range_mex.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{0, 2, 1, 1};
    auto ans = range_mex(a, {{0, 3}, {1, 4}, {2, 2}});
    assert((ans == std::vector<int>{3, 0, 0}));
}
```

### 同じ値が現れる最短間隔を区間ごとに求める

`range_min_equal_distance` は、各区間 `[l, r)` にある同じ値の組 `i < j` のうち最小の `j - i` を返します。組がないときは -1 です。配列は更新せず、答えは問い合わせ順です。長さ n、問い合わせ数 q に対して時間 O((n+q) log(n+2))、追加空間 O(n+q) です。

```cpp
#include "algorithm/range_query/range_min_equal_distance.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{5, 1, 5, 1, 1};
    auto ans = range_min_equal_distance(a, {{0, 4}, {1, 5}, {1, 3}, {3, 3}});
    assert((ans == std::vector<int>{2, 1, -1, -1}));
}
```

### 区間の最頻値とその出現回数を求める

静的な配列への問い合わせを Mo 法でまとめて処理します。同率なら最小の値を選び、その区間内で最初に出る添字を返します。空区間では添字が `-1`、出現回数が `0` です。

```cpp
#include "algorithm/range_query/range_mode.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{4, 2, 4, 2, 3};
    auto ans = range_mode(a, {{0, 4}, {2, 5}, {1, 1}});
    assert(ans[0].index == 1 && a[ans[0].index] == 2 && ans[0].frequency == 2);
    assert(ans[1].index == 3 && ans[1].frequency == 1);
    assert(ans[2].index == -1 && ans[2].frequency == 0);
}
```

### 点代入を挟む区間の種類数

`RangeDistinctEvent<T>::set(p, x)` で 1 要素を代入し、`query(l, r)` でその時点の `[l, r)` に何種類の値があるかを調べます。更新付き Mo 法で一括処理し、問い合わせの答えだけを入力順に返します。空区間は 0 です。値は `T{}` で初期化でき、`<` で比較できるものを使います。列長と操作数の和を N として時間 O(N^(5/3))、追加空間 O(N) です。代入がなければ `range_distinct` が高速です。

```cpp
#include "algorithm/range_query/range_distinct_with_updates.hpp"
#include <cassert>
#include <vector>

int main() {
    using E = RangeDistinctEvent<int>;
    std::vector<int> a{2, 5, 2};
    auto ans = range_distinct_with_updates(a, {
        E::query(0, 3), E::set(1, 2), E::query(0, 3),
        E::set(2, 9), E::query(1, 3), E::query(2, 2)
    });
    assert((ans == std::vector<int>{2, 1, 2, 0}));
}
```

### 区間内で k 回以上現れる値の種類数を数える

`range_count_at_least(a, queries, k)` は、各半開区間 `[l, r)` で出現回数が `k` 以上の値が何種類あるかを入力順に返します。`k` は全区間共通の正整数です。各値について右から `k` 番目の出現位置を Fenwick 木で管理し、時間 `O((n+q) log(n+2))`、追加空間 `O(n+q)` で一括処理します。

```cpp
#include "algorithm/range_query/range_count_at_least.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    std::vector<int> a{3, 1, 3, 1, 3, 2};
    std::vector<std::pair<int, int>> q{{0, 6}, {2, 5}, {1, 1}};
    auto twice = range_count_at_least(a, q, 2);
    auto thrice = range_count_at_least(a, q, 3);
    assert((twice == std::vector<int>{2, 1, 0}));
    assert(twice[0] - thrice[0] == 1);  // 全体でちょうど 2 回現れるのは 1 だけ
}
```

### 区間内の部分集合で XOR の最大値を求める

`range_max_subset_xor(a, queries)` は、各 `{l, r, seed}` に対して `[l, r)` から好きな個数の要素を選び、`seed` と合わせた XOR の最大値を入力順に返します。`seed` は省略すると 0 です。空区間では `seed` をそのまま返します。

値と初期値は同じ整数型の非負値で、`std::uint64_t` なら最上位ビットも使えます。位置付きの XOR 基底を更新しながら右端を走査します。符号を除くビット数を B とすると、時間 `O((n+q+1)B)`、追加空間 `O(n+q+B)` です。

```cpp
#include "algorithm/range_query/range_max_subset_xor.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{3, 5, 6};
    auto ans = range_max_subset_xor(a, {{0, 2}, {1, 3, 1}, {2, 2, 9}});
    assert((ans == std::vector<int>{6, 7, 9}));  // 3 ^ 5, 1 ^ 6, 9
}
```

### 長さを指定して増加部分列を数える

最長に限らず、長さがちょうど `k` の部分列を数えます。値が同じでも選んだ位置が異なれば別の部分列です。個数が大きいときはテンプレート引数に剰余型を指定できます。

```cpp
#include "algorithm/sequence/count_increasing_subsequences.hpp"
#include "math/modular/modint.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{1, 2, 2, 3};
    assert(count_increasing_subsequences(a, 2) == 5);
    assert(count_increasing_subsequences(a, 2, false) == 6);
    assert(count_increasing_subsequences<mint998244353>(a, 3).val() == 2);
}
```

### 共通の更新列に対する並列二分探索

更新の先頭何個で条件を初めて満たすかを、全質問まとめて求めます。各質問の判定は時刻に対して単調である必要があります。初期状態は時刻 0、最後まで満たさなければ -1 です。

```cpp
#include "algorithm/parallel_binary_search.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> add{2, 3, 1}, target{0, 4, 6, 7};
    int sum = 0;
    auto ans = parallel_binary_search(int(add.size()), int(target.size()),
        [&] { sum = 0; },
        [&](int i) { sum += add[i]; },
        [&](int j) { return sum >= target[j]; });
    assert((ans == std::vector<int>{0, 2, 3, -1}));
}
```

### 部分和をビット並列で判定・復元する

非負整数列から各要素を高々 1 回使います。`subset_sum_bitset(a, limit)` は 0 から `limit` までの可否を一括で返し、`subset_sum_restore(a, target)` は和を作る添字を 1 組復元します。

```cpp
#include "algorithm/dp/subset_sum_bitset.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{3, 5, 9};
    auto ok = subset_sum_bitset(a, 12);
    assert(ok[0] && !ok[6] && ok[8] && ok[12]);
    auto [found, ids] = subset_sum_restore(a, 12);
    assert(found && ids == std::vector<int>({0, 2}));
}
```

### 正整数を出し入れしながら部分和を数える

`DynamicSubsetSum<T>(limit)` は多重集合を空から作り、`add(x)`、`erase(x)` で正整数を 1 個ずつ増減します。`count(s)` は和が `s` になる部分集合の個数です。同じ値を持つ要素も区別し、空集合も数えます。和の上限は構築時に指定し、追加・削除は上限に比例、問い合わせは O(1) です。[ABC321 F の使用例](tests/atcoder/abc321_f.cpp)では `mint` で数えます。

```cpp
#include "algorithm/dp/dynamic_subset_sum.hpp"
#include "math/modular/modint.hpp"
#include <cassert>

int main() {
    DynamicSubsetSum<mint> dp(4);
    dp.add(2);
    dp.add(2);
    assert(dp.count(2) == 2 && dp.count(4) == 1);
    dp.erase(2);
    assert(dp.count(4) == 0);
}
```

## 数学

| やりたいこと | ヘッダ | 主な関数・型 |
|---|---|---|
| 固定法・実行時に決める法での計算 | [modint.hpp](math/modular/modint.hpp) | `mint`, `mint1000000007`, `dmint` |
| 998244353 での Montgomery 乗算 | [modint_fast.hpp](math/modular/modint_fast.hpp) | `fps_mint` |
| 組合せ・多項係数・カタラン数 | [combination.hpp](math/combinatorics/combination.hpp) | `Combination`, `PascalCombination` |
| 拡張 GCD・逆元・合同式 | [ext_gcd.hpp](math/integer/ext_gcd.hpp) | `ext_gcd`, `mod_inv`, `linear_congruence`, `crt` |
| 一次式を割って切り捨てた値の和 | [floor_sum.hpp](math/integer/floor_sum.hpp) | `floor_sum` |
| 整数除算の商が一定の区間 | [quotient_ranges.hpp](math/integer/quotient_ranges.hpp) | `for_each_quotient` |
| 素数判定・素因数分解・約数・数論関数 | [prime.hpp](math/prime/prime.hpp) | `PrimeSieve`, `prime::factorize`, `prime::divisor_sum` |
| 半開区間の素数列挙・個数 | [fast_prime_sieve.hpp](math/prime/fast_prime_sieve.hpp) | `segmented_sieve`, `count_primes` |
| 大きな n 以下の素数の個数 | [fast_prime_count.hpp](math/prime/fast_prime_count.hpp) | `prime_pi` |
| 整数の k 乗根・累乗数判定 | [kth_root_integer.hpp](math/power/kth_root_integer.hpp), [perfect_power.hpp](math/power/perfect_power.hpp) | `kth_root_integer`, `is_perfect_power` |
| 平方根・有理数・実数の分数近似 | [stern_brocot_tree.hpp](math/integer/stern_brocot_tree.hpp) | `sqrt_approximation`, `sqrt_bounds`, `limit_denominator`, `stern_brocot_search`, `SternBrocotTree` |
| 等差数列・等比数列の列挙 | [enumerate_sequence.hpp](math/integer/enumerate_sequence.hpp) | `seq::ap_range`, `seq::gp_take` |
| 行列累乗・行列式・階数・連立方程式 | [matrix.hpp](math/linear_algebra/matrix.hpp) | `Matrix<T>` |
| 線形漸化式の第 n 項・係数復元 | [linear_recurrence.hpp](math/polynomial/linear_recurrence.hpp) | `linear_recurrence`, `berlekamp_massey` |
| 線形漸化式の高速な第 n 項・先頭列からの外挿 | [bostan_mori.hpp](math/polynomial/bostan_mori.hpp) | `bostan_mori`, `linear_recurrence_nth`, `infer_linear_recurrence_nth` |
| 多項式の積・数論変換 | [convolution.hpp](math/convolution/convolution.hpp) | `convolution`, `ntt` |
| OR・AND・XOR 畳み込み、集合のゼータ変換 | [bitwise_convolution.hpp](math/convolution/bitwise_convolution.hpp) | `or_convolution`, `and_convolution`, `xor_convolution` |
| 互いに素な部分集合への分割を数え上げる畳み込み | [subset_convolution.hpp](math/convolution/subset_convolution.hpp) | `subset_convolution` |
| XOR 基底・部分集合 XOR の最大化 | [xor_basis.hpp](math/linear_algebra/xor_basis.hpp) | `XorBasis64` |
| 合同式の離散対数 | [discrete_log.hpp](math/modular/discrete_log.hpp) | `discrete_log` |
| 連続整数点からの多項式補間 | [interpolate_consecutive.hpp](math/polynomial/interpolate_consecutive.hpp) | `interpolate_consecutive` |
| 素数法での平方根 | [mod_sqrt.hpp](math/modular/mod_sqrt.hpp) | `mod_sqrt` |
| GF(2)上の連立一次方程式 | [solve_gf2.hpp](math/linear_algebra/solve_gf2.hpp) | `solve_gf2` |
| 約数・倍数変換、GCD・LCM畳み込み | [divisor_convolution.hpp](math/convolution/divisor_convolution.hpp) | `gcd_convolution` |
| 多項式 f(x+c) の係数 | [taylor_shift.hpp](math/polynomial/taylor_shift.hpp) | `taylor_shift` |
| 剰余がしきい値未満になる個数 | [count_mod_less.hpp](math/integer/count_mod_less.hpp) | `count_mod_less` |
| 合同式の乗法位数 | [multiplicative_order.hpp](math/modular/multiplicative_order.hpp) | `multiplicative_order` |
| 巨大な周期を扱う中国剰余定理（指定した法で出力） | [crt_mod.hpp](math/modular/crt_mod.hpp) | `crt_mod` |
| オイラーのトーシェント関数の総和 | [summatory_totient.hpp](math/prime/summatory_totient.hpp) | `summatory_totient` |
| 大きな n の組合せを合成数の法で計算 | [composite_binomial.hpp](math/combinatorics/composite_binomial.hpp) | `CompositeBinomial` |
| 長方形内の一次不定方程式の整数解数 | [count_diophantine.hpp](math/integer/count_diophantine.hpp) | `count_diophantine` |
| 形式的冪級数の逆元・対数・指数・整数べき・平方根 | [formal_power_series.hpp](math/polynomial/formal_power_series.hpp) | `fps_inv`, `fps_log`, `fps_exp`, `fps_pow`, `fps_sqrt` |
| 任意の法での畳み込み | [convolution_mod.hpp](math/convolution/convolution_mod.hpp) | `convolution_mod` |
| 凸・凹な列の min-plus 畳み込み | [min_plus_convolution.hpp](math/convolution/min_plus_convolution.hpp) | `min_plus_convolution_convex_arbitrary / convex_convex / concave_arbitrary` |
| 多点評価・多項式補間（法 998244353） | [multipoint_evaluation.hpp](math/polynomial/multipoint_evaluation.hpp) | `multipoint_evaluation / polynomial_interpolation` |
| 多項式の商と余り（法 998244353） | [polynomial_division.hpp](math/polynomial/polynomial_division.hpp) | `polynomial_divmod` |

### 法と組合せの選び方

`mint` の法は 998244353 です。高速版だけを読み込んで `mint` と書いていたコードでは、型名を `fps_mint` に変更してください。両ヘッダを同時に使えます。動的な法は値や階乗表を作る前に設定し、使用中は変更しません。

素数法 p で n < p なら `C`、min(k, n-k) が小さく p 未満なら `C_large`、p 自体が小さいときは `C_lucas` が使えます。`C_lucas` の階乗表は最大 p 要素です。小さい n で法が合成数なら `PascalCombination` を使えます。

```cpp
#include "math/combinatorics/combination.hpp"
#include "math/modular/modint_fast.hpp"
#include <cassert>

int main() {
    Combination<mint> comb;
    assert(comb.C(5, 2) == 10);
    assert(comb.multinomial({2, 1, 2}) == 30);
    assert(comb.C_large(1'000'000'000'000L, 1) == mint(1'000'000'000'000L));
    Combination<StaticModInt<7>> small;
    assert(small.C_lucas(10, 8) == 3);
    dmint::set_mod(12);
    PascalCombination<dmint> table(10);
    assert(table.C(10, 2) == 9);
    assert(fps_mint(2).inv().val() == mint(2).inv().val());
}
```

### 合同式を解く

解は最小非負解と周期の組です。法が互いに素でなくても使えます。解なしは `{-1, 0}`、空の連立合同式は `{0, 1}` です。法の最小公倍数が `long` に収まることが条件です。

```cpp
#include "math/integer/ext_gcd.hpp"
#include <cassert>

int main() {
    assert(mod_inv(3, 11) == 4 && mod_inv(6, 9) == -1);
    auto [x, period] = linear_congruence(6, 8, 14);  // 6x ≡ 8 (mod 14)
    assert(x == 6 && period == 7);
    auto [r, m] = crt({2, 4}, {6, 8});  // x ≡ 2 (mod 6), x ≡ 4 (mod 8)
    assert(r == 20 && m == 24);
    assert(crt({0, 1}, {2, 4}).first == -1);
}
```

### 切り捨ての和と商が一定の区間

```cpp
#include "math/integer/floor_sum.hpp"
#include "math/integer/quotient_ranges.hpp"
#include <cassert>

int main() {
    // i = 0, 1, 2, 3 について floor((6i+3)/10) を足す
    assert(floor_sum(4, 10, 6, 3) == 3);
    assert(floor_sum(3, 2, -1, 0) == -2);
    long sum = 0;
    for_each_quotient(10, [&](long l, long r, long q) {
        sum += (r - l) * q;  // [l, r) の全 i で 10/i == q
    });
    assert(sum == 27);
}
```

### 分母の上限を指定して平方根を近似する

`sqrt_approximation(n, m)` は、`1 <= q <= m` の範囲で `|√n - p/q|` が最小になる既約分数を `{p, q}` で返します。平方根を浮動小数点数に変換せず、Stern–Brocot 木の同じ向きへの移動を連分数でまとめます。時間 O(log(n+2) + log(m+1))、追加空間 O(1) です。

```cpp
#include "math/integer/stern_brocot_tree.hpp"
#include <cassert>
#include <utility>

int main() {
    auto [p, q] = sqrt_approximation(2, 100);
    assert(p == 140 && q == 99);

    auto [lo, hi] = sqrt_bounds(2, 10);
    assert((lo == std::pair{7L, 5L}));   // √2 以下で最大
    assert((hi == std::pair{10L, 7L}));  // √2 以上で最小
    assert(sqrt_approximation(2, 10) == lo);
    assert((sqrt_approximation(49, 10) == std::pair{7L, 1L}));
}
```

`n >= 0`、`m >= 1` が必要です。既定の分母上限は 1,000,000 です。分子が `long` を超え得るときは `sqrt_approximation<__int128_t>(n, m)` や `sqrt_bounds<__int128_t>(n, m)` を使います。分母はどちらも `long` です。

### 有理数や実数に近い分数を求める

Python の `Fraction.limit_denominator` と同様に、同じ誤差なら分母が小さい方、それも同じなら値が小さい方を選びます。整数の比は `limit_denominator(分子, 分母, 上限)` または `limit_denominator({分子, 分母}, 上限)` と書けます。実数版は渡された `long double` の二進値を近似します。

```cpp
#include "math/integer/stern_brocot_tree.hpp"
#include <cassert>
#include <numbers>
#include <utility>

int main() {
    auto a = limit_denominator(314159265, 100000000, 1000);
    assert((a == std::pair{355L, 113L}));
    assert((limit_denominator({-1, 2}, 1) == std::pair{-1L, 1L}));
    assert((limit_denominator(std::numbers::pi_v<long double>, 10) == std::pair{22L, 7L}));
}
```

### 独自の比較関数で分数を探索する

`stern_brocot_search(m, compare)` は、分母が `1` 以上 `m` 以下の非負の既約分数から、目標値以下で最大の `lo` と目標値以上で最小の `hi` を返します。どちらも `{分子, 分母}` です。目標値と完全に一致する分数があれば `lo == hi` になります。

目標値を直接計算できなくても、候補 `p/q` との大小を判定できれば使えます。`compare(p, q)` は次の表に従って符号を返します。差の値をそのまま返せるので、`-1` や `1` にそろえる必要はありません。

| 候補と目標値の関係 | 戻り値 | 目標が √2 のとき |
|---|---|---|
| 候補が小さい | 負 | p² − 2q² < 0 |
| 一致する | 0 | p² − 2q² = 0 |
| 候補が大きい | 正 | p² − 2q² > 0 |

#### √2 を挟む分数を求める

非負の分数では `p/q < √2` と `p² < 2q²` が同値です。整数のまま比較できるので、平方根の丸め誤差が入りません。

```cpp
#include "math/integer/stern_brocot_tree.hpp"
#include <cassert>
#include <cstdint>
#include <utility>

int main() {
    auto compare = [](long p, long q) {
        return __int128_t(p) * p - __int128_t(2) * q * q;
    };
    auto [lo, hi] = stern_brocot_search(10, compare);
    assert((lo == std::pair{7L, 5L} && hi == std::pair{10L, 7L}));

    // 第 3 引数を指定すると、分子にも上限を付けられる。
    auto [a, b] = stern_brocot_search(100, compare, 100);
    assert((a == std::pair{41L, 29L} && b == std::pair{99L, 70L}));
}
```

`stern_brocot_search(m, compare, max_num)` の分子上限 `max_num` は省略すると `long` の最大値です。上側に候補がない場合、`hi` は正の無限大を表す `{1, 0}` になります。

分母だけに上限がある平方根の問題では、最も近い **1 つ** を求める場合は `sqrt_approximation(n, m)`、上下の **両方** を求める場合は `sqrt_bounds(n, m)` も使えます。

#### 立方根や黄金比に応用する

∛5 には `p³ − 5q³`、黄金比には方程式 `x² − x − 1 = 0` に `x = p/q` を代入して得られる `p² − pq − q²` を使います。候補を小さい順に見たとき、戻り値の符号が負から正へ一度だけ切り替わるようにします。途中の積や差が `__int128_t` に収まる範囲で使ってください。

```cpp
#include "math/integer/stern_brocot_tree.hpp"
#include <cassert>
#include <cstdint>
#include <utility>

int main() {
    long n = 5;
    auto [lo, hi] = stern_brocot_search(100, [n](long p, long q) {
        return __int128_t(p) * p * p - __int128_t(n) * q * q * q;
    });
    assert((lo == std::pair{53L, 31L} && hi == std::pair{171L, 100L}));

    auto [a, b] = stern_brocot_search(100, [](long p, long q) {
        return __int128_t(p) * p - __int128_t(p) * q - __int128_t(q) * q;
    });
    assert((a == std::pair{144L, 89L} && b == std::pair{89L, 55L}));
}
```

### Stern–Brocot 木をたどる

木の移動を自分で指定する場合は `SternBrocotTree` を使います。

```cpp
#include "math/integer/stern_brocot_tree.hpp"
#include <cassert>
#include <cstdint>
#include <utility>

int main() {
    // 分母 10 以下で 3/7 に最も近い上下の分数を、分子 2 以下に制限して求める。
    auto [lo, hi] = stern_brocot_search(10, [](long p, long q) {
        return __int128_t(7) * p - __int128_t(3) * q;
    }, 2);
    assert((lo == std::pair{2L, 5L} && hi == std::pair{1L, 2L}));

    SternBrocotTree tree;  // 根は 1/1
    tree.go_right(2);      // 3/1
    tree.go_left(3);       // 9/4
    assert((tree.value() == std::pair{9L, 4L}));
}
```

### 素因数分解・約数・数論関数

上限が小さく問い合わせが多いときは `PrimeSieve`、大きな整数を単発で扱うときは `prime::` の関数を使えます。

```cpp
#include "math/prime/prime.hpp"
#include <cassert>

int main() {
    PrimeSieve sieve(100);
    auto phi = sieve.totient_table();
    auto mu = sieve.mobius_table();
    assert(phi[12] == 4 && mu[12] == 0 && mu[30] == -1);
    assert(prime::divisor_count(12) == 6 && prime::divisor_sum(12) == 28);
    assert(prime::factorize(1'000'000'007L * 13).size() == 2);
}
```

### 行列累乗と連立一次方程式

`rank`・`det`・`solve` には素数法の ModInt など、正確に除算できる型を使います。`solve` は解が複数あるとき自由変数を 0 にして 1 つ返します。

```cpp
#include "math/linear_algebra/matrix.hpp"
#include "math/modular/modint.hpp"
#include <cassert>

int main() {
    Matrix<mint> a{{1, 1}, {1, 0}};
    assert(a.pow(10)[0][1] == 55);
    assert(a.rank() == 2 && a.det() == -1);
    auto [ok, x] = a.solve({5, 3});
    assert(ok && x[0] == 3 && x[1] == 2);
}
```

### 線形漸化式の第 n 項を求める

係数は直前の項から順に並べます。次数 k のとき第 n 項を O(k² log(n+2)) で求められます。係数が未知で次数が高々 k と分かる場合は、先頭 2k 項から `berlekamp_massey` で復元できます。

```cpp
#include "math/polynomial/linear_recurrence.hpp"
#include "math/modular/modint.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<mint> a{0, 1, 1, 2, 3, 5, 8, 13};
    auto c = berlekamp_massey(a);
    assert((c == std::vector<mint>{1, 1}));
    assert(linear_recurrence({0, 1}, c, 10) == 55);
}
```

### ボスタン–モリ法で遠い項を求める

法が `998244353` なら、次数 d の漸化式の第 n 項を、畳み込みを使って O(d log(d+2) log(n+2)) で求められます。添字は 0 始まりです。係数が未知なら `infer_linear_recurrence_nth` がベルレカンプ–マッセイ法で推定します。真の次数が高々 d なら先頭 2d 項で復元できますが、十分な項がないと外挿は保証されません。別の法や除算を使えない型で係数が既知なら、上の `linear_recurrence` を使えます。

```cpp
#include "math/polynomial/bostan_mori.hpp"
#include <cassert>

int main() {
    // a[i] = a[i-1] + a[i-2]、a[0] = 0、a[1] = 1。
    assert(linear_recurrence_nth({0, 1}, {1, 1}, 10) == 55);
    assert(infer_linear_recurrence_nth({0, 1, 1, 2}, 10) == 55);
    // 生成関数 x / (1 - x - x^2) の x^10 の係数を直接求める。
    assert(bostan_mori({0, 1}, {1, -1, -1}, 10) == 55);
}
```

### 多項式とビット演算の畳み込み

`convolution` は添字の和で集計し、法は 998244353、結果は最大 2²³ 項です。ビット演算の畳み込みは長さが同じ 2 冪の配列を使い、添字の OR・AND・XOR で集計します。整数では変換途中の値も型に収まるようにしてください。

```cpp
#include "math/convolution/convolution.hpp"
#include "math/convolution/bitwise_convolution.hpp"
#include <cassert>
#include <vector>

int main() {
    assert((convolution({1, 2, 3}, {4, 5}) == std::vector{4, 13, 22, 15}));
    std::vector<long> a{1, 2}, b{3, 4};
    assert((or_convolution(a, b) == std::vector<long>{3, 18}));
    assert((and_convolution(a, b) == std::vector<long>{13, 8}));
    assert((xor_convolution(a, b) == std::vector<long>{11, 10}));
}
```

### 部分集合畳み込み

`subset_convolution(a, b)[s]` は、集合 `s` を重ならない 2 組に分け、片方を `a`、残りを `b` に割り当てた積の総和です。OR 畳み込みと違い、両方に同じビットが立つ組は数えません。空集合は添字 0 です。

```cpp
#include "math/convolution/subset_convolution.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<long> a{1, 2, 3, 4}, b{5, 6, 7, 8};
    auto c = subset_convolution(a, b);
    assert((c == std::vector<long>{5, 16, 22, 60}));
    // c[3] = 1×8 + 2×7 + 3×6 + 4×5
}
```

長さが等しい 2 冪の配列を使います。空配列同士なら空配列を返します。長さを n = 2ᵐ とすると時間 O(n(m+1)²)、追加空間 O(n(m+1))。作業表 2 枚の要素数は合計 (m+2)n です。整数では最終結果だけでなく変換中の和・差・積も型に収まることが必要です。除算はないので、合成数を法とする ModInt も使えます。

### 離散対数の最小非負解を求める

`discrete_log(a, b, m)` は `a^x ≡ b (mod m)` を満たす最小の非負整数を返します。解がなければ `-1` です。正の法なら、底と法が互いに素でなくても使えます。期待時間・追加空間は O(√m) で、大きな法ではメモリに注意してください。

```cpp
#include "math/modular/discrete_log.hpp"
#include <cassert>

int main() {
    assert(discrete_log(2, 8, 12) == 3);   // 2^3 ≡ 8。以降も 4 と 8 を繰り返す
    assert(discrete_log(2, 0, 12) == -1);
    assert(discrete_log(0, 1, 7) == 0);    // 0^0 = 1
}
```

### 連続する整数での値から多項式を補間する

`interpolate_consecutive(y, x)` は `y[i] = f(i)` を満たす次数 `n` 未満の多項式の `f(x)` を求めます。空列なら 0 です。加減乗算は O(n)、除算は高々 1 回、追加空間は O(n) です。`(n-1)!` が可逆な型を使います。素数法 `p` の場合は `n <= p` が条件です。

```cpp
#include "math/polynomial/interpolate_consecutive.hpp"
#include "math/modular/modint.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<mint> y{0, 1, 5, 14};  // f(x) = 1² + 2² + ... + x²
    assert(interpolate_consecutive(y, 10) == 385);
    assert(interpolate_consecutive(y, mint(2)) == 5);
}
```

### 素数を法とする平方根を求める

`mod_sqrt(a, p)` は `x² ≡ a (mod p)` を満たす最小の非負整数を返します。解がない場合は `-1` です。法は素数に限ります。素数判定は行いません。

```cpp
#include "math/modular/mod_sqrt.hpp"
#include <cassert>

int main() {
    assert(mod_sqrt(10, 13) == 6);  // 6 と 7 のうち小さい方
    assert(mod_sqrt(-3, 13) == 6);
    assert(mod_sqrt(2, 13) == -1);
    assert(mod_sqrt(0, 2) == 0);
}
```

### XOR の連立方程式を解く

`solve_gf2(n, a, b)` は、変数の個数を `n`、係数の各行を 01 文字列、右辺を 0 または 1 の配列で受け取ります。行を 64 ビットずつまとめて消去するため、変数が 64 個を超えても使えます。解があるときの解の個数は 2 の `n - rank` 乗です。

```cpp
#include "math/linear_algebra/solve_gf2.hpp"
#include <cassert>
#include <vector>

int main() {
    // x[0] XOR x[1] = 1, x[1] XOR x[2] = 0
    auto [rank, ok, x] = solve_gf2(3, {"110", "011"}, {1, 0});
    assert(rank == 2 && ok);
    assert((x == std::vector<int>{1, 0, 0}));  // 自由変数 x[2] を 0 にした解
    assert(!solve_gf2(1, {"1", "1"}, {0, 1}).solvable);
}
```

### 最大公約数・最小公倍数ごとに積を集計する

正整数 `i` に対する値は `a[i-1]` に置きます。長さは揃え、最小公倍数が長さを超える組は捨てます。約数和・倍数和のゼータ変換は第 2 引数を `true` にすると逆変換になります。いずれも時間 O(n log log(n+3))、追加空間 O(n) です。

```cpp
#include "math/convolution/divisor_convolution.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<long> a(4, 1);  // 1, 2, 3, 4 を各 1 回
    assert((gcd_convolution(a, a) == std::vector<long>{11, 3, 1, 1}));
    assert((lcm_convolution(a, a) == std::vector<long>{1, 3, 3, 5}));
    divisor_zeta_transform(a);
    assert((a == std::vector<long>{1, 2, 2, 3}));  // 約数の個数
    divisor_zeta_transform(a, true);
    multiple_zeta_transform(a);
    assert((a == std::vector<long>{4, 2, 1, 1}));
}
```

### 多項式の変数を平行移動する

`taylor_shift(a, c)` は `f(x+c)` の係数を定数項から順に返します。法は 998244353、入力長は 2²² 以下です。係数と移動量には `int`、`long` または同じ法の ModInt を使えます。時間 O(n log(n+1))、追加空間 O(n) です。

```cpp
#include "math/polynomial/taylor_shift.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{1, 2, 3};  // f(x) = 1 + 2x + 3x²
    auto b = taylor_shift(a, 4);
    assert((b == std::vector<int>{57, 26, 3}));
    assert(taylor_shift(b, -4) == a);
}
```

### 等差数列の剰余が指定範囲に入る個数を数える

`count_mod_less(n, m, a, b, x)` は `0 <= i < n` で `(a*i+b) mod m < x` となる個数を返します。`n >= 0, m > 0` とし、負の値の剰余も `[0, m)` に取ります。時間 O(log(m+1))、追加空間 O(1) です。

```cpp
#include "math/integer/count_mod_less.hpp"
#include <cassert>

int main() {
    // (3*i-1) mod 7 は 6, 2, 5, 1, 4, 0 の順。
    auto f = [](long x) { return count_mod_less(6, 7, 3, -1, x); };
    assert(f(3) == 3);
    assert(f(6) - f(2) == 3);  // [2, 6) に入るのは 2, 5, 4
}
```

### 合同式の乗法位数を求める

`multiplicative_order(a, m)` は `a^k ≡ 1 (mod m)` となる最小の正整数を返します。法は正の整数で、合成数でも使えます。法が 1 なら 1、互いに素でない場合は `-1` です。`m` と `φ(m)` の素因数分解に加え、時間 O(log²(m+1))、追加空間 O(log(m+1)) です。

```cpp
#include "math/modular/multiplicative_order.hpp"
#include <cassert>

int main() {
    assert(multiplicative_order(10, 7) == 6);  // 1/7 の循環節の長さ
    assert(multiplicative_order(-2, 9) == 3);
    assert(multiplicative_order(2, 6) == -1);
}
```

### 巨大な周期の連立合同式（拡張 Garner 法）

`crt_mod(r, m, mod)` は最小非負解と周期をそれぞれ `mod` で割って返します。すべての法は正で、互いに素でなくても構いません。解がなければ `residue == -1`、解があって元の周期が `long` を超えるときだけ `overflow == true` です。法の最大値を M として時間 O(n² log(M+1))、追加空間 O(n)。周期が `long` に収まるなら `crt` の方が高速です。

```cpp
#include "math/modular/crt_mod.hpp"
#include <cassert>

int main() {
    // 最小非負解 20、周期 24 を 10 で割った余り。
    auto [x, period, overflow] = crt_mod({2, 4}, {6, 8}, 10);
    assert(x == 0 && period == 4 && !overflow);
    assert(crt_mod({0, 1}, {2, 4}, 10).residue == -1);
}
```

### オイラー関数の総和

`summatory_totient(n)` は 1 以上 n 以下の φ(i) の総和を `__int128_t` で返します。0 ≤ n ≤ 10¹²。線形篩で小さい範囲を前計算し、残りは n を整数で割った商に絞って求めます。時間・追加空間 O(n^(2/3)+1) で、上限では前計算に約 240 MB 必要です。

```cpp
#include "math/prime/summatory_totient.hpp"
#include <cassert>

int main() {
    assert(summatory_totient(0) == 0);
    assert(summatory_totient(10) == 32);
    assert(summatory_totient(1000000) == 303963552392L);
}
```

### n が大きく法が合成数のときの組合せ

`CompositeBinomial(m)` は正の `int` の法 m で `C(n, k)` を計算します。n が小さい場合の `PascalCombination` と異なり、n は `long` の最大値まで使えます。

m を互いに素な素数冪 q = p^e に分け、S = Σq とすると構築 O(√m+S)、表は約 8S バイト、問い合わせは O(1+Σ(1+log_p(n+1))) です。**大きい素数冪を含む法はメモリに注意**してください。例えば 1,000,000,008 は 8 × 9 × 7 × 109² × 167 で、S は 12,072 です。

```cpp
#include "math/combinatorics/composite_binomial.hpp"
#include <cassert>

int main() {
    CompositeBinomial comb(1'000'000'008);
    assert(comb.C(100, 40) == 603856008);
    assert(comb.C(1'000'000'000'000'000'000L, 37) == 813332016);
    assert(comb.C(3, 4) == 0);
}
```

### 長方形内の一次不定方程式の解の個数

`count_diophantine(a, b, c, xl, xr, yl, yr)` は `ax + by = c` の整数解を `[xl, xr) × [yl, yr)` 内で数えます。係数が両方 0 でも使えます。戻り値は `__uint128_t`、時間 O(log(max(|a|, |b|)+2))、追加空間 O(1) です。

```cpp
#include "math/integer/count_diophantine.hpp"
#include <cassert>

int main() {
    // 2x + 3y = 12 の解は (0, 4), (3, 2), (6, 0)。
    assert(count_diophantine(2, 3, 12, 0, 7, 0, 5) == 3);
    assert(count_diophantine(2, 3, 12, 0, 6, 0, 5) == 2);
    assert(count_diophantine(0, 0, 0, -1, 2, 0, 4) == 12);
}
```

### 形式的冪級数（FPS）

法は `998244353`、係数は定数項から順に並べます。出力は指定した長さの係数列です。逆元は定数項が非零、対数は定数項が 1、指数は定数項が 0 のとき使えます。平方根がなければ `{false, {}}` を返します。

```cpp
#include "math/polynomial/formal_power_series.hpp"
#include <cassert>
#include <vector>

int main() {
    assert((fps_inv({1, -1}, 4) == std::vector<int>{1, 1, 1, 1}));
    assert((fps_exp(fps_log({1, 2}, 4), 4) == std::vector<int>{1, 2, 0, 0}));
    assert((fps_pow({0, 1, 1}, 2, 5) == std::vector<int>{0, 0, 1, 2, 1}));
    auto [ok, root] = fps_sqrt({0, 0, 1, 2, 1}, 5);
    assert(ok && (root == std::vector<int>{0, 1, 1, 0, 0}));
}
```

### 任意の法での畳み込み

`convolution_mod(a, b, mod)` は多項式の積の各係数を `[0, mod)` に直して `std::vector<int>` で返します。係数は `int` または `long` で、負の値も使えます。法は正の `int` なら合成数でもよく、省略時は 1,000,000,007 です。片方が空なら空配列を返します。

結果の長さ `n = |a| + |b| - 1` は 2²⁴ 以下。時間 O(n log(n+1))、追加空間 O(n) です。法が 998244353 で 2²³ 項以内なら専用の `convolution` の方が高速です。

```cpp
#include "math/convolution/convolution_mod.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a = {1, -2, 3}, b = {4, 5};
    assert((convolution_mod(a, b, 12) == std::vector<int>{4, 9, 2, 3}));
    assert((convolution_mod({-1}, {2}) == std::vector<int>{1'000'000'005}));
}
```

### 凸列・凹列の min-plus 畳み込み

`c[k] = min_{i+j=k} (a[i] + b[j])` を求めます。隣接差が広義単調増加なら凸、広義単調減少なら凹です。片方だけが凸・凹なら、その列を第 1 引数にします。

長さを `n, m` として、凸 × 任意は O(n + m log(n+m))、凸 × 凸は O(n+m)、凹 × 任意は O(n + m log(n+1))。どちらかが空なら空配列を返します。出力の長さは `int`、各最小値は `long` に収まる必要があります。

```cpp
#include "math/convolution/min_plus_convolution.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<long> a{3, 0, 1}, b{1, 4, 0, 2};
    assert((min_plus_convolution_convex_arbitrary(a, b) == std::vector<long>{4, 1, 2, 0, 1, 3}));
    assert((min_plus_convolution_convex_convex(a, {2, 0, 1}) == std::vector<long>{5, 2, 0, 1, 2}));
    assert((min_plus_convolution_concave_arbitrary({0, 3, 2}, b) == std::vector<long>{1, 4, 0, 2, 2, 4}));
}
```

### 任意の点での多点評価と多項式補間

`multipoint_evaluation(f, x)` は法 998244353 で各 `f(x[i])` を入力順に返します。評価点は重複しても構いません。逆に、法の下で相異なる n 点での値から `polynomial_interpolation(x, y)` で次数 n 未満の多項式を復元できます。係数は定数項から並び、補間結果は末尾の 0 も含めて n 項です。

係数の個数 m、点数 n はそれぞれ 2²² 以下。評価は時間 O(m log(m+2) + n log²(n+2))、追加空間 O(m + n log(n+2))、補間は m = n の場合と同じ計算量です。

```cpp
#include "math/polynomial/multipoint_evaluation.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> f{1, 2, 3}, x{0, -1, 4};
    auto y = multipoint_evaluation(f, x); // 1 + 2t + 3t²
    assert((y == std::vector<int>{1, 2, 57}));
    assert(polynomial_interpolation(x, y) == f);
}
```

### 多項式の商と余り

`polynomial_divmod(f, g)` は法 998244353 で `f = qg + r`、`deg(r) < deg(g)` となる `{q, r}` を返します。係数は定数項から並べ、除数には零でない多項式を指定します。出力の末尾の 0 は取り除くので、割り切れたかは `r.empty()` で判定できます。

入力はそれぞれ 2²² 項以下。長い方の項数を n として時間 O(n log(n+2))、追加空間 O(n) です。

```cpp
#include "math/polynomial/polynomial_division.hpp"
#include <cassert>
#include <vector>

int main() {
    // 3 + 2x + x² = (1 + x)(1 + x) + 2
    auto [q, r] = polynomial_divmod({3, 2, 1}, {1, 1});
    assert((q == std::vector<int>{1, 1}));
    assert(r == std::vector<int>{2});
    assert(polynomial_divmod({-1, 0, 1}, {1, 1}).second.empty());
}
```

## 文字列

文字位置と長さはバイト単位です。**部分文字列**は連続した区間、**部分列**は順番を保って文字を選んだものです。

| やりたいこと | ヘッダ | 主な関数・型 |
|---|---|---|
| 1 パターンの出現位置・周期 | [kmp.hpp](string/matching/kmp.hpp) | `kmp_search`, `prefix_function`, `minimum_period` |
| 先頭との一致長 | [z_algorithm.hpp](string/matching/z_algorithm.hpp) | `z_algorithm` |
| 複数パターンを一括検索 | [aho_corasick.hpp](string/matching/aho_corasick.hpp) | `AhoCorasick` |
| 単語の追加・削除、接頭辞の個数 | [trie.hpp](string/trie.hpp) | `Trie` |
| 区間の回文判定・最長回文・回文の個数 | [manacher.hpp](string/palindrome/manacher.hpp) | `Manacher`, `manacher` |
| 異なる回文部分文字列・出現回数 | [palindromic_tree.hpp](string/palindrome/palindromic_tree.hpp) | `PalindromicTree` |
| 部分列判定・種類数 | [subsequence.hpp](string/sequence/subsequence.hpp) | `is_subsequence`, `SubsequenceIndex`, `count_distinct_subsequences` |
| 最長共通部分列の長さ・復元 | [lcs.hpp](string/sequence/lcs.hpp) | `lcs_length`, `longest_common_subsequence` |
| 接尾辞の辞書順・最長共通部分文字列 | [suffix_array.hpp](string/suffix/suffix_array.hpp) | `suffix_array`, `lcp_array`, `longest_common_substring` |
| 辞書順最小の巡回シフト | [minimum_rotation.hpp](string/periodicity/minimum_rotation.hpp) | `minimum_rotation_index`, `minimum_rotation` |
| 部分文字列のハッシュ比較・連結 | [rolling_hash.hpp](string/rolling_hash.hpp) | `RollingHash` |
| 文字の一対一の置換で一致するか | [string_isomorphism.hpp](string/string_isomorphism.hpp) | `is_string_isomorphic`, `string_pattern` |
| 挿入・削除・置換の最小回数 | [edit_distance.hpp](string/sequence/edit_distance.hpp) | `edit_distance` |
| Lyndon分解 | [lyndon_factorization.hpp](string/periodicity/lyndon_factorization.hpp) | `lyndon_factorization` |
| 異なる部分文字列・出現回数 | [suffix_automaton.hpp](string/suffix/suffix_automaton.hpp) | `SuffixAutomaton` |
| 接尾辞配列でのパターン検索・LCP | [suffix_array_index.hpp](string/suffix/suffix_array_index.hpp) | `SuffixArrayIndex` |
| ワイルドカード付きの完全一致 | [wildcard_search.hpp](string/matching/wildcard_search.hpp) | `wildcard_search` |
| 編集距離での近似文字列検索 | [approximate_search.hpp](string/matching/approximate_search.hpp) | `approximate_search` |
| 最短の存在しない部分列 | [shortest_absent_subsequence.hpp](string/sequence/shortest_absent_subsequence.hpp) | `shortest_absent_subsequence` |
| 複数文字列に共通する最長部分文字列 | [longest_common_substring_many.hpp](string/suffix/longest_common_substring_many.hpp) | `longest_common_substring_many` |
| 回文への最小分割と区間復元 | [minimum_palindrome_partition.hpp](string/palindrome/minimum_palindrome_partition.hpp) | `minimum_palindrome_partition` |
| 辞書順と長さ別の相異なる部分文字列検索 | [distinct_substring_index.hpp](string/suffix/distinct_substring_index.hpp) | `DistinctSubstringIndex` |
| 極大な繰り返し区間の列挙 | [enumerate_runs.hpp](string/periodicity/enumerate_runs.hpp) | `enumerate_runs` |
| 最長回文部分列の添字を復元 | [longest_palindromic_subsequence.hpp](string/palindrome/longest_palindromic_subsequence.hpp) | `longest_palindromic_subsequence` |
| 各位置で始まる一意な部分文字列の最短長 | [shortest_unique_substring.hpp](string/suffix/shortest_unique_substring.hpp) | `shortest_unique_substring` |

### 重なりを含む出現位置と周期を求める

KMP は本文とパターンの合計長に対して線形時間です。空パターンは末尾も含む全境界に一致します。最小周期は末尾の繰り返しが途中で終わってもよく、空でない文字列を同じブロックに分けられるかは長さが周期で割り切れるかで判定できます。

```cpp
#include "string/matching/kmp.hpp"
#include "string/matching/z_algorithm.hpp"
#include <cassert>
#include <vector>

int main() {
    assert((kmp_search("ababa", "aba") == std::vector{0, 2}));
    assert(minimum_period("ababa") == 2);
    auto z = z_algorithm("ababa");
    assert(z[0] == 5 && z[2] == 3 && z[4] == 1);
}
```

### 複数のパターンを一度に検索する

既定は英小文字です。パターン配列から構築するとすぐ検索できます。個別に `add` した場合は登録後に `build()` を 1 回呼びます。同じパターンを複数回登録しても ID は別です。

```cpp
#include "string/matching/aho_corasick.hpp"
#include <cassert>
#include <vector>

int main() {
    AhoCorasick<> ac({"a", "aba", "ba"});
    assert((ac.count("ababa") == std::vector{3, 2, 2}));
    std::vector<int> starts;
    ac.for_each_match("ababa", [&](int id, int l, int r) {
        if (id == 1 && r - l == 3) starts.push_back(l);
    });
    assert((starts == std::vector{0, 2}));
}
```

### 区間が回文か判定する

Manacher 法で O(n) の前処理後、各問い合わせは O(1) です。`manacher(s)` は文字上と文字間を交互に並べた各中心の最長回文長を返します。

```cpp
#include "string/palindrome/manacher.hpp"
#include <cassert>

int main() {
    Manacher p("abbax");
    assert(p.is_palindrome(0, 4) && !p.is_palindrome(1, 4));
    auto [l, r] = p.longest();
    assert(l == 0 && r == 4);
    assert(p.count() == 7);  // 1 文字が 5 個と bb, abba
}
```

### 部分列の判定・数え上げ・最長共通部分列の復元

1 回の判定には `is_subsequence(探す列, 本文)`、同じ本文に何度も問い合わせる場合は `SubsequenceIndex` を使えます。長さ n, m の 2 列からの LCS 復元は時間 O(nm) で、DP 表は行単位で保持します。

```cpp
#include "string/sequence/lcs.hpp"
#include "string/sequence/subsequence.hpp"
#include <cassert>

int main() {
    assert(is_subsequence("ace", "abcde"));
    SubsequenceIndex index("abcde");
    assert(index.next(1, 'c') == 2 && !index.contains("ca"));
    assert(count_distinct_subsequences("aba", 998244353) == 6);
    assert(count_substrings_containing_subsequence("abc", "ac") == 1);
    assert(lcs_length("abcde", "ace") == 3);
    assert(longest_common_subsequence("abcde", "ace") == "ace");
}
```

### 接尾辞を辞書順に並べて検索する

接尾辞配列は O(n log(n+1))、隣接する接尾辞の一致長は O(n) で構築できます。`suffix_array_range` は空でない接尾辞のうち指定したパターンで始まるものの範囲を返します。

```cpp
#include "string/suffix/suffix_array.hpp"
#include <cassert>
#include <string>
#include <vector>

int main() {
    std::string s = "banana";
    auto sa = suffix_array(s);
    assert((sa == std::vector{5, 3, 1, 0, 4, 2}));
    auto lcp = lcp_array(s, sa);
    assert(lcp[1] == 3);  // "ana" と "anana"
    auto [l, r] = suffix_array_range(s, sa, "ana");
    assert(r - l == 2 && sa[l] == 3 && sa[l + 1] == 1);
    assert(count_distinct_substrings(s) == 15);
    assert(longest_common_substring(s, "ananas") == "anana");
}
```

### 回転や文字の置換で一致する文字列を分類する

```cpp
#include "string/periodicity/minimum_rotation.hpp"
#include "string/string_isomorphism.hpp"
#include <cassert>

int main() {
    assert(minimum_rotation_index("baba") == 1);  // 同率なら最小の位置
    assert(minimum_rotation("bca") == minimum_rotation("cab"));
    assert(is_string_isomorphic("abac", "xyxz"));
    assert(string_pattern("abac") != string_pattern("xyzz"));
}
```

### 部分文字列の比較と連結

`RollingHash` は O(n) で構築し、区間ハッシュの取得と連結は O(1) です。基数は同じ実行内で共通です。比較する区間の長さを揃えてください。ハッシュ衝突の可能性があるため、厳密な出現位置検索には KMP や接尾辞配列を使えます。

```cpp
#include "string/rolling_hash.hpp"
#include <cassert>

int main() {
    RollingHash a("ababa"), b("baba");
    assert(a.get(0, 3) == a.get(2, 5));
    assert(a.lcp(0, 2) == 3 && a.lcp(1, b, 0) == 4);
    assert(a.concat(a.get(0, 1), b.get(0, 4), 4) == a.get(0, 5));
}
```

### 異なる回文部分文字列と出現回数

空でない回文に初出順の ID が付きます。既定は英小文字で、`PalindromicTree<10, '0'>` なら数字列に使えます。文字種数が定数なら 1 文字の追加は償却 O(1)、構築時間・空間は O(n) です。`occurrences()` は回文の種類数に比例する時間で、重なる出現も数えます。集計後も追加できます。

```cpp
#include "string/palindrome/palindromic_tree.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    PalindromicTree t("ababa");
    assert(t.distinct_count() == 5);  // a, b, aba, bab, ababa
    assert((t.occurrences() == std::vector<int>{3, 2, 2, 1, 1}));
    int id = t.longest_suffix();     // ababa
    assert(t.first_occurrence(t.suffix_link(id)) == std::pair(0, 3));  // aba
    t.push_back('b');
    assert(t.length(t.longest_suffix()) == 5);  // babab
}
```

### 文字列を Lyndon 語に分解する

Lyndon 語は、先頭から 1 文字以上削って残る空でない接尾辞のどれよりも辞書順で小さい語です。`lyndon_factorization` は因子が辞書順で前の因子以下になるように分解し、各因子の半開区間を返します。比較は符号なしバイト順で、時間 O(n)、結果を除く追加空間 O(1) です。

```cpp
#include "string/periodicity/lyndon_factorization.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    auto parts = lyndon_factorization("banana");  // b | an | an | a
    using Factors = std::vector<std::pair<int, int>>;
    assert((parts == Factors{{0, 1}, {1, 3}, {3, 5}, {5, 6}}));
}
```

### 末尾に文字を追加しながら部分文字列を検索する

`SuffixAutomaton` は既定で英小文字を扱います。文字種数が定数なら構築時間・空間は O(n)、1 文字の追加は償却 O(1) です。`distinct_count()` は空を除く部分文字列の種類数を O(1) で返します。

```cpp
#include "string/suffix/suffix_automaton.hpp"
#include <cassert>

int main() {
    SuffixAutomaton sam("banana");
    assert(sam.distinct_count() == 15);
    assert(sam.find("ana") == 1);   // 最初の出現位置
    assert(sam.count("ana") == 2);  // 重なる出現も数える
    assert(!sam.contains("anas"));
    sam.push_back('s');
    assert(sam.count("anas") == 1);
}
```

長さ m のパターンの検索は O(m+1) です。ただし、`count` は構築や追加の後に一度だけ O(n+1) の集計が必要なので、出現回数はまとめて問い合わせると効率的です。空パターンは全 n+1 箇所に出現します。

### 任意の 2 位置の LCP とパターンの出現区間

`SuffixArrayIndex` は本文を保持し、接尾辞配列と隣り合う接尾辞の LCP から区間最小値表を作ります。構築時間と空間は O((n+1) log(n+2))。位置を指定する LCP と部分文字列の辞書順比較は O(1)、長さ m のパターン検索は O(m+log(n+2)) です。`sa()` は空の接尾辞を含まず、空パターンの区間は [0, n) です。

```cpp
#include "string/suffix/suffix_array_index.hpp"
#include <cassert>

int main() {
    SuffixArrayIndex index("banana");
    assert(index.lcp(1, 3) == 3);         // anana と ana
    assert(index.compare(1, 4, 3, 6) == 0);
    auto [l, r] = index.equal_range("ana");
    assert(r - l == 2);
    assert(index.sa()[l] == 3 && index.sa()[l + 1] == 1);
}
```

### ワイルドカードを含むパターンの一致位置

`wildcard_search(text, pattern)` は、パターン側の `?` だけを任意の 1 バイトとみなします。第 3 引数で別の記号を指定できます。空パターンなら末尾を含む全境界を返します。

本文長 n とパターン長 m が 0 < m ≤ n のとき、n+m−1 ≤ 2²³ が必要です。各バイトを上下の 4 ビットに分け、固定文字の平方差の総和が両方の桁で 0 か判定します。桁ごとの総和は 225m ≤ 225×2²² < 998244353 なので、畳み込みの法で判定が変わることはありません。時間 O((n+m+1) log(n+m+2))、追加空間 O(n+m+1) です。

```cpp
#include "string/matching/wildcard_search.hpp"
#include <cassert>
#include <vector>

int main() {
    assert((wildcard_search("abacaba", "a?a") == std::vector<int>{0, 2, 4}));
    assert((wildcard_search("a?ax", "a*x", '*') == std::vector<int>{}));
    assert((wildcard_search("a?ax", "a?*", '*') == std::vector<int>{0}));
}
```

### 編集距離を指定して短いパターンを近似検索する

`approximate_search(text, pattern, k)` は、パターンから挿入・削除・置換を合計 `k` 回以内で行って作れる部分文字列の**右端**を返します。開始位置が複数あっても、同じ右端は 1 回だけ返します。長さ 64 バイト以下のパターン用で、本文長に対して線形時間です。空区間も対象です。

```cpp
#include "string/matching/approximate_search.hpp"
#include <cassert>
#include <vector>

int main() {
    // 右端 4 なら [2, 4) の "ab"、右端 8 なら [5, 8) の "axc" が該当。
    auto ends = approximate_search("xxabcaxc", "abc", 1);
    assert((ends == std::vector<int>{4, 5, 6, 8}));
}
```

### 部分列として現れない最短の文字列を求める

`shortest_absent_subsequence(text, alphabet)` は、本文から文字を飛ばしながら読んでも作れない最短の語を返します。同じ長さなら、指定した文字順で辞書順最小のものを選びます。文字集合は空でなく、重複のないバイト列です。省略時は英小文字を使います。時間は本文長に対して線形です。

```cpp
#include "string/sequence/shortest_absent_subsequence.hpp"
#include <cassert>

int main() {
    // aa, ab, ba は読めるが bb は読めない。
    assert(shortest_absent_subsequence("aba", "ab") == "bb");
    assert(shortest_absent_subsequence("abc") == "d");
}
```

### 複数の文字列に共通する最長の部分文字列を探す

`longest_common_substring_many(texts)` は、全ての入力に**連続して**現れる最長の文字列の長さと、各入力での開始位置を返します。2 本だけで文字列そのものが欲しい場合は `longest_common_substring(s, t)` が使えます。全入力の長さの和に本数を加えた値を `N` として、時間は `O(N log(N+1))`、空間は `O(N)` です。

```cpp
#include "string/suffix/longest_common_substring_many.hpp"
#include <cassert>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> texts{"banana", "ananas", "canary"};
    auto [len, pos] = longest_common_substring_many(texts);
    assert(len == 3);
    for (int i = 0; i < 3; ++i) assert(texts[i].substr(pos[i], len) == "ana");
}
```

### 最少個の回文に分ける

`minimum_palindrome_partition(s)` は、元の文字列を覆う回文の区間 `[l, r)` を左から順に返します。最小個数は戻り値の `size()` です。既定の文字集合は英小文字で、任意のバイト列には `<256, 0>` を指定します。回文木で長さの差が等しい接尾辞をまとめるため、文字集合が固定なら時間は `O(n log(n+1))`、空間は `O(n)` です。

```cpp
#include "string/palindrome/minimum_palindrome_partition.hpp"
#include <cassert>
#include <string>

int main() {
    std::string s = "abacddc";
    auto parts = minimum_palindrome_partition(s);
    assert(parts.size() == 2);  // "aba" + "cddc"
    auto [l, r] = parts[1];
    assert(s.substr(l, r - l) == "cddc");
    assert(minimum_palindrome_partition("").empty());
}
```

### 辞書順で k 番目の異なる部分文字列を探す

`DistinctSubstringIndex(s)` は、空でない部分文字列の重複を除いて辞書順に並べます。`kth(k)` は 0 始まりの順位に対応する元の区間 `[l, r)` を 1 つ返し、範囲外なら `{-1, -1}` を返します。構築は `O(n log(n+1))`、1 回の検索は `O(log(n+2))`、長さごとの種類数の取得は `O(n+1)` です。

```cpp
#include "string/suffix/distinct_substring_index.hpp"

#include <cassert>
#include <string>
#include <vector>

int main() {
    std::string s = "aba";
    DistinctSubstringIndex index(s);
    assert(index.size() == 5); // "a", "ab", "aba", "b", "ba"
    auto [l, r] = index.kth(2);
    assert(s.substr(l, r - l) == "aba");
    assert((index.count_by_length() == std::vector<int>{0, 2, 2, 1}));
}
```

### 極大な繰り返し区間を列挙する

`enumerate_runs(s)` は、最小周期 `p` のまま左右に延ばせず、長さが `2p` 以上ある区間 `[l, r)` を `{p, l, r}` の辞書順で返します。長さが周期の整数倍でなくても対象です。時間・追加空間は `O((n+1) log(n+2))` です。

```cpp
#include "string/periodicity/enumerate_runs.hpp"

#include <array>
#include <cassert>
#include <vector>

int main() {
    // 周期 1 の "xx" と、周期 2 の "ababa"。
    auto runs = enumerate_runs("ababaxx");
    assert((runs == std::vector<std::array<int, 3>>{{1, 5, 7}, {2, 0, 5}}));
}
```

### 連続とは限らない最長回文部分列の復元

文字をいくつか飛ばして作れる最長の回文の添字を返します。時間・追加空間は O(n²) で、復元用の表は 1 組の添字につき 1 ビットです。

```cpp
#include "string/palindrome/longest_palindromic_subsequence.hpp"
#include <cassert>
#include <string>

int main() {
    std::string s = "bbbab", t;
    for (int i : longest_palindromic_subsequence(s)) t += s[i];
    assert(t == "bbbb");
}
```

### 各位置から始まる一意な部分文字列の最短長

`shortest_unique_substring(s)[i]` は、位置 i から何文字取れば他の位置と区別できるかを返します。末尾まで取っても他で出現するなら -1 です。時間 O(n log(n+1))、追加空間 O(n) です。

```cpp
#include "string/suffix/shortest_unique_substring.hpp"
#include <cassert>
#include <vector>

int main() {
    auto len = shortest_unique_substring("banana");
    // 位置 1 の "ana" は位置 3 にも現れ、"anan" は一意。
    assert((len == std::vector<int>{1, 4, 3, -1, -1, -1}));
}
```
