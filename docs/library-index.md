# ヘッダ・機能一覧

[トップに戻る](../README.md) · [AtCoder の使用例を分野から探す](../tests/atcoder/README.md)

やりたい操作から分野を選び、**ヘッダ名**から実装、**使用例**から使い方や解答コードを開けます。名前が分かるときはページ内検索（Ctrl+F / ⌘F）で `セグ木`、`RMQ`、`subtree_range` などを探してください。

[配列と集合](#section-data-structures) · [グラフと木](#section-graphs) · [平面幾何](#section-geometry) · [格子グラフ](#section-grid-graph) · [文字グリッド](#section-grid-tiling) · [列・DP・区間クエリ](#section-sequences) · [数学](#section-math) · [文字列](#section-strings) · [ユーティリティ](#section-utilities) · [ヒューリスティック（AHC）](#section-heuristic)

- **区間**：[和・最小値・更新](#ds-range) · [k 番目・集合](#ds-order) · [矩形](#ds-rectangle) · [種類数・mex・転倒数](#seq-query)
- **グラフ**：[最短路](#graph-distance) · [Union-Find](#ds-unionfind) · [強連結成分](#graph-components) · [フロー](#graph-flow) · [木・パス](#graph-trees)
- **数学**：[組合せ](#math-count) · [素数・約数](#math-primes) · [行列・漸化式](#math-matrix) · [畳み込み](#math-convolution) · [多項式・FPS](#math-polynomial)

<a name="section-data-structures"></a>

## 配列と集合

[説明と使用例をまとめて読む](data-structures.md)

[区間和・最小値・セグ木](#ds-range) · [順位・頻度・集合・ハッシュ](#ds-order) · [Union-Find・連結判定](#ds-unionfind) · [二次元配列・矩形](#ds-rectangle) · [直線・線分の最小値](#ds-line)

<a name="ds-range"></a>

### 区間和・最小値・セグ木

- **一点に足して区間の合計を読む** → `FenwickTree`（[ABC442 D](../tests/atcoder/abc442_d.cpp)）。**左から k 番目の空き位置**も、空き＝1・使用済み＝0 として `lower_bound(k)` で探せます（[ABC392 F](../tests/atcoder/abc392_f.cpp)）。
- **区間の最小値を読む** → 更新なしなら `SparseMin`、一点代入なら `RangeMin`、区間全体に加算するなら [`RangeAddMin` の使用例](../tests/library_checker/range_add_range_min.cpp)。
- **区間に足した後で値を読む** → 一点だけなら `DualRangeAdd`（[ABC340 E](../tests/atcoder/abc340_e.cpp)）、区間の合計なら [`RangeAddSum` の使用例](data-structures.md#example-lazy-segtree)。

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 一点加算・区間和・非負列での累積和の境界探索（BIT） | [fenwick_tree.hpp](../data_structure/fenwick_tree.hpp) | `FenwickTree`, `FenwickTree::lower_bound` | [一点加算と区間和（Fenwick 木）](data-structures.md#example-fenwick-tree) / [ABC392 F](../tests/atcoder/abc392_f.cpp) / [ABC341 E](../tests/atcoder/abc341_e.cpp) / [ABC442 D](../tests/atcoder/abc442_d.cpp) / [ABC461 E](../tests/atcoder/abc461_e.cpp) / [ABC439 F](../tests/atcoder/abc439_f.cpp) / [ABC432 E](../tests/atcoder/abc432_e.cpp) / [ABC384 G](../tests/atcoder/abc384_g.cpp) / [ARC197 C](../tests/atcoder/arc197_c.cpp) |
| 更新なしの区間最小値（RMQ）・区間最大値・GCD | [sparse_table.hpp](../data_structure/sparse_table.hpp) | `SparseTable`, `SparseMin`, `SparseMax`, `SparseGcd` | [更新のない配列で区間積を求める](data-structures.md#example-sparse-table) / [ABC254 F](../tests/atcoder/abc254_f.cpp) / [ABC352 D](../tests/atcoder/abc352_d.cpp) |
| 更新なしの列で結合的な演算の区間積 | [disjoint_sparse_table.hpp](../data_structure/disjoint_sparse_table.hpp) | `DisjointSparseTable`, `MonoidDisjointSparseTable` | [更新のない配列で区間積を求める](data-structures.md#example-sparse-table) |
| 定番モノイド（和・最小・最大・GCD・XOR・AND・OR、単位元込み） | [monoid.hpp](../data_structure/monoid.hpp) | `monoid::Sum`, `monoid::Min`, `monoid::Max`, `monoid::Gcd`, `monoid::Xor`, `monoid::And`, `monoid::Or` | [自分で op や e を書かずに使う](data-structures.md#example-standard-monoids) |
| 加算・下限・上限の写像を順番に合成 | [add_clamp.hpp](../data_structure/add_clamp.hpp) | `monoid::AddClamp` | [ABC467 F](../tests/atcoder/abc467_f.cpp) / [ABC196 E](../tests/atcoder/abc196_e.cpp) |
| 一点更新・区間積・境界探索（セグ木の `max_right`・`min_left`） | [segtree.hpp](../data_structure/segtree/segtree.hpp) | `SegTree`, `RangeMin`, `RangeMax`, `RangeSum`, `RangeGcd`, `RangeXor`, `RangeAnd`, `RangeOr`, `MonoidSegTree` | [一点更新と区間最小値（セグメント木）](data-structures.md#example-segtree) / [ABC484 F](../tests/atcoder/abc484_f.cpp) / [ABC294 G](../tests/atcoder/abc294_g.cpp) / [ABC339 E](../tests/atcoder/abc339_e.cpp) / [ABC331 F](../tests/atcoder/abc331_f.cpp) / [ABC368 G（`RangeMax::first_at_least` でしきい値以上の最初の位置）](../tests/atcoder/abc368_g.cpp) / [ABC405 F](../tests/atcoder/abc405_f.cpp) / [AWC0231 E](../tests/atcoder/awc0231_e.cpp) |
| 区間最小・区間最大の位置、最大部分配列和、関数合成、括弧列 | [applied_segtree.hpp](../data_structure/segtree/applied_segtree.hpp) | `RangeArgMin`, `RangeArgMax`, `RangeMaxSubarraySum`, `RangeAffine`, `RangeBracket` | [ABC476 E](../tests/atcoder/abc476_e.cpp) / [ABC223 F](../tests/atcoder/abc223_f.cpp) / [CF 380C](../tests/codeforces/cf380c.cpp) |
| 区間更新（加算・代入）と区間和・区間最小・区間最大・しきい値探索（遅延セグ木） | [lazy_segtree.hpp](../data_structure/segtree/lazy_segtree.hpp) | `LazySegTree`, `RangeAddSum`, `RangeAddMin`, `RangeAddMax`, `RangeUpdateSum`, `RangeUpdateMin`, `RangeUpdateMax`, `RangeAffineSum`, `first_at_least`, `first_at_most` | [区間加算と区間和（遅延セグメント木）](data-structures.md#example-lazy-segtree) / [ABC389 F（`first_at_least` で区間の両端を探す）](../tests/atcoder/abc389_f.cpp) / [ABC441 G](../tests/atcoder/abc441_g.cpp) / [ABC382 F](../tests/atcoder/abc382_f.cpp) / [ABC332 F](../tests/atcoder/abc332_f.cpp) / [ABC450 F](../tests/atcoder/abc450_f.cpp) / [ABC480 G](../tests/atcoder/abc480_g.cpp) / [ABC360 F](../tests/atcoder/abc360_f.cpp) / [EDPC W](../tests/atcoder/dp_w.cpp) |
| 区間更新・一点取得（双対セグ木） | [dual_segtree.hpp](../data_structure/segtree/dual_segtree.hpp) | `DualSegTree`, `DualRangeAdd` | [区間に写像を作用させて一点の値を読む（双対セグメント木）](data-structures.md#example-dual-segtree) / [ABC340 E](../tests/atcoder/abc340_e.cpp) / [ARC068 E](../tests/atcoder/arc068_c.cpp) |
| 区間 chmin・chmax と加算・総和（セグ木 Beats） | [segtree_beats.hpp](../data_structure/segtree/segtree_beats.hpp) | `SegTreeBeats` | [区間の上限・下限を変更しながら和を求める（Segment Tree Beats）](data-structures.md#example-segtree-beats) |
| 大きな座標範囲での一点更新・区間積（動的セグ木） | [sparse_segtree.hpp](../data_structure/segtree/sparse_segtree.hpp) | `SparseSegTree`, `SparseRangeSum`, `MonoidSparseSegTree` | [未知の座標に点を追加しながら区間積を求める（動的セグメント木）](data-structures.md#example-sparse-segtree) / [ABC371 D](../tests/atcoder/abc371_d.cpp) / [ABC403 G](../tests/atcoder/abc403_g.cpp) |
| 過去の版を残す一点更新・区間積（永続セグ木） | [persistent_segtree.hpp](../data_structure/segtree/persistent_segtree.hpp) | `PersistentSegTree`, `PersistentRangeSum`, `MonoidPersistentSegTree` | [過去の版を残して一点更新・区間積を求める](data-structures.md#example-persistent-segtree) / [ABC253 F](../tests/atcoder/abc253_f.cpp) / [ABC453 G](../tests/atcoder/abc453_g.cpp) |
| 過去の版を残す区間更新・コピー・区間積（永続遅延セグ木） | [persistent_lazy_segtree.hpp](../data_structure/segtree/persistent_lazy_segtree.hpp) | `PersistentLazySegTree` | [過去の版を残して区間更新・区間コピーを行う](data-structures.md#example-persistent-lazy-segtree) |
| 区間 chmax/chmin・個別取り消し・一点取得 | [retroactive_range_extreme.hpp](../data_structure/segtree/retroactive_range_extreme.hpp) | `RetroactiveRangeExtreme` | [区間の最大・最小値更新を任意の順で取り消す](data-structures.md#example-retroactive-range-extreme) / [ABC342 G](../tests/atcoder/abc342_g.cpp) |
| 区間ソート・一点更新・非可換な区間積 | [sortable_segtree.hpp](../data_structure/segtree/sortable_segtree.hpp) | `SortableSegTree` | [区間ソート後の順序で一次関数を合成する](data-structures.md#example-sortable-segtree) / [ABC237 G](../tests/atcoder/abc237_g.cpp) |
| 等差数列の加算 | [arithmetic.hpp](../data_structure/segtree/arithmetic.hpp) | `RangeArithmetic` | [ABC407 F](../tests/atcoder/abc407_f.cpp) / [ABC256 F](../tests/atcoder/abc256_f.cpp) |
| 添字で重み付けした区間和 | [index_sum.hpp](../data_structure/segtree/index_sum.hpp) | `RangeIndexSum`, `RangeIndexSum::prod_relative_weighted_sum` | [ABC267 C](../tests/atcoder/abc267_c.cpp) |
| 2 列の区間内積 | [inner_product.hpp](../data_structure/segtree/inner_product.hpp) | `RangeInnerProduct` | [ABC357 F](../tests/atcoder/abc357_f.cpp) / [ABC455 F](../tests/atcoder/abc455_f.cpp) |
| 挿入・削除・区間反転・回転・切り貼り・区間積 | [lazy_reversible_treap.hpp](../data_structure/lazy_reversible_treap.hpp) | `LazyReversibleTreap`, `rotate`, `move` | [CSES 2072：区間を切って末尾に貼る](../tests/cses/README.md#2072-cut-and-paste) |
| スライド窓・両端の追加と削除・全体の積（SWAG） | [swag.hpp](../data_structure/swag.hpp) | `AggregateDeque`, `MonoidAggregateDeque` | [Deque の合成例](../tests/library_checker/deque_operate_all_composite.cpp) / [ABC483 D](../tests/atcoder/abc483_d.cpp) / [ABC485 D](../tests/atcoder/abc485_d.cpp) / [ABC456 F](../tests/atcoder/abc456_f.cpp) / [ABC228 F](../tests/atcoder/abc228_f.cpp) |
| 最短費用 DP の固定次元 min-plus 行列・遷移の区間合成 | [min_plus_matrix.hpp](../data_structure/min_plus_matrix.hpp) | `monoid::MinPlusMatrix` | [ABC456 F](../tests/atcoder/abc456_f.cpp) / [ABC445 F](../tests/atcoder/abc445_f.cpp) / [ABC429 F](../tests/atcoder/abc429_f.cpp) |

<a name="ds-order"></a>

### 順位・頻度・集合・ハッシュ

区間の並べ替え一致には `RangeZobristMultiset`、出現回数の偶奇だけを見るなら `RangeZobristXor`。ハッシュ比較ではシードをそろえ、衝突の可能性に注意してください。

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 静的な区間内の k 番目に小さい値・順位・頻度・しきい値未満・以下の個数と重み和（ウェーブレット行列） | [wavelet_matrix.hpp](../data_structure/wavelet_matrix.hpp) | `WaveletMatrix`, `WaveletMatrix::rank`, `kth_smallest`, `kth_largest`, `range_freq`, `count_less_eq`, `sum_less`, `sum_less_eq`, `count_sum_less`, `count_sum_less_eq`, `range_sum` | [しきい値以下の個数・和](data-structures.md#example-wavelet-matrix-sum) / [ABC339 G](../tests/atcoder/abc339_g.cpp) / [ABC248 D](../tests/atcoder/abc248_d.cpp) / [ABC324 G](../tests/atcoder/abc324_g.cpp) / [ABC337 G](../tests/atcoder/abc337_g.cpp) / [ABC449 E](../tests/atcoder/abc449_e.cpp) / [ABC457 E](../tests/atcoder/abc457_e.cpp) / [ABC379 F](../tests/atcoder/abc379_f.cpp) / [ABC438 G](../tests/atcoder/abc438_g.cpp) / [ABC233 Ex](../tests/atcoder/abc233_h.cpp) / [ABC351 F](../tests/atcoder/abc351_f.cpp) |
| 区間の厳密な過半数要素 | [range_majority.hpp](../data_structure/range_majority.hpp) | `RangeMajority` | [区間の過半数を占める値](data-structures.md#example-range-majority) |
| 一点更新・区間の厳密な過半数要素（Majority Voting） | [dynamic_range_majority.hpp](../data_structure/dynamic_range_majority.hpp) | `DynamicRangeMajority` | [一点更新しながら区間の過半数を占める値を求める](data-structures.md#example-dynamic-range-majority) |
| 順位を取得できる集合・多重集合 | [ordered_set.hpp](../data_structure/ordered_set.hpp) | `OrderedSet`, `OrderedMultiset` | [ABC241 D](../tests/atcoder/abc241_d.cpp) / [ABC484 E](../tests/atcoder/abc484_e.cpp) / [ABC217 D](../tests/atcoder/abc217_d.cpp) |
| キーごとの最高点から異なる種類の上位 K 件を選ぶ | [distinct_top_k.hpp](../data_structure/distinct_top_k.hpp) | `monoid::DistinctTopK` | [色や種類が異なる上位 K 件](data-structures.md#example-distinct-top-k) / [ABC447 G](../tests/atcoder/abc447_g.cpp) / [ABC345 E](../tests/atcoder/abc345_e.cpp) / [ABC445 E](../tests/atcoder/abc445_e.cpp) |
| 複数の巨大な列を共有して連結し、指定位置を読む | [concat_dag.hpp](../data_structure/concat_dag.hpp) | `ConcatDag` | [連結した列を展開せずに読む](data-structures.md#example-concat-dag) / [ABC417 G](../tests/atcoder/abc417_g.cpp) |
| 小さい方・大きい方から k 個の和 | [k_smallest_sum.hpp](../data_structure/k_smallest_sum.hpp) | `KSmallestSum`, `KLargestSum`, `replace` | [多重集合の小さい方・大きい方から k 個の和を求める](data-structures.md#example-k-smallest-sum) / [ABC281 E](../tests/atcoder/abc281_e.cpp) / [ABC306 E](../tests/atcoder/abc306_e.cpp) / [ABC314 G](../tests/atcoder/abc314_g.cpp) |
| 座標圧縮・同じ値の個数を一括更新・順位と順位和 | [compressed_multiset.hpp](../data_structure/compressed_multiset.hpp) | `CompressedMultiset` | [使い方](data-structures.md#example-compressed-multiset) / [ABC287 G](../tests/atcoder/abc287_g.cpp) |
| 整数の多重集合・一括 XOR・最小／最大 XOR・XOR がしきい値未満の個数 | [binary_trie.hpp](../data_structure/binary_trie.hpp) | `BinaryTrie`, `count_less` | [整数の多重集合で XOR を最小化する](data-structures.md#example-binary-trie) / [CF 706D](../tests/codeforces/cf706d.cpp) / [CF 817E](../tests/codeforces/cf817e.cpp) / [ABC451 G](../tests/atcoder/abc451_g.cpp) |
| 永続多重集合と版の差のXOR最小・最大 | [persistent_binary_trie.hpp](../data_structure/persistent_binary_trie.hpp) | `PersistentBinaryTrie` | [配列の区間内で XOR の最小値・最大値を求める（永続 Binary Trie）](data-structures.md#example-persistent-binary-trie) / [ABC218 G](../tests/atcoder/abc218_g.cpp) |
| 隣接要素の寄与（差・XOR など）を管理する集合 | [neighbor_contribution_set.hpp](../algorithm/neighbor_contribution_set.hpp) | `NeighborContributionSet`, `NearestNeighborDist`, `AdjacentDiffSq` | [ABC308 G](../tests/atcoder/abc308_g.cpp) |
| 座標の追加・削除と近接成分 | [gap_components.hpp](../data_structure/gap_components.hpp) | `GapComponents` | [一直線上の点を近さでグループ分けする](data-structures.md#example-gap-components) / [ABC356 F](../tests/atcoder/abc356_f.cpp) |
| 区間の挿入・削除・mex | [interval_set.hpp](../data_structure/interval_set.hpp) | `IntervalSet` | [ABC370 D の使用例](../tests/atcoder/abc370_d.cpp) / [ABC411 C](../tests/atcoder/abc411_c.cpp) / [ABC330 E](../tests/atcoder/abc330_e.cpp) / [ABC435 E](../tests/atcoder/abc435_e.cpp) / [ABC465 G](../tests/atcoder/abc465_g.cpp) / [ABC364 F](../tests/atcoder/abc364_f.cpp) |
| 値付き区間の代入・上書き前の区間列挙 | [interval_map.hpp](../data_structure/interval_map.hpp) | `IntervalMap` | [代入前の値を区間ごとに列挙する](data-structures.md#example-interval-map) / [ABC255 Ex](../tests/atcoder/abc255_h.cpp) |
| 区間の被覆長・重なり | [interval_overlap.hpp](../data_structure/interval_overlap.hpp) | `IntervalOverlap`, `intersect_count` | [ABC489 C](../tests/atcoder/abc489_c.cpp)、[ABC355 D](../tests/atcoder/abc355_d.cpp) / [AWC0229 E](../tests/atcoder/awc0229_e.cpp) |
| キー順に走査できる連想配列 | [fast_ordered_map.hpp](../data_structure/fast_ordered_map.hpp) | `FastOrderedMap` | [ABC309 C](../tests/atcoder/abc309_c.cpp) |
| ハッシュ表 | [fast_unordered_map.hpp](../data_structure/fast_unordered_map.hpp) | `FastUnorderedMap` | [ABC483 E](../tests/atcoder/abc483_e.cpp) |
| 集合・多重集合、区間の偶奇と並べ替え一致（Zobrist ハッシュ） | [zobrist_hash.hpp](../algorithm/zobrist_hash.hpp) | `zobrist::ZobristSet`, `zobrist::ZobristMultiset`, `zobrist::RangeZobristXor`, `zobrist::RangeZobristMultiset` | [ABC367 F](../tests/atcoder/abc367_f.cpp) |

<a name="ds-unionfind"></a>

### Union-Find・連結判定

- **人数だけ知りたい** → [`UnionFind::size(v)`](../data_structure/unionfind/unionfind.hpp)。**全成分をまとめて列挙したい** → 同じ型の `groups()`。
- **併合の途中で、指定した頂点と同じ組の全員（1成分）だけ列挙したい** → `EnumerableUnionFind::members(v)`（[第10回PAST H](../tests/atcoder/past202203_h.cpp)）。
- **併合を逆順に取り消したい（ロールバック）** → `UndoUnionFind`。XOR 制約の矛盾判定も戻すなら [`RollbackParityUnionFind` の使用例](data-structures.md#example-rollback-parity-unionfind)。

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 集合の併合・連結判定（DSU）・差分制約・巻き戻し・併合時に成分の情報も集計 | [unionfind.hpp](../data_structure/unionfind/unionfind.hpp) | `UnionFind`, `WeightedUnionFind`, `UndoUnionFind`, `PartiallyPersistentUnionFind`, `UnionFind::merge_with` | [連結判定（Union-Find）](data-structures.md#example-unionfind) / [ABC328 F](../tests/atcoder/abc328_f.cpp) / [ABC214 D](../tests/atcoder/abc214_d.cpp) / [ABC399 C](../tests/atcoder/abc399_c.cpp) / [ABC394 G](../tests/atcoder/abc394_g.cpp) / [ABC373 D](../tests/atcoder/abc373_d.cpp) / [ABC380 E](../tests/atcoder/abc380_e.cpp) / [ABC420 E](../tests/atcoder/abc420_e.cpp) / [CF 2060E](../tests/codeforces/cf2060e.cpp) / [ABC470 F](../tests/atcoder/abc470_f.cpp) / [ABC413 G](../tests/atcoder/abc413_g.cpp) / [ARC115 D](../tests/atcoder/arc115_d.cpp) / [ABC266 F](../tests/atcoder/abc266_f.cpp) / [ABC335 E](../tests/atcoder/abc335_e.cpp) |
| 指定した頂点の連結成分だけ全頂点を列挙 | [enumerable_unionfind.hpp](../data_structure/unionfind/enumerable_unionfind.hpp) | `EnumerableUnionFind::members` | [併合中の連結成分の列挙](data-structures.md#example-enumerable-unionfind) / [第10回PAST H](../tests/atcoder/past202203_h.cpp) |
| 同じ長さの区間どうしで対応する位置を一括併合 | [range_parallel_unionfind.hpp](../data_structure/unionfind/range_parallel_unionfind.hpp) | `RangeParallelUnionFind` | [使い方](data-structures.md#example-range-parallel-unionfind) / [ABC349 G](../tests/atcoder/abc349_g.cpp) / [CF 566D](../tests/codeforces/cf566d.cpp) |
| Union-Find の併合履歴木・Kruskal 再構築木 | [merge_history_tree.hpp](../data_structure/unionfind/merge_history_tree.hpp) | `MergeHistoryTree` | [併合の履歴から木を作る](data-structures.md#example-merge-history-tree) / [ABC314 F](../tests/atcoder/abc314_f.cpp) |
| 非可換群のポテンシャル付き Union-Find（置換・行列） | [group_unionfind.hpp](../data_structure/unionfind/group_unionfind.hpp) | `GroupUnionFind` | [置換や行列の積の制約を追加する](data-structures.md#example-group-unionfind) |
| 過去の連結状態から分岐して併合 | [persistent_unionfind.hpp](../data_structure/unionfind/persistent_unionfind.hpp) | `PersistentUnionFind` | [過去の連結状態から分岐して併合する](data-structures.md#example-persistent-unionfind) |
| 差分制約・矛盾判定・巻き戻し | [rollback_weighted_unionfind.hpp](../data_structure/unionfind/rollback_weighted_unionfind.hpp) | `RollbackWeightedUnionFind` | [差分制約を追加して巻き戻す](data-structures.md#example-rollback-weighted-unionfind) |
| XOR制約、矛盾判定、巻き戻し | [rollback_parity_unionfind.hpp](../data_structure/unionfind/rollback_parity_unionfind.hpp) | `RollbackParityUnionFind` | [XOR 制約の矛盾を調べ、追加前の状態に戻す](data-structures.md#example-rollback-parity-unionfind) / [ABC451 F](../tests/atcoder/abc451_f.cpp) |

<a name="ds-rectangle"></a>

### 二次元配列・矩形

- **盤面の矩形和を読む** → 更新なしなら [`CumulativeSum2D`](sequences.md#example-cumulative-sum-2d)、一点ずつ加算するなら [`FenwickTree2D` の使用例](data-structures.md#example-fenwick-tree-2d)。
- **同じタイルを縦横に繰り返した盤面の矩形和** → 1 枚分で [`PrefixSum2D::periodic_sum`](../tests/atcoder/abc331_d.cpp)。[負の座標](../tests/atcoder/abc354_d.cpp)もそのまま指定できます。
- **大きな座標で更新する点が事前に分かる** → 点加算と矩形和は `CompressedFenwickTree2D`、点代入と矩形最大値は `CompressedSegTree2D`（[ABC266 Ex](../tests/atcoder/abc266_h.cpp)）。
- **盤面の全マスを対象に矩形加算・矩形和を交互に行う** → [`RangeAddSum2D` の使用例](data-structures.md#example-range-add-sum-2d)。
- **矩形内の登録済みの点だけをまとめて更新し、矩形和を読む** → [`RectangleAffineSum` の使用例](data-structures.md#example-rectangle-affine-sum)。更新するのは登録した座標のうち、すでに値を置いた点だけです。

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 二次元の一点加算・矩形和 | [fenwick_tree_2d.hpp](../data_structure/fenwick_tree_2d.hpp) | `FenwickTree2D` | [一点を更新しながら矩形和を求める](data-structures.md#example-fenwick-tree-2d) |
| 密な盤面の矩形加算・矩形和 | [range_add_sum_2d.hpp](../data_structure/range_add_sum_2d.hpp) | `RangeAddSum2D` | [盤面の矩形を加算しながら矩形和を求める](data-structures.md#example-range-add-sum-2d) / [洛谷 P4514](https://www.luogu.com.cn/problem/P4514) |
| 大きい座標の点集合で矩形和 | [compressed_fenwick_tree_2d.hpp](../data_structure/compressed_fenwick_tree_2d.hpp) | `CompressedFenwickTree2D` | [一点を更新しながら矩形和を求める](data-structures.md#example-fenwick-tree-2d) |
| 静的な二次元配列の矩形最小値・最大値・GCD | [sparse_table_2d.hpp](../data_structure/sparse_table_2d.hpp) | `SparseMin2D`, `SparseMax2D`, `SparseGcd2D` | [更新のない二次元配列の矩形最小値・最大値・GCD](data-structures.md#example-sparse-table-2d) |
| 二次元配列の一点代入・矩形最小値・最大値・GCD | [segtree_2d.hpp](../data_structure/segtree/segtree_2d.hpp) | `SegTree2D`, `RangeMin2D`, `RangeMax2D`, `RangeSum2D`, `RangeGcd2D`, `MonoidSegTree2D` | [一点を代入しながら矩形の最小値を求める](data-structures.md#example-segtree-2d) |
| 指定した添字区間に絞り、値順の累積和がしきい値に届く点を探索 | [compressed_fenwick_tree_2d.hpp](../data_structure/compressed_fenwick_tree_2d.hpp) | `CompressedFenwickTree2D::prefix_search` | [二次元 BIT の境界探索](data-structures.md#example-fenwick-tree-2d-prefix-search) / [ABC467 G](../tests/atcoder/abc467_g.cpp) |
| 疎な二次元座標の一点代入・矩形最小値・最大値・GCD | [compressed_segtree_2d.hpp](../data_structure/segtree/compressed_segtree_2d.hpp) | `CompressedSegTree2D` | [疎な点集合の矩形最大値](data-structures.md#example-compressed-segtree-2d) / [ABC266 Ex](../tests/atcoder/abc266_h.cpp) |
| 追加済みの点の矩形アフィン変換・矩形和（k-d 木、KD Tree） | [rectangle_affine_sum.hpp](../data_structure/rectangle_affine_sum.hpp) | `RectangleAffineSum` | [矩形内の点をまとめてアフィン変換し、和を求める](data-structures.md#example-rectangle-affine-sum) |

<a name="ds-line"></a>

### 直線・線分の最小値

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 直線・線分の追加と最小値 | [li_chao_tree.hpp](../data_structure/li_chao_tree.hpp) | `LiChaoTree` | [直線・線分を追加して指定した x で最小値を求める](data-structures.md#example-li-chao-tree) / [ABC289 G](../tests/atcoder/abc289_g.cpp) |
| 傾きと質問が単調な直線の最小値（Convex Hull Trick） | [monotone_cht.hpp](../data_structure/monotone_cht.hpp) | `MonotoneCHT` | [傾きと問い合わせ位置が単調な直線の最小値](data-structures.md#example-monotone-cht) / [CF 1083E](../tests/codeforces/cf1083e.cpp) |
| 版ごとの直線・線分追加と最小値 | [persistent_li_chao_tree.hpp](../data_structure/persistent_li_chao_tree.hpp) | `PersistentLiChaoTree` | [直線・線分の集合を分岐させて最小値を求める](data-structures.md#example-persistent-li-chao-tree) |
| 区間への一次式加算・区間最小値 | [range_linear_add_range_min.hpp](../data_structure/range_linear_add_range_min.hpp) | `RangeLinearAddRangeMin` | [添字の一次式を区間に加えて最小値を求める](data-structures.md#example-range-linear-add-range-min) |

<a name="section-graphs"></a>

## グラフと木

[説明と使用例をまとめて読む](graphs.md)

[最短路・距離](#graph-distance) · [連結成分・閉路・DAG](#graph-components) · [木のパス・木 DP・動的木](#graph-trees) · [全域木・シュタイナー木](#graph-spanning) · [フロー・カット・マッチング](#graph-flow) · [グラフの判定・彩色・列挙](#graph-classify)

<a name="graph-distance"></a>

### 最短路・距離

重みなしなら `bfs`、0 と 1 だけなら `zero_one_bfs`、一般の非負重みなら `dijkstra`。負辺があれば `bellman_ford`、盤面なら[格子グラフ](#section-grid-graph)。

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 重みなしの最短路（BFS）・重みが 0/1 の最短路（01-BFS） | [bfs.hpp](../graph/bfs.hpp) | `bfs`, `zero_one_bfs`, `bfs_path`, `zero_one_bfs_path` | [最も近い始点からの距離と経路の復元](graphs.md#example-bfs) / [ABC485 E](../tests/atcoder/abc485_e.cpp) / [ABC424 C](../tests/atcoder/abc424_c.cpp) / [ABC446 E](../tests/atcoder/abc446_e.cpp) / [ABC431 E](../tests/atcoder/abc431_e.cpp) |
| 最少辺数の経路の中から辺ラベル列が辞書順最小の経路を復元 | [lexicographic_bfs.hpp](../graph/lexicographic_bfs.hpp) | `lexicographic_bfs`, `LexicographicBfsResult` | [ABC481 F](../tests/atcoder/abc481_f.cpp) |
| 非負重みの最短路・多始点対応（ダイクストラ法） | [dijkstra.hpp](../graph/dijkstra.hpp) | `dijkstra`, `Dijkstra` | [最も近い始点からの距離と経路の復元](graphs.md#example-bfs) / [ABC362 D](../tests/atcoder/abc362_d.cpp) / [ABC340 D](../tests/atcoder/abc340_d.cpp) / [ABC232 G](../tests/atcoder/abc232_g.cpp) |
| 自分と異なる色・分類の始点からの最短路（多始点ダイクストラ） | [different_color_dijkstra.hpp](../graph/different_color_dijkstra.hpp) | `different_color_dijkstra` | [異なる分類の始点からの距離](graphs.md#example-different-color-dijkstra) / [ABC245 G](../tests/atcoder/abc245_g.cpp) |
| 負辺があるときの最短路・負閉路の影響範囲（ベルマンフォード法） | [bellman_ford.hpp](../graph/bellman_ford.hpp) | `bellman_ford` | [負閉路の影響と到達不能を区別する](graphs.md#example-bellman-ford) / [ABC137 E](../tests/atcoder/abc137_e.cpp) |
| 全点対最短路・辺の追加（ワーシャルフロイド法） | [warshall_floyd.hpp](../graph/warshall_floyd.hpp) | `DynamicFloydWarshall` | [全点対最短路を辺の追加後に更新する](graphs.md#example-warshall-floyd) / [ABC416 E](../tests/atcoder/abc416_e.cpp) |
| 出発時刻で変わる最短路・待機込みの最早到着（FIFO） | [time_dependent_dijkstra.hpp](../graph/time_dependent_dijkstra.hpp) | `time_dependent_dijkstra` | [待機込みで最も早く着く時刻](graphs.md#example-time-dependent-dijkstra) / [ABC192 E](../tests/atcoder/abc192_e.cpp) / [ABC204 E](../tests/atcoder/abc204_e.cpp) |
| 補グラフを作らずに最短距離と親を求める（補グラフ BFS） | [complement_graph_bfs.hpp](../graph/complement_graph_bfs.hpp) | `complement_graph_bfs`, `ComplementGraphBfsResult` | [補グラフの最短路](graphs.md#example-complement-graph-bfs) / [ABC319 G](../tests/atcoder/abc319_g.cpp) |
| 区間をまたぐ辺・区間内の全点対をまとめて追加 | [range_edge_graph.hpp](../graph/range_edge_graph.hpp) | `RangeEdgeGraph` | [区間どうしに辺を張る](graphs.md#example-range-edge-graph) / [日経2019-2 予選 D](../tests/atcoder/nikkei2019_2_qual_d.cpp) / [CF 786B](../tests/codeforces/cf786b.cpp) |
| 非負重みの短いウォークを最大 K 本列挙 | [k_shortest_walk.hpp](../graph/k_shortest_walk.hpp) | `k_shortest_walk` | [短いウォークの長さを列挙する](graphs.md#example-k-shortest-walk) |
| 単調な整数キーの優先度付きキュー・Radix Heap | [RadixHeap.hpp](../components/RadixHeap.hpp) | `RadixHeap` | — |

<a name="graph-components"></a>

### 連結成分・閉路・DAG

無向グラフで辺の追加だけなら [Union-Find](#ds-unionfind)、削除を含む操作を先に全部読めるなら `OfflineDynamicConnectivity`。

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 無向グラフの連結成分 | [connected_components.hpp](../graph/connected_components.hpp) | `connected_components`, `connected_component_ids` | [橋と関節点を求める](graphs.md#example-connected-components) / [ABC350 D](../tests/atcoder/abc350_d.cpp) |
| 辺の追加・削除を含む連結性の一括処理 | [offline_dynamic_connectivity.hpp](../graph/offline_dynamic_connectivity.hpp) | `OfflineDynamicConnectivity` | [辺の追加・削除を挟む連結性の問い合わせ](graphs.md#example-offline-dynamic-connectivity) |
| 辺の追加・削除と頂点加算を含む連結成分の総和 | [offline_dynamic_component_sum.hpp](../graph/offline_dynamic_component_sum.hpp) | `OfflineDynamicComponentSum` | [辺の追加・削除と頂点加算を含む連結成分の総和](graphs.md#example-offline-dynamic-component-sum) |
| 橋・関節点・二重辺連結成分の縮約（橋の森） | [lowlink.hpp](../graph/lowlink.hpp) | `lowlink` / `bridge_forest()` | [橋と関節点を求める](graphs.md#example-connected-components) / [ABC075 C](../tests/atcoder/abc075_c.cpp) / [CF 1000E](../tests/codeforces/cf1000e.cpp) / [ABC266 F](../tests/atcoder/abc266_f.cpp) |
| 二重頂点連結成分とブロックカット森 | [block_cut_forest.hpp](../graph/block_cut_forest.hpp) | `block_cut_forest` | [関節点で分かれるブロックと森を求める](graphs.md#example-block-cut-forest) / [ABC334 G](../tests/atcoder/abc334_g.cpp) |
| 三辺連結成分（3 辺連結・3-edge-connected） | [three_edge_connected_components.hpp](../graph/three_edge_connected_components.hpp) | `three_edge_connected_components` | [2 辺まで消しても離れない頂点をまとめる（三辺連結成分）](graphs.md#example-three-edge-connected-components) |
| 強連結成分分解（SCC）・トポロジカル順の成分 ID・縮約 DAG | [scc.hpp](../graph/scc.hpp) | `StronglyConnectedComponents`, `ids`, `build_dag` | [閉路を強連結成分にまとめて処理順を求める](graphs.md#example-scc) / [ABC256 E](../tests/atcoder/abc256_e.cpp) / [ABC478 E](../tests/atcoder/abc478_e.cpp) / [ABC374 G](../tests/atcoder/abc374_g.cpp) / [ABC387 F](../tests/atcoder/abc387_f.cpp) |
| 有向グラフの強連結成分ごとの閉路長の最大公約数 | [directed_cycle_periods.hpp](../graph/directed_cycle_periods.hpp) | `directed_cycle_periods` | [使い方](graphs.md#example-directed-cycle-periods) / [ABC306 G](../tests/atcoder/abc306_g.cpp) |
| 有向グラフの到達可能性をまとめて判定（閉路可・ビット並列） | [batch_reachability.hpp](../graph/batch_reachability.hpp) | `batch_reachability` | [有向グラフの複数の到達判定](graphs.md#example-batch-reachability) / [典型90 059](../tests/atcoder/typical90_059.cpp) |
| 辺や始点の追加で新しく到達した頂点を列挙 | [incremental_reachability.hpp](../graph/incremental_reachability.hpp) | `IncrementalReachability` | [ABC446 F](../tests/atcoder/abc446_f.cpp) |
| 辺追加時の強連結成分（オフライン Incremental SCC） | [incremental_scc.hpp](../graph/incremental_scc.hpp) | `incremental_scc` | [辺の追加で強連結成分が合流する時刻を求める](graphs.md#example-incremental-scc) |
| トポロジカルソート・DAG の辞書順最小の処理順 | [topological_sort.hpp](../graph/topological_sort.hpp) | `topological_sort` | [閉路を強連結成分にまとめて処理順を求める](graphs.md#example-scc) / [ABC285 D](../tests/atcoder/abc285_d.cpp) / [ABC223 D](../tests/atcoder/abc223_d.cpp) |
| トポロジカル順序の個数 | [count_topological_orders.hpp](../graph/count_topological_orders.hpp) | `count_topological_orders` | [トポロジカル順序の個数を数える](graphs.md#example-count-topological-orders) |
| 重み付き DAG の最長路と復元 | [dag_longest_paths.hpp](../graph/dag_longest_paths.hpp) | `dag_longest_paths` | [DAG の最長路と復元](graphs.md#example-dag-longest-paths) / [ABC486 E](../tests/atcoder/abc486_e.cpp) / [ABC335 E](../tests/atcoder/abc335_e.cpp) |
| DAG の頂点を最少本数のパスに分割 | [dag_path_cover.hpp](../graph/dag_path_cover.hpp) | `dag_path_cover` | [DAG を最少本数のパスに分ける](graphs.md#example-dag-path-cover) / [ABC374 G](../tests/atcoder/abc374_g.cpp) |
| DAG で互いに到達できない頂点の最大重み和・頂点復元 | [maximum_weight_antichain.hpp](../graph/maximum_weight_antichain.hpp) | `maximum_weight_antichain` | [DAG で互いに到達できない頂点を選ぶ](graphs.md#example-maximum-weight-antichain) / [ABC354 G](../tests/atcoder/abc354_g.cpp) / [ABC237 Ex](../tests/atcoder/abc237_h.cpp) |
| 有向グラフの直接支配点 | [dominator_tree.hpp](../graph/dominator_tree.hpp) | `dominator_tree` | [始点から必ず通る頂点を調べる（支配木）](graphs.md#example-dominator-tree) |
| 閉路・奇閉路・偶閉路の復元 | [cycle_detection.hpp](../graph/cycle_detection.hpp) | `CycleDetector`, `find_odd_cycle`, `find_even_cycle` | [ABC472 E](../tests/atcoder/abc472_e.cpp) / [ABC311 C](../tests/atcoder/abc311_c.cpp) / [ABC456 E](../tests/atcoder/abc456_e.cpp) |
| 全ての辺を一度ずつ通る道（オイラー路） | [eulerian_trail.hpp](../graph/eulerian_trail.hpp) | `eulerian_trail` | [全辺を 1 回ずつ通るオイラー路を復元する](graphs.md#example-eulerian-trail) / [ABC286 G](../tests/atcoder/abc286_g.cpp) |
| 有向オイラー路・閉路の個数（始点と終点を指定） | [count_directed_euler_trails.hpp](../graph/count_directed_euler_trails.hpp) | `count_directed_euler_trails` | [使い方](graphs.md#example-count-directed-euler-trails) / [ABC336 G](../tests/atcoder/abc336_g.cpp) |
| 各頂点の出辺が 1 本のグラフの閉路・しっぽの先端・到達可能数（関数グラフ） | [functional_graph.hpp](../graph/functional_graph.hpp) | `FunctionalGraph(to)`, `jump`, `sources` | [構築・しっぽの先端](graphs.md#example-functional-graph-sources) / [ABC357 E](../tests/atcoder/abc357_e.cpp) / [ABC488 D](../tests/atcoder/abc488_d.cpp) / [ABC367 E](../tests/atcoder/abc367_e.cpp) / [ABC438 G](../tests/atcoder/abc438_g.cpp) / [ABC371 G](../tests/atcoder/abc371_g.cpp) / [ABC258 E](../tests/atcoder/abc258_e.cpp) |
| 関数グラフで重みを送り、各到着先について全時刻の量を合計 | [functional_graph_push_sum.hpp](../graph/functional_graph_push_sum.hpp) | `functional_graph_push_sum` | [使い方](graphs.md#example-functional-graph-push-sum) / [ABC310 G](../tests/atcoder/abc310_g.cpp) |
| ダブリング・遷移と重みの集約 | [doubling.hpp](../algorithm/doubling.hpp) | `Doubling`, `DoublingMonoid` | [大きな回数だけ遷移する（ダブリング）](graphs.md#example-doubling) / [ABC241 E](../tests/atcoder/abc241_e.cpp) / [ABC438 E](../tests/atcoder/abc438_e.cpp) |
| ダブリング（旧 include パスとの互換用） | [doubling_new.hpp](../algorithm/doubling_new.hpp) | `Doubling`, `DoublingMonoid` | — |

<a name="graph-trees"></a>

### 木のパス・木 DP・動的木

木が固定なら HLD でパスを区間に変換できます。辺を張り替えるなら、パスの集計は `LinkCutTree`、部分木の集計は `EulerTourTree`。

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 隣接リスト・親配列から祖先・最小共通祖先（LCA）・経路・根からの総和を取得 | [parent_tree.hpp](../graph/parent_tree.hpp) | `Tree`, `Tree::from_graph`, `Tree::subtree_range`, `Tree::edge_to_child`, `Tree::root_path_sums` | [指定した頂点を結ぶ補助木を作る](graphs.md#example-virtual-tree) / [根からの和](graphs.md#example-root-path-sums) / [ABC267 F](../tests/atcoder/abc267_f.cpp) / [CF 342E](../tests/codeforces/cf342e.cpp) / [ABC133 F](../tests/atcoder/abc133_f.cpp) / [ABC479 E](../tests/atcoder/abc479_e.cpp) / [ABC138 D](../tests/atcoder/abc138_d.cpp) / [ABC187 E](../tests/atcoder/abc187_e.cpp) / [ABC248 G](../tests/atcoder/abc248_g.cpp) |
| 木のパスを複数区間に、部分木を 1 区間に分解（重軽分解・HLD） | [heavy_light_decomposition.hpp](../graph/heavy_light_decomposition.hpp) | `HeavyLightDecomposition::from_graph`, `order`, `reorder`, `lca`, `path_query`, `path_non_commutative_query`, `subtree_range` | [辺更新と経路和](graphs.md#example-hld-edge-path-sum) / [ABC294 G](../tests/atcoder/abc294_g.cpp) / [ABC438 F](../tests/atcoder/abc438_f.cpp) / [ABC222 E](../tests/atcoder/abc222_e.cpp) / [ABC337 G](../tests/atcoder/abc337_g.cpp) |
| 木のパス上の頂点集合を出し入れして一括集計（木上 Mo） | [tree_mo.hpp](../graph/tree_mo.hpp) | `tree_mo` | [木のパスを Mo 法で処理する](graphs.md#example-tree-path-mo) / [ABC477 G](../tests/atcoder/abc477_g.cpp) |
| 各頂点を根とする部分木の集計（DSU on Tree / Sack） | [dsu_on_tree.hpp](../graph/dsu_on_tree.hpp) | `dsu_on_tree` | [各部分木の最頻色を求める](graphs.md#example-dsu-on-tree) |
| 辺を張り替えられる動的木のパス集約（Link-Cut Tree） | [link_cut_tree.hpp](../graph/link_cut_tree.hpp) | `LinkCutTree` | [辺をつなぎ替えながらパス上の頂点の積を求める（Link-Cut Tree）](graphs.md#example-link-cut-tree) / [ABC350 G](../tests/atcoder/abc350_g.cpp) |
| 辺を張り替えながらパス全体を一括更新・集約 | [lazy_link_cut_tree.hpp](../graph/lazy_link_cut_tree.hpp) | `LazyLinkCutTree` | [辺をつなぎ替えながらパス全体を更新する](graphs.md#example-lazy-link-cut-tree) |
| 動的木の部分木加算・部分木和（Euler Tour Tree） | [euler_tour_tree.hpp](../graph/euler_tour_tree.hpp) | `EulerTourTree` | [辺をつなぎ替えながら部分木に加算し、総和を求める（Euler Tour Tree）](graphs.md#example-euler-tour-tree) |
| 根へのパスのアフィン合成和・頂点と辺の更新 | [root_path_affine_sum.hpp](../graph/root_path_affine_sum.hpp) | `RootPathAffineSum` | [固定根への関数合成の総和を更新する](graphs.md#example-root-path-affine-sum) |
| 任意の根へのアフィン合成和・頂点と辺の更新 | [tree_path_affine_sum.hpp](../graph/tree_path_affine_sum.hpp) | `TreePathAffineSum` | [根を毎回選んでパス上の関数合成の総和を求める](graphs.md#example-tree-path-affine-sum) |
| 木の直径・端点間の経路・木の中心 | [tree_diameter.hpp](../graph/tree_diameter.hpp) | `tree_diameter`, `tree_centers`, `tree_distances`, `tree_eccentricities` | [同じ木で二部彩色・直径・部分木サイズを求める](graphs.md#example-bipartite-coloring) / [ABC361 E](../tests/atcoder/abc361_e.cpp) / [ABC482 E](../tests/atcoder/abc482_e.cpp) / [ABC451 E](../tests/atcoder/abc451_e.cpp) / [ABC401 F](../tests/atcoder/abc401_f.cpp) |
| 選択した頂点集合の直径・最遠対を頂点の追加・削除ごとに更新 | [active_tree_diameter.hpp](../graph/active_tree_diameter.hpp) | `ActiveTreeDiameter` | [ABC460 F](../tests/atcoder/abc460_f.cpp) |
| 木の走査順・木 DP・全方位木 DP | [tree_dp.hpp](../graph/tree_dp.hpp) | `tree_order`, `tree_dp`, `rerooting` | [同じ木で二部彩色・直径・部分木サイズを求める](graphs.md#example-bipartite-coloring) / [ABC160 F](../tests/atcoder/abc160_f.cpp) / [ABC487 F](../tests/atcoder/abc487_f.cpp) / [ABC479 E](../tests/atcoder/abc479_e.cpp) / [ABC348 E](../tests/atcoder/abc348_e.cpp) / [ABC447 F](../tests/atcoder/abc447_f.cpp) / [ABC218 G](../tests/atcoder/abc218_g.cpp) / [ABC222 F](../tests/atcoder/abc222_f.cpp) |
| 固定木で頂点を更新しながら木 DP（Static Top Tree） | [static_top_tree.hpp](../graph/static_top_tree.hpp) | `StaticTopTree` | [頂点更新と木 DP](graphs.md#example-static-top-tree) / [ABC351 G](../tests/atcoder/abc351_g.cpp) / [ARC201 C](../tests/atcoder/arc201_c.cpp) |
| 木の重心分解 | [centroid_decomposition.hpp](../graph/centroid_decomposition.hpp) | `centroid_decomposition` | [木を重心で分割する](graphs.md#example-centroid-decomposition) / [CF 342E](../tests/codeforces/cf342e.cpp) |
| 木の距離の度数分布（重心分解・畳み込み） | [frequency_table_of_tree_distance.hpp](../graph/frequency_table_of_tree_distance.hpp) | `frequency_table_of_tree_distance` | [木の頂点対を距離ごとに数える](graphs.md#example-frequency-table-of-tree-distance) |
| 木の距離区間の重み和・距離区間加算 | [tree_distance_range.hpp](../graph/tree_distance_range.hpp) | `TreeDistanceRangeSum`, `TreeDistanceRangeAdd` | [木の距離区間の集計と加算](graphs.md#example-tree-distance-range) |
| 指定頂点と必要な LCA を結ぶ補助木（Virtual Tree） | [virtual_tree.hpp](../graph/virtual_tree.hpp) | `virtual_tree` | [指定した頂点を結ぶ補助木を作る](graphs.md#example-virtual-tree) / [ABC359 G](../tests/atcoder/abc359_g.cpp) / [ABC368 D](../tests/atcoder/abc368_d.cpp) / [ABC340 G](../tests/atcoder/abc340_g.cpp) |
| 根付き木の最適トポロジカル順序・重み付き転倒数 | [tree_minimum_inversions.hpp](../graph/tree_minimum_inversions.hpp) | `tree_minimum_inversions` | [根付き木の重み付き転倒数を最小化する](graphs.md#example-tree-minimum-inversions) / [ABC376 G](../tests/atcoder/abc376_g.cpp) |
| 木・森の同型判定 | [tree_isomorphism.hpp](../graph/tree_isomorphism.hpp) | `tree_isomorphism`, `forest_isomorphism` | [根付き木・根なし木・森の同型判定と部分木の分類](graphs.md#example-tree-isomorphism) |
| 配列のカルテジアン木 | [cartesian_tree.hpp](../graph/cartesian_tree.hpp) | `cartesian_tree` | [区間の最小要素で再帰的に分割する（Cartesian 木）](graphs.md#example-cartesian-tree) / [ABC407 F](../tests/atcoder/abc407_f.cpp) / [ABC435 F](../tests/atcoder/abc435_f.cpp) / [ABC213 F](../tests/atcoder/abc213_f.cpp) / [ABC311 G](../tests/atcoder/abc311_g.cpp) |
| 順列の共通区間分解木（強区間・Permutation Tree） | [common_interval_decomposition_tree.hpp](../graph/common_interval_decomposition_tree.hpp) | `common_interval_decomposition_tree`, `CommonIntervalNode` | [順列から強区間の包含木を作る](graphs.md#example-common-interval-decomposition-tree) |

<a name="graph-spanning"></a>

### 全域木・シュタイナー木

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 最小全域木（MST）・最小全域森（MSF） | [minimum_spanning_tree.hpp](../graph/minimum_spanning_tree.hpp) | `minimum_spanning_tree`, `minimum_spanning_forest` | [最小全域木のコストと採用した辺を求める](graphs.md#example-minimum-spanning-tree) / [ABC352 E](../tests/atcoder/abc352_e.cpp) / [典型90 049](../tests/atcoder/typical90_049.cpp) |
| 最小全域森への各辺の採用可否・必須性 | [classify_msf_edges.hpp](../graph/classify_msf_edges.hpp) | `classify_msf_edges` | [最小全域森に必ず使う辺と選択できる辺を区別する](graphs.md#example-classify-msf-edges) / [CF 160D](../tests/codeforces/cf160d.cpp) |
| 最小直径全域木・MDST | [minimum_diameter_spanning_tree.hpp](../graph/minimum_diameter_spanning_tree.hpp) | `MinimumDiameterSpanningTree`, `minimum_diameter_spanning_tree` | [最小直径全域木の直径と採用辺を求める](graphs.md#example-minimum-diameter-spanning-tree) |
| 有向最小全域木の費用 | [minimum_arborescence.hpp](../graph/minimum_arborescence.hpp) | `minimum_arborescence` | [根から全頂点へ届く有向木のコストを最小化する](graphs.md#example-minimum-arborescence) |
| 有向最小全域木の復元 | [directed_mst.hpp](../graph/directed_mst.hpp) | `DirectedMst`, `directed_mst` | [有向最小全域木の親と採用辺を復元する](graphs.md#example-directed-mst) |
| 固定した指定頂点に1点を加える最小費用を全頂点分求める | [steiner_tree_costs.hpp](../graph/steiner_tree_costs.hpp) | `steiner_tree_costs` | [指定頂点にあと1点を加える](graphs.md#example-steiner-tree-costs) / [ABC364 G](../tests/atcoder/abc364_g.cpp) / [ABC395 G](../tests/atcoder/abc395_g.cpp) |
| 少数の指定頂点を最小コストで結ぶ | [minimum_steiner_tree.hpp](../graph/minimum_steiner_tree.hpp) | `minimum_steiner_tree`, `MinimumSteinerTree` | [指定頂点だけを最小コストで結ぶ](graphs.md#example-minimum-steiner-tree) |

<a name="graph-flow"></a>

### フロー・カット・マッチング

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 最大流・最小カット | [max_flow.hpp](../graph/max_flow.hpp) | `MaxFlow` | [最大流を求めて最小カットを復元する](graphs.md#example-max-flow) / [ABC205 F](../tests/atcoder/abc205_f.cpp) / [ABC472 G](../tests/atcoder/abc472_g.cpp) / [CF 546E](../tests/codeforces/cf546e.cpp) |
| 左右間の容量が積で決まる完全二部グラフの最大流 | [rank_one_bipartite_flow.hpp](../graph/rank_one_bipartite_flow.hpp) | `rank_one_bipartite_flow` | [積型容量の最大流](graphs.md#example-rank-one-bipartite-flow) / [ABC332 G](../tests/atcoder/abc332_g.cpp) |
| 依存関係付きの利益最大化（最大重み閉包・燃やす埋める） | [maximum_weight_closure.hpp](../graph/maximum_weight_closure.hpp) | `maximum_weight_closure` | [依存関係を満たす選択と利益の復元](graphs.md#example-maximum-weight-closure) / [ABC326 G](../tests/atcoder/abc326_g.cpp) |
| 順序付きラベルの最適化・固定ラベル・Monge な二項費用 | [ordered_label_cut.hpp](../graph/ordered_label_cut.hpp) | `OrderedLabelCut` | [使い方](graphs.md#example-ordered-label-cut) / [ABC347 G](../tests/atcoder/abc347_g.cpp) / [ABC193 F](../tests/atcoder/abc193_f.cpp) |
| 無向グラフの全点対最小カット | [gomory_hu_tree.hpp](../graph/gomory_hu_tree.hpp) | `gomory_hu_tree` | [全点対の最小カットを一つの木にまとめる](graphs.md#example-gomory-hu-tree) |
| スター辺の重み更新・全域最小カット | [dynamic_star_min_cut.hpp](../graph/dynamic_star_min_cut.hpp) | `DynamicStarMinCut` | [中心から伸びる辺の重みを変更して全域最小カットを求める](graphs.md#example-dynamic-star-min-cut) |
| 最小費用流（負費用辺にも対応） | [min_cost_flow.hpp](../graph/min_cost_flow.hpp) | `MinCostFlow` | [指定量を最小費用で流す](graphs.md#example-min-cost-flow) / [ABC486 G](../tests/atcoder/abc486_g.cpp) |
| 最小費用 b フロー・上下限制約付き最小費用流・負閉路 | [min_cost_b_flow.hpp](../graph/min_cost_b_flow.hpp) | `min_cost_b_flow`, `MinCostBFlowEdge`, `MinCostBFlowResult` | [上下限と需給を指定して総費用を最小化する（最小費用 b フロー）](graphs.md#example-min-cost-b-flow) |
| 二部グラフの最大マッチング | [bipartite_matching.hpp](../graph/bipartite_matching.hpp) | `bipartite_matching` | [二部グラフから重複のない組を最大限選ぶ](graphs.md#example-bipartite-matching) / [ABC461 G](../tests/atcoder/abc461_g.cpp) |
| 二部グラフの最大独立集合・最小頂点被覆の復元 | [bipartite_independent_set.hpp](../graph/bipartite_independent_set.hpp) | `bipartite_independent_set`, `bipartite_vertex_cover` | [頂点の選び方を復元する](graphs.md#example-bipartite-independent-set) / [ABC445 G](../tests/atcoder/abc445_g.cpp) / [ABC274 G](../tests/atcoder/abc274_g.cpp) |
| 一般グラフの最大マッチング | [general_matching.hpp](../graph/general_matching.hpp) | `general_matching` | [奇閉路のあるグラフで最大マッチングを求める](graphs.md#example-general-matching) |
| 一般グラフの最大重みマッチング（重み付き花算法） | [general_weighted_matching.hpp](../graph/general_weighted_matching.hpp) | `general_weighted_matching` | [辺数ではなく重みの総和を最大にする](graphs.md#example-general-weighted-matching) / [ABC318 D](../tests/atcoder/abc318_d.cpp) / [ABC412 G](../tests/atcoder/abc412_g.cpp) |
| 長方形の割当問題の最小費用と復元 | [hungarian.hpp](../graph/hungarian.hpp) | `hungarian` | [費用が最小の割り当てを復元する](graphs.md#example-hungarian) |
| 希望順から左側に最適な安定マッチング | [stable_matching.hpp](../graph/stable_matching.hpp) | `stable_matching` | [双方の希望順から安定な組み合わせを求める](graphs.md#example-stable-matching) |

<a name="graph-classify"></a>

### グラフの判定・彩色・列挙

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 二部グラフの判定・彩色 | [bipartite_coloring.hpp](../graph/bipartite_coloring.hpp) | `bipartite_coloring` | [同じ木で二部彩色・直径・部分木サイズを求める](graphs.md#example-bipartite-coloring) / [ABC327 D](../tests/atcoder/abc327_d.cpp) |
| 辺の追加・削除を含む二部グラフ判定 | [offline_dynamic_bipartiteness.hpp](../graph/offline_dynamic_bipartiteness.hpp) | `OfflineDynamicBipartiteness` | [辺の追加・削除を挟んで二部グラフかを調べる](graphs.md#example-offline-dynamic-bipartiteness) |
| 二部グラフの最小辺彩色・同時に行える組の振り分け | [bipartite_edge_coloring.hpp](../graph/bipartite_edge_coloring.hpp) | `bipartite_edge_coloring` | [二部グラフの辺を最小限の色で塗り分ける](graphs.md#example-bipartite-edge-coloring) / [ABC317 G](../tests/atcoder/abc317_g.cpp) |
| 彩色数・最小頂点彩色 | [chromatic_number.hpp](../graph/chromatic_number.hpp) | `chromatic_number` | [隣り合う頂点を異なる色で塗る最小色数を求める](graphs.md#example-chromatic-number) |
| 彩色多項式・頂点の塗り分け方の数 | [chromatic_polynomial.hpp](../graph/chromatic_polynomial.hpp) | `chromatic_polynomial` | [色数を変えたときの塗り分け方を数える（彩色多項式）](graphs.md#example-chromatic-polynomial) |
| 2-SATの充足判定・割り当て・高々1条件の制約 | [two_sat.hpp](../graph/two_sat.hpp) | `TwoSat`, `add_at_most_one` | [2-SAT で条件をすべて満たす割り当てを求める](graphs.md#example-two-sat) / [ABC210 F](../tests/atcoder/abc210_f.cpp) |
| 最大独立集合の復元 | [maximum_independent_set.hpp](../graph/maximum_independent_set.hpp) | `maximum_independent_set` | [互いに隣接しない頂点を最多でいくつ選べるか調べる](graphs.md#example-maximum-independent-set) |
| 非空クリークの全列挙（Clique） | [enumerate_cliques.hpp](../graph/enumerate_cliques.hpp) | `enumerate_cliques` | [空でないクリークの列挙](graphs.md#example-enumerate-cliques) |
| 三角形の列挙・辺ごとの 4 閉路数（C4） | [small_cycles.hpp](../graph/small_cycles.hpp) | `enumerate_triangles`, `count_four_cycles_per_edge` | [三角形の列挙と辺ごとの 4 閉路数](graphs.md#example-small-cycles) / [ABC262 B](../tests/atcoder/abc262_b.cpp) |
| 無向グラフの形状判定 | [graph_type.hpp](../graph/graph_type.hpp) | `UndirectedGraphClassifier` | [ABC404 C](../tests/atcoder/abc404_c.cpp) |
| 一般グラフの同型判定 | [graph_isomorphism.hpp](../graph/graph_isomorphism.hpp) | `graph_isomorphism` | [グラフの同型判定と頂点の対応](graphs.md#example-graph-isomorphism) / [ABC232 C](../tests/atcoder/abc232_c.cpp) |
| st 番号付け（st-Numbering）・双極向き付け | [st_numbering.hpp](../graph/st_numbering.hpp) | `st_numbering` | [始点と終点を指定して無向グラフを DAG にする](graphs.md#example-st-numbering) |
| 弦グラフ判定（Chordal Graph Recognition）・MCS・完全消去順序（PEO） | [chordal_graph_recognition.hpp](../graph/chordal_graph_recognition.hpp) | `chordal_graph_recognition` | [弦グラフを判定し、完全消去順序または誘導閉路を得る](graphs.md#example-chordal-graph-recognition) |
| 木幅 2 以下の判定・木分解（Tree Decomposition） | [tree_decomposition_width_2.hpp](../graph/tree_decomposition_width_2.hpp) | `TreeDecompositionWidth2`, `tree_decomposition_width_2` | [木幅が 2 以下か判定して木分解を求める](graphs.md#example-tree-decomposition-width-2) |

<a name="section-geometry"></a>

## 平面幾何

[説明と使用例をまとめて読む](geometry.md)

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 点・直線・内積・外積・線分交差 | [geometry.hpp](../geometry/geometry.hpp) | `Point`, `Line`, `dot`, `orientation`, `ccw`, `intersect`, `squared_distance` | [点の向きと線分の交差を判定する](geometry.md#example-geometry) / [ABC248 E](../tests/atcoder/abc248_e.cpp) / [ABC442 E](../tests/atcoder/abc442_e.cpp) / [ABC362 B](../tests/atcoder/abc362_b.cpp) / [ABC224 C](../tests/atcoder/abc224_c.cpp) / [ABC250 F](../tests/atcoder/abc250_f.cpp) / [ABC275 C](../tests/atcoder/abc275_c.cpp) / [ABC348 B](../tests/atcoder/abc348_b.cpp) / [ABC479 G](../tests/atcoder/abc479_g.cpp) |
| 整数ベクトルの方向をそろえる・90 度回す | [point_operations.hpp](../geometry/point_operations.hpp) | `primitive_direction`, `undirected_direction`, `rotate90_ccw`, `rotate90_cw` | [方向と回転](geometry.md#example-point-operations) / [ABC226 D](../tests/atcoder/abc226_d.cpp) / [ABC275 C](../tests/atcoder/abc275_c.cpp) / [ABC168 E](../tests/atcoder/abc168_e.cpp) / [ABC225 E](../tests/atcoder/abc225_e.cpp) |
| 任意角の回転・垂線の足・鏡像・直線までの距離 | [real_geometry.hpp](../geometry/real_geometry.hpp) | `RealPoint`, `rotate_point`, `project_onto_line`, `reflect_across_line`, `point_line_distance` | [回転・射影・反射](geometry.md#example-real-geometry) / [ABC197 D](../tests/atcoder/abc197_d.cpp) |
| 直線・線分の交点座標と重なり | [line_intersections.hpp](../geometry/line_intersections.hpp) | `line_intersection`, `segment_intersection`, `LinearIntersection` | [交点の座標を求める](geometry.md#example-line-intersections) / [ABC183 B](../tests/atcoder/abc183_b.cpp) |
| 点と線分・線分同士の最短距離 | [segment_distance.hpp](../geometry/segment_distance.hpp) | `point_segment_distance`, `segment_distance` | [点や線分までの最短距離](geometry.md#example-segment-distance) / [ARC042 B](../tests/atcoder/arc042_b.cpp) / [CF 613A](../tests/codeforces/cf613a.cpp) |
| 点を偏角順に並べる | [arg_sort.hpp](../geometry/arg_sort.hpp) | `ArgLess`, `arg_sort`, `arg_sort_indices` | [原点の周りで偏角順に並べる](geometry.md#example-arg-sort) / [ABC481 E](../tests/atcoder/abc481_e.cpp) / [ABC442 E](../tests/atcoder/abc442_e.cpp) / [ABC207 D](../tests/atcoder/abc207_d.cpp) / [ABC366 F](../tests/atcoder/abc366_f.cpp) / [ABC225 E](../tests/atcoder/abc225_e.cpp) |
| 凸包の頂点や元の添字を得る | [convex_hull.hpp](../geometry/convex_hull.hpp) | `convex_hull`, `convex_hull_indices` | [凸包を作り、面積と格子点数を求める](geometry.md#example-convex-hull) / [ABC251 G](../tests/atcoder/abc251_g.cpp) / [ABC478 G](../tests/atcoder/abc478_g.cpp) / [典型90 041](../tests/atcoder/typical90_041.cpp) |
| 凸包の層分解（Onion Decomposition） | [convex_layers.hpp](../geometry/convex_layers.hpp) | `convex_layers` | [凸包を外側から順に剥がす](geometry.md#example-convex-layers) |
| 面積・凸性・点の内外判定 | [polygon.hpp](../geometry/polygon.hpp) | `polygon_area2`, `is_convex`, `point_in_polygon`, `point_in_convex_polygon` | [点が多角形のどこにあるか調べる](geometry.md#example-polygon) / [ABC296 G](../tests/atcoder/abc296_g.cpp) / [ABC266 C](../tests/atcoder/abc266_c.cpp) / [ABC478 G](../tests/atcoder/abc478_g.cpp) / [ABC250 F](../tests/atcoder/abc250_f.cpp) / [ABC211 F](../tests/atcoder/abc211_f.cpp) |
| 頂点列の一部を弦で閉じた多角形の符号付き面積・重心 | [polygon_moments.hpp](../geometry/polygon_moments.hpp) | `PolygonMoments` | [ABC472 F](../tests/atcoder/abc472_f.cpp) |
| 三角形の内部の点数・境界を除く | [triangle_point_counter.hpp](../geometry/triangle_point_counter.hpp) | `TrianglePointCounter` | [三角形の内部の点を繰り返し数える](geometry.md#example-triangle-point-counter) |
| 線分上・多角形の境界・内部の格子点数 | [lattice_points.hpp](../geometry/lattice_points.hpp) | `segment_lattice_points`, `boundary_lattice_points`, `interior_lattice_points` | [凸包を作り、面積と格子点数を求める](geometry.md#example-convex-hull) / [典型90 041](../tests/atcoder/typical90_041.cpp) |
| 最も近い 2 点 | [closest_pair.hpp](../geometry/closest_pair.hpp) | `closest_pair` | [最近点対と最遠点対を求める](geometry.md#example-closest-pair) / [CF 429D](../tests/codeforces/cf429d.cpp) |
| ユークリッド距離が K 以下の点対を列挙 | [enumerate_close_pairs.hpp](../geometry/enumerate_close_pairs.hpp) | `enumerate_close_pairs` | [距離が近い点対だけを列挙する](geometry.md#example-enumerate-close-pairs) / [ABC234 Ex](../tests/atcoder/abc234_h.cpp) / [ABC413 G](../tests/atcoder/abc413_g.cpp) |
| 最も遠い 2 点・凸多角形の直径 | [farthest_pair.hpp](../geometry/farthest_pair.hpp) | `farthest_pair`, `convex_diameter` | [最近点対と最遠点対を求める](geometry.md#example-closest-pair) / [ABC234 B](../tests/atcoder/abc234_b.cpp) |
| 凸多角形の全頂点の最遠点 | [all_furthest_neighbors.hpp](../geometry/all_furthest_neighbors.hpp) | `all_furthest_neighbors` | [凸多角形の各頂点から最も遠い頂点を探す](geometry.md#example-all-furthest-neighbors) |
| マンハッタン距離・チェビシェフ距離と座標変換 | [chebyshev_manhattan_dist.hpp](../geometry/chebyshev_manhattan_dist.hpp) | `manhattan_dist`, `chebyshev_dist`, `manhattan_to_chebyshev`, `ManhattanFarthest` | [点を追加しながらマンハッタン距離の最大値を求める](geometry.md#example-chebyshev-manhattan-dist) / [ABC351 E](../tests/atcoder/abc351_e.cpp) / [ABC178 E](../tests/atcoder/abc178_e.cpp) / [ABC457 G](../tests/atcoder/abc457_g.cpp) / [ABC283 F](../tests/atcoder/abc283_f.cpp) / [ABC233 Ex](../tests/atcoder/abc233_h.cpp) |
| 点集合を区間でまとめ、マンハッタン距離の最遠点までの距離・直径を求める | [manhattan_bounds.hpp](../geometry/manhattan_bounds.hpp) | `monoid::ManhattanBounds` | [ABC437 F](../tests/atcoder/abc437_f.cpp) |
| 整数軸上の全位置からの重み付き絶対距離和 | [weighted_absolute_sums.hpp](../algorithm/weighted_absolute_sums.hpp) | `weighted_absolute_sums` | [ABC476 F](../tests/atcoder/abc476_f.cpp) / [ABC366 E](../tests/atcoder/abc366_e.cpp) / [ABC401 F](../tests/atcoder/abc401_f.cpp) |
| マンハッタン距離での最小全域木 | [manhattan_mst.hpp](../geometry/manhattan_mst.hpp) | `manhattan_mst` | [マンハッタン距離の最小全域木](geometry.md#example-manhattan-mst) / [ABC283 F](../tests/atcoder/abc283_f.cpp) |
| ユークリッド距離での最小全域木（ドロネー三角形分割） | [euclidean_mst.hpp](../geometry/euclidean_mst.hpp) | `euclidean_mst` | [ユークリッド距離の最小全域木](geometry.md#example-euclidean-mst) |
| 軸平行長方形の和集合の周長 | [rectangle_union_perimeter.hpp](../geometry/rectangle_union_perimeter.hpp) | `rectangle_union_perimeter` | [長方形の和集合の周長を求める](geometry.md#example-rectangle-union-perimeter) |
| 凸多角形のミンコフスキー和 | [minkowski_sum.hpp](../geometry/minkowski_sum.hpp) | `minkowski_sum` | [凸多角形同士を足す（ミンコフスキー和）](geometry.md#example-minkowski-sum) / [ABC478 G](../tests/atcoder/abc478_g.cpp) / [CF 87E](../tests/codeforces/cf87e.cpp) |
| 長方形に指定回数以上覆われる面積 | [rectangle_coverage_areas.hpp](../geometry/rectangle_coverage_areas.hpp) | `rectangle_coverage_areas` | [長方形が何枚以上重なるかごとに面積を求める](geometry.md#example-rectangle-coverage-areas) / [ABC318 B](../tests/atcoder/abc318_b.cpp) / [ABC346 G](../tests/atcoder/abc346_g.cpp) / [ABC449 F](../tests/atcoder/abc449_f.cpp) |
| 軸平行線分の直交ペア数 | [count_orthogonal_intersections.hpp](../geometry/count_orthogonal_intersections.hpp) | `count_orthogonal_intersections` | [交わる水平線分と垂直線分の組数を求める](geometry.md#example-count-orthogonal-intersections) / [AWC0228 E](../tests/atcoder/awc0228_e.cpp) |
| 最小包含円・円周上の点の判定 | [minimum_enclosing_circle.hpp](../geometry/minimum_enclosing_circle.hpp) | `minimum_enclosing_circle`, `minimum_enclosing_circle_with_boundary` | [すべての点を含む最小の円を求める](geometry.md#example-minimum-enclosing-circle) / [ABC151 F](../tests/atcoder/abc151_f.cpp) |
| 直線で切った凸多角形の面積 | [convex_cut_area.hpp](../geometry/convex_cut_area.hpp) | `convex_cut_area` | [直線で切った凸多角形の面積を求める](geometry.md#example-convex-cut-area) |
| 凸多角形で内積最大の頂点 | [convex_support.hpp](../geometry/convex_support.hpp) | `convex_support` | [凸多角形で内積が最大になる頂点を探す](geometry.md#example-convex-support) / [ABC251 G](../tests/atcoder/abc251_g.cpp) |
| 円周同士の共通点の有無、円と円・円と直線の交点 | [circle_intersections.hpp](../geometry/circle_intersections.hpp) | `circumferences_intersect`, `circle_intersections`, `circle_line_intersections` | [円と円・円と直線の交点](geometry.md#example-circle-intersections) / [ABC259 D](../tests/atcoder/abc259_d.cpp) / [ABC460 B](../tests/atcoder/abc460_b.cpp) |
| 円と多角形の共通部分の面積 | [circle_polygon_intersection_area.hpp](../geometry/circle_polygon_intersection_area.hpp) | `circle_polygon_intersection_area` | [円と多角形が重なる面積を求める](geometry.md#example-circle-polygon-intersection) |
| マンハッタン距離が上限以下の点対数 | [count_manhattan_pairs.hpp](../geometry/count_manhattan_pairs.hpp) | `count_manhattan_pairs` | [マンハッタン距離が指定値以下の点対数](geometry.md#example-count-manhattan-pairs) |

<a name="section-grid-graph"></a>

## 格子グラフ

[説明と使用例をまとめて読む](grid-graph.md)

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 座標・方向・近傍列挙 | [neighbors.hpp](../grid_graph/neighbors.hpp) | `GridPos`, `dir_index`, `in_grid`, `adj4`, `adj8` | [ABC405 D](../tests/atcoder/abc405_d.cpp) / [ABC385 B](../tests/atcoder/abc385_b.cpp) / [ABC317 E](../tests/atcoder/abc317_e.cpp) |
| 盤面の操作・値の検索・回転 | [grid_base.hpp](../grid_graph/grid_base.hpp) | `Grid<T>`, `g.find`, `g.find_all`, `g.adj<8>`, `g.rotate_cw`, `g.subgrid`, `g.transpose` | [ABC404 B](../tests/atcoder/abc404_b.cpp) / [ABC391 B](../tests/atcoder/abc391_b.cpp) / [ABC020 C](../tests/atcoder/abc020_c.cpp) / [ABC237 B](../tests/atcoder/abc237_b.cpp) / [ABC422 B](../tests/atcoder/abc422_b.cpp) / [ABC274 G](../tests/atcoder/abc274_g.cpp) |
| 単位コスト・0/1 の最短路（格子 BFS・01-BFS） | [bfs.hpp](../grid_graph/bfs.hpp) | `grid_bfs`, `grid_01bfs`, `grid_bfs_path`, `grid_01bfs_path` | [迷路の最短経路を移動文字列にする](grid-graph.md#example-bfs) / [ABC383 C](../tests/atcoder/abc383_c.cpp) / [ABC348 D](../tests/atcoder/abc348_d.cpp) / [ABC405 D](../tests/atcoder/abc405_d.cpp) / [ABC317 E](../tests/atcoder/abc317_e.cpp) |
| 指定歩数以内の到達マス（上限付き格子 BFS） | [bfs.hpp](../grid_graph/bfs.hpp) | `grid_bfs_within` | [指定歩数以内に到達できるマスを調べる](grid-graph.md#example-bfs-within) / [ABC383 C](../tests/atcoder/abc383_c.cpp) / [ABC348 D](../tests/atcoder/abc348_d.cpp) |
| 1 手で最大 K マス直進する最短手数（壁越え不可） | [stride_bfs.hpp](../grid_graph/stride_bfs.hpp) | `grid_stride_bfs`, `GridStrideDirections` | [使い方](grid-graph.md#example-grid-stride-bfs) / [ABC170 F](../tests/atcoder/abc170_f.cpp) / [ABC246 E](../tests/atcoder/abc246_e.cpp) |
| 非負コストの最短路 | [dijkstra.hpp](../grid_graph/dijkstra.hpp) | `grid_dijkstra`, `grid_dijkstra_path` | [壁を壊す回数や移動費用を最小化する](grid-graph.md#example-bfs-3) / [ABC020 C](../tests/atcoder/abc020_c.cpp) |
| 経路を移動文字列に変換 | [path.hpp](../grid_graph/path.hpp) | `grid_path_string`（BFS と Dijkstra からも読み込み済み） | — |
| 島や部屋の個数・大きさ | [connected_components.hpp](../grid_graph/connected_components.hpp) | `grid_components`, `GridComponents`, `GridComponents::id` | [複数の始点からの距離と連結成分](grid-graph.md#example-bfs-2) / [ABC351 D](../tests/atcoder/abc351_d.cpp) / [ABC325 C](../tests/atcoder/abc325_c.cpp) / [ABC334 E](../tests/atcoder/abc334_e.cpp) |
| 周囲に接している成分番号を重複なく取得 | [connected_components.hpp](../grid_graph/connected_components.hpp) | `GridComponents::adjacent_ids` | [周囲に接している連結成分を調べる](grid-graph.md#example-adjacent-ids) / [ABC334 E](../tests/atcoder/abc334_e.cpp) / [ABC351 D](../tests/atcoder/abc351_d.cpp) |
| 巨大なグリッドの疎な壁・連結成分の面積と端への接触 | [sparse_grid_components.hpp](../grid_graph/sparse_grid_components.hpp) | `sparse_grid_components`, `SparseGridComponent` | [壁だけで連結成分を数える](grid-graph.md#example-sparse-grid-components) / [ABC361 G](../tests/atcoder/abc361_g.cpp) |
| 通常のグラフに変換 | [to_graph.hpp](../grid_graph/to_graph.hpp) | `grid_to_graph`, `grid_to_weighted_graph` | [隣接リストに変換してワープ辺を足す](grid-graph.md#example-to-graph) / [ABC334 G](../tests/atcoder/abc334_g.cpp) |
| 2 次元累積和・いもす法 | [prefix_sum_2d.hpp](../grid_graph/prefix_sum_2d.hpp) | `PrefixSum2D(rows, ch)`, `PrefixSum2D(h, w, f)`, `add` → `build` → `sum` または `add_rect` → `build` → `get`、周期盤面は `periodic_sum` | [ABC331 D](../tests/atcoder/abc331_d.cpp) / [ABC354 D](../tests/atcoder/abc354_d.cpp) / [ABC434 D](../tests/atcoder/abc434_d.cpp) / [ABC461 D](../tests/atcoder/abc461_d.cpp) / [ABC311 G](../tests/atcoder/abc311_g.cpp) / [ABC228 F](../tests/atcoder/abc228_f.cpp) |
| 格子グラフ関連ヘッダのまとめ読み込み | [grid.hpp](../grid_graph/grid.hpp) | `Grid`, `GridPos`, `grid_bfs`, `grid_dijkstra` | — |

<a name="section-grid-tiling"></a>

## 文字グリッド

[説明と使用例をまとめて読む](grid-tiling.md)

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 文字グリッドをピースで敷き詰める | [grid_tiling.hpp](../grid_graph/grid_tiling.hpp) | `StringGrid`, `StringGrid::bounding_box`, `StringGrid::trim`, `StringGrid::rotate90`, `StringGrid::can_tile`, `TilingOptions` | [小さな盤面にピースを敷き詰める](grid-tiling.md#example-grid-tiling) / [ABC322 D](../tests/atcoder/abc322_d.cpp) / [ABC390 C](../tests/atcoder/abc390_c.cpp) / [ABC218 C](../tests/atcoder/abc218_c.cpp) / [ABC345 D](../tests/atcoder/abc345_d.cpp) |

<a name="section-sequences"></a>

## 列の探索と数え上げ

[説明と使用例をまとめて読む](sequences.md)

[部分和・ナップサック・DP](#seq-dp) · [区間の探索・割当・累積和](#seq-interval) · [区間クエリ・Mo 法](#seq-query)

<a name="seq-dp"></a>

### 部分和・ナップサック・DP

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 部分和の可否・ビット集合・添字復元 | [subset_sum_bitset.hpp](../algorithm/subset_sum_bitset.hpp) | `subset_sum_bitset`, `subset_sum_restore` | [部分和をビット並列で判定・復元する](sequences.md#example-subset-sum-bitset) / [ABC271 D](../tests/atcoder/abc271_d.cpp) / [ABC204 D](../tests/atcoder/abc204_d.cpp) |
| 動的部分和・追加と削除・部分集合数 | [dynamic_subset_sum.hpp](../algorithm/dynamic_subset_sum.hpp) | `DynamicSubsetSum` | [正整数を出し入れしながら部分和を数える](sequences.md#example-dynamic-subset-sum) / [ABC321 F](../tests/atcoder/abc321_f.cpp) / [ABC222 E](../tests/atcoder/abc222_e.cpp) |
| 個数別・閾値未満の部分集合和の個数と総和・半分全列挙 | [subset_sum_by_size.hpp](../algorithm/subset_sum_by_size.hpp) | `SubsetSumStats`, `subset_sum_less_by_size` | [選ぶ個数ごとに部分集合を数える](sequences.md#example-subset-sum-by-size) / [ABC464 F](../tests/atcoder/abc464_f.cpp) |
| 部分集合和の列挙・和が 0 の部分列への分割・授受の復元 | [zero_sum_partision.hpp](../algorithm/zero_sum_partision.hpp) | `subset_sums`, `zero_sum_partition_count`, `greedy_transport`, `min_balance_transfers` | [ABC374 C](../tests/atcoder/abc374_c.cpp) / [ABC432 F](../tests/atcoder/abc432_f.cpp) |
| 指定区間の品物で容量以下の最大価値を一括計算 | [range_knapsack.hpp](../algorithm/range_knapsack.hpp) | `RangeKnapsackQuery`, `range_knapsack` | [区間ごとの 0-1 ナップサック](sequences.md#example-range-knapsack) / [ABC426 G](../tests/atcoder/abc426_g.cpp) |
| 0-1 ナップサックで各品物を必ず選ぶ・外す場合の最大価値 | [knapsack_item_optima.hpp](../algorithm/knapsack_item_optima.hpp) | `knapsack_item_optima` | [ABC441 F](../tests/atcoder/abc441_f.cpp) |
| ナップサック・個数制限つき／無制限 | [knapsack.hpp](../algorithm/knapsack.hpp) | `KnapsackItem`, `knapsack_bounded`, `knapsack_bounded_small_weight`, `knapsack_unbounded`, `knapsack_01_meet_in_the_middle` | [ABC032 D](../tests/atcoder/abc032_d.cpp) / [ABC442 G](../tests/atcoder/abc442_g.cpp) / [ABC341 F](../tests/atcoder/abc341_f.cpp) |
| 隣接する要素を同時に選ばない最大部分和 | [non_adjacent_sum.hpp](../algorithm/non_adjacent_sum.hpp) | `max_nonadjacent_sum` | [ABC162 F](../tests/atcoder/abc162_f.cpp) |
| 添字の間隔を空け、選ぶ個数ごとに和を最大化 | [max_spaced_sum_by_size.hpp](../algorithm/max_spaced_sum_by_size.hpp) | `max_spaced_sum_by_size` | [間隔と個数を指定した最大和](sequences.md#example-max-spaced-sum-by-size) / [ABC383 G](../tests/atcoder/abc383_g.cpp) |
| 高々 K 個の重ならない部分配列の最大総和 | [max_disjoint_subarray_sum.hpp](../algorithm/max_disjoint_subarray_sum.hpp) | `max_disjoint_subarray_sum` | [ABC466 E](../tests/atcoder/abc466_e.cpp) |
| 隣への右移動だけで非減少列にする最少回数と復元 | [nondecreasing_right_transfers.hpp](../algorithm/nondecreasing_right_transfers.hpp) | `nondecreasing_right_transfers` | [ABC459 F](../tests/atcoder/abc459_f.cpp) |
| 接頭辞の最良値 | [best_prefix.hpp](../algorithm/best_prefix.hpp) | `BestPrefix`, `BestMaxPrefix`, `BestMinPrefix` | [ABC263 D](../tests/atcoder/abc263_d.cpp) |
| 桁 DP・桁位置による制約・最終状態ごとの数え上げ | [digit_dp.hpp](../algorithm/digit_dp.hpp) | `digit_dp`, `digit_dp_range`, `digit_dp_fold` | [ABC387 C](../tests/atcoder/abc387_c.cpp) / [ABC154 E](../tests/atcoder/abc154_e.cpp) / [ABC465 E](../tests/atcoder/abc465_e.cpp) / [CF 628D](../tests/codeforces/cf628d.cpp) / [ABC295 F](../tests/atcoder/abc295_f.cpp) / [ABC235 F](../tests/atcoder/abc235_f.cpp) |
| 増加部分列の個数 | [count_increasing_subsequences.hpp](../algorithm/count_increasing_subsequences.hpp) | `count_increasing_subsequences` | [長さを指定して増加部分列を数える](sequences.md#example-count-increasing-subsequences) |
| 最長増加部分列（LIS）・いずれかの LIS に使える添字 | [lis.hpp](../algorithm/lis.hpp) | `lis_length`, `lis_restore`, `lis_in_any` | [転倒数と最長増加部分列の復元](sequences.md#example-inversion-num) / [ABC354 F](../tests/atcoder/abc354_f.cpp) / [ABC369 F](../tests/atcoder/abc369_f.cpp) / [ABC439 E](../tests/atcoder/abc439_e.cpp) / [ABC457 G](../tests/atcoder/abc457_g.cpp) |
| Slope Trick・凸区分線形関数の最小値 | [slope_trick.hpp](../algorithm/slope_trick.hpp) | `SlopeTrick` | [絶対誤差の合計を最小にして非減少列に直す（Slope Trick）](sequences.md#example-slope-trick) / [ABC307 G](../tests/atcoder/abc307_g.cpp) |

<a name="seq-interval"></a>

### 区間の探索・割当・累積和

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 条件を満たす組の総数・行ごとに縮む境界の列挙 | [monotone_prefix.hpp](../algorithm/monotone_prefix.hpp) | `count_monotone_prefix`, `for_each_monotone_prefix` | [使い方](sequences.md#example-monotone-prefix) / [ABC389 D](../tests/atcoder/abc389_d.cpp) / [ABC321 D](../tests/atcoder/abc321_d.cpp) / [ABC246 D](../tests/atcoder/abc246_d.cpp) / [ABC461 D](../tests/atcoder/abc461_d.cpp) |
| 尺取り法（しゃくとり法）・条件を満たす区間の長さや個数 | [two_pointers.hpp](../algorithm/two_pointers.hpp) | `shakutori_max`, `shakutori_min`, `max_subarray_length`, `count_subarrays_max` | [異なる値が 2 種類以下の最長区間（尺取り法）](sequences.md#example-two-pointers) / [ABC381 D](../tests/atcoder/abc381_d.cpp) / [ABC130 D](../tests/atcoder/abc130_d.cpp) / [ABC444 E](../tests/atcoder/abc444_e.cpp) / [ABC258 E](../tests/atcoder/abc258_e.cpp) / [ABC260 E](../tests/atcoder/abc260_e.cpp) |
| 部分区間の和が指定値・範囲内：個数・長さ | [zero_sum_ranges.hpp](../algorithm/zero_sum_ranges.hpp) | `count_subarray_sum`, `count_subarray_sum_in_range` | [負の値を含む列で総和が指定範囲に入る区間の個数と最短長](sequences.md#example-zero-sum-ranges) / [ABC233 D](../tests/atcoder/abc233_d.cpp) |
| 並列二分探索 | [parallel_binary_search.hpp](../algorithm/parallel_binary_search.hpp) | `parallel_binary_search` | [共通の更新列に対する並列二分探索](sequences.md#example-parallel-binary-search) / [ABC394 G](../tests/atcoder/abc394_g.cpp) |
| 区間の併合・最小被覆・タイルの敷き詰め | [interval_tiling.hpp](../algorithm/interval_tiling.hpp) | `merge_intervals`, `min_interval_cover`, `min_interval_cover_count`, `min_tiles_to_cover` | [ABC256 D](../tests/atcoder/abc256_d.cpp) / [AWC0228 E](../tests/atcoder/awc0228_e.cpp) / [ABC257 G](../tests/atcoder/abc257_g.cpp) |
| 長さに上限のある区間加算で非負整数列をちょうど作る最小回数 | [bounded_interval_add.hpp](../algorithm/bounded_interval_add.hpp) | `min_bounded_interval_add_count` | [使い方](sequences.md#example-bounded-interval-add) / [ABC490 E](../tests/atcoder/abc490_e.cpp) |
| 半開区間への重複なし整数割当・最大件数・復元 | [interval_assignment.hpp](../algorithm/interval_assignment.hpp) | `interval_assignment`, `IntervalAssignment` | [区間に別々の整数を割り当てる](sequences.md#example-interval-assignment) / [ABC325 D](../tests/atcoder/abc325_d.cpp) / [ABC214 E](../tests/atcoder/abc214_e.cpp) |
| 個数を均等に分配 | [fair_distribution.hpp](../algorithm/fair_distribution.hpp) | `FairDistribution` | [ABC208 C](../tests/atcoder/abc208_c.cpp) |
| 一次元累積和・累積値の配列（先頭は 0） | [util.hpp](../utility/util.hpp) | `prefix_sums` | [区間和・累積値を求める](sequences.md#example-prefix-sums) / [ABC321 D](../tests/atcoder/abc321_d.cpp) / [ABC441 E](../tests/atcoder/abc441_e.cpp) / [ABC405 F](../tests/atcoder/abc405_f.cpp) / [ABC381 E](../tests/atcoder/abc381_e.cpp) / [ABC356 E](../tests/atcoder/abc356_e.cpp) / [ABC378 E](../tests/atcoder/abc378_e.cpp) / [ABC253 E](../tests/atcoder/abc253_e.cpp) / [EDPC N](../tests/atcoder/dp_n.cpp) / [ABC387 F](../tests/atcoder/abc387_f.cpp) |
| 二次元累積和・二次元いもす | [cumulative_sum_2D.hpp](../algorithm/cumulative_sum_2D.hpp) | `CumulativeSum2D`, `Imos2D` | [長方形の一括加算と領域の総和](sequences.md#example-cumulative-sum-2d) / [ABC203 D](../tests/atcoder/abc203_d.cpp) |
| 任意次元の累積和・直方体や高次元の箱の総和 | [cumulative_sum_nd.hpp](../algorithm/cumulative_sum_nd.hpp) | `CumulativeSumND` | [任意次元の箱の中の合計](sequences.md#example-cumulative-sum-nd) / [ABC366 D](../tests/atcoder/abc366_d.cpp) / [ABC465 F](../tests/atcoder/abc465_f.cpp) |
| 平面走査・点の重みの矩形和・矩形加算 | [plane_sweap.hpp](../algorithm/plane_sweap.hpp) | `RectangleSum`, `PointAddRectangleSum`, `RectangleAddPointGet`, `RectangleIntersectionAreaSum` | [ABC477 F](../tests/atcoder/abc477_f.cpp) / [ABC231 F](../tests/atcoder/abc231_f.cpp) / [ABC211 F](../tests/atcoder/abc211_f.cpp) / [ABC133 F](../tests/atcoder/abc133_f.cpp) |
| `x <= X`, `y >= Y` を満たす点の重みの和 | [plane_sweap.hpp](../algorithm/plane_sweap.hpp) | `RectangleSum::add_query_le_ge` | [2つの座標条件に合う点を数える](geometry.md#example-rectangle-sum-le-ge) / [ABC231 F](../tests/atcoder/abc231_f.cpp) / [ABC489 E](../tests/atcoder/abc489_e.cpp) |
| 左で一番近い、自分より大きい要素（単調スタック） | [util.hpp](../utility/util.hpp) | `previous_greater_indices` | [ABC433 B](../tests/atcoder/abc433_b.cpp) / [ABC359 E](../tests/atcoder/abc359_e.cpp) / [ABC379 F](../tests/atcoder/abc379_f.cpp) / [ABC480 G](../tests/atcoder/abc480_g.cpp) / [ABC478 F](../tests/atcoder/abc478_f.cpp) / [ABC234 G](../tests/atcoder/abc234_g.cpp) |
| 座標圧縮（重複をまとめて順位と復元表を作る） | [util.hpp](../utility/util.hpp) | `coordinate_compress` | [順位から元の値を復元する](sequences.md#example-coordinate-compress) / [ABC213 C](../tests/atcoder/abc213_c.cpp) / [ABC479 F](../tests/atcoder/abc479_f.cpp) / [ABC384 G](../tests/atcoder/abc384_g.cpp) / [ABC232 G](../tests/atcoder/abc232_g.cpp) |
| 順列から各値の位置を求める（逆順列） | [util.hpp](../utility/util.hpp) | `inverse_permutation` | [順列から値の現在位置を求める](sequences.md#example-inverse-permutation) / [ABC279 E](../tests/atcoder/abc279_e.cpp) / [ABC350 C](../tests/atcoder/abc350_c.cpp) |

<a name="seq-query"></a>

### 区間クエリ・Mo 法

区間内の種類数は `range_distinct`、指定値の出現回数は [WaveletMatrix](#ds-order)、最頻値は `range_mode`。

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 更新なしの区間内の種類数（異なる値の個数） | [range_distinct.hpp](../algorithm/range_distinct.hpp) | `range_distinct` | [各区間に含まれる値の種類数](sequences.md#example-range-distinct) / [ABC174 F](../tests/atcoder/abc174_f.cpp) |
| 一点代入を挟む区間内の種類数（異なる値の個数・更新付き Mo） | [range_distinct_with_updates.hpp](../algorithm/range_distinct_with_updates.hpp) | `RangeDistinctEvent` | [点代入を挟む区間の種類数](sequences.md#example-range-distinct-with-updates) |
| 区間内の値をしきい値と比較して数える | [range_count_at_least.hpp](../algorithm/range_count_at_least.hpp) | `range_count_at_least` | [区間内で k 回以上現れる値の種類数を数える](sequences.md#example-range-count-at-least) |
| 区間の最頻値・頻度・Mo | [range_mode.hpp](../algorithm/range_mode.hpp) | `range_mode`, `RangeMode` | [区間の最頻値とその出現回数を求める](sequences.md#example-range-mode) |
| 区間内にない最小の非負整数・mex | [range_mex.hpp](../algorithm/range_mex.hpp) | `range_mex` | [区間に含まれない最小の非負整数（mex）](sequences.md#example-range-mex) / [ABC194 E](../tests/atcoder/abc194_e.cpp) |
| 区間内の同値要素の最短距離 | [range_min_equal_distance.hpp](../algorithm/range_min_equal_distance.hpp) | `range_min_equal_distance` | [同じ値が現れる最短間隔を区間ごとに求める](sequences.md#example-range-min-equal-distance) / [ABC395 C](../tests/atcoder/abc395_c.cpp) |
| 配列全体の転倒数（昇順までの隣接交換回数） | [inversion_num.hpp](../algorithm/inversion_num.hpp) | `inversion_number` | [転倒数と最長増加部分列の復元](sequences.md#example-inversion-num) / [ABC306 F](../tests/atcoder/abc306_f.cpp) / [ABC488 E](../tests/atcoder/abc488_e.cpp) / [ABC264 D](../tests/atcoder/abc264_d.cpp) / [ABC441 E](../tests/atcoder/abc441_e.cpp) / [ABC479 F](../tests/atcoder/abc479_f.cpp) / [ABC380 G](../tests/atcoder/abc380_g.cpp) / [AWC0229 E](../tests/atcoder/awc0229_e.cpp) / [ARC075 E](../tests/atcoder/arc075_c.cpp) / [ABC190 F](../tests/atcoder/abc190_f.cpp) / [ABC396 F](../tests/atcoder/abc396_f.cpp) / [ABC378 E](../tests/atcoder/abc378_e.cpp) |
| 二つの列を一致させる最小隣接交換回数（重複可） | [adjacent_swap_distance.hpp](../algorithm/adjacent_swap_distance.hpp) | `adjacent_swap_distance` | [二つの列の最小隣接交換回数](sequences.md#example-adjacent-swap-distance) / [ARC120 C](../tests/atcoder/arc120_c.cpp) / [ARC088 E](../tests/atcoder/arc088_c.cpp) |
| 任意の二点を交換して安定ソートする最小回数 | [inversion_num.hpp](../algorithm/inversion_num.hpp) | `min_swaps_to_sort` | [隣接交換との違い](sequences.md#example-adjacent-swap-distance) |
| 窓をずらす・尺取りしながら転倒数を求める | [inversion_window.hpp](../algorithm/inversion_window.hpp) | `InversionWindow::move_to` | [窓を動かしながら転倒数を求める](sequences.md#example-inversion-window) / [ABC380 G](../tests/atcoder/abc380_g.cpp) / [ABC452 F](../tests/atcoder/abc452_f.cpp) |
| 区間の転倒数・Mo | [range_inversions.hpp](../algorithm/range_inversions.hpp) | `range_inversions` | [各区間の転倒数](sequences.md#example-range-inversions) |
| 区間内の部分集合 XOR の最大値・XOR 基底 | [range_max_subset_xor.hpp](../algorithm/range_max_subset_xor.hpp) | `RangeSubsetXorQuery` | [区間内の部分集合で XOR の最大値を求める](sequences.md#example-range-max-subset-xor) / [CF 1100F](../tests/codeforces/cf1100f.cpp) |
| 区間 LIS・最長増加／非減少部分列の長さ | [range_lis.hpp](../algorithm/range_lis.hpp) | `range_lis` | [各区間の最長増加部分列の長さ](sequences.md#example-range-lis) |
| 区間ごとに値の出現回数に応じた点数を合計（ペア数・三つ組数など） | [range_frequency_sum.hpp](../algorithm/range_frequency_sum.hpp) | `range_frequency_sum` | [使い方](sequences.md#example-range-frequency-sum) / [ABC242 G](../tests/atcoder/abc242_g.cpp) / [ABC293 G](../tests/atcoder/abc293_g.cpp) |
| 更新のない列の区間クエリを、端の追加・削除でまとめて処理（Mo 法） | [mo.hpp](../algorithm/mo.hpp) | `mo` | [左右端の出し入れ（Mo 法）](sequences.md#example-mo) / [ABC238 G](../tests/atcoder/abc238_g.cpp) |
| 平面上の点を縦の帯に分けて蛇行する順序を作る | [mo.hpp](../algorithm/mo.hpp) | `mo_order` | [点の巡回順を作る](sequences.md#example-mo-order) / [ABC448 F](../tests/atcoder/abc448_f.cpp) / [ABC384 G](../tests/atcoder/abc384_g.cpp) |

<a name="section-math"></a>

## 数学

[説明と使用例をまとめて読む](math.md)

[ModInt・組合せ](#math-count) · [整数・合同式・分数](#math-int) · [素数・約数・数論関数](#math-primes) · [行列・XOR 基底・線形漸化式](#math-matrix) · [畳み込み・集合冪級数](#math-convolution) · [多項式・形式的冪級数](#math-polynomial)

<a name="math-count"></a>

### ModInt・組合せ

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 固定法・実行時に決める法での計算（ModInt） | [modint.hpp](../math/modint.hpp) | `StaticModInt`, `DynamicModInt`, `mint`, `mint998244353`, `mint1000000007`, `dmint` | [行列累乗と連立一次方程式](math.md#example-matrix) / [ABC293 E](../tests/atcoder/abc293_e.cpp) / [ABC334 E](../tests/atcoder/abc334_e.cpp) / [ABC332 F](../tests/atcoder/abc332_f.cpp) / [ABC356 D](../tests/atcoder/abc356_d.cpp) / [ABC357 D](../tests/atcoder/abc357_d.cpp) / [ABC360 E](../tests/atcoder/abc360_e.cpp) |
| 998244353 での Montgomery 乗算 | [modint_fast.hpp](../math/modint_fast.hpp) | `fps_mint` | [法と組合せの選び方](math.md#example-combination) |
| 2 個を選ぶ組数（整数、前計算不要） | [util.hpp](../utility/util.hpp) | `choose2` | [2 個を選ぶ組数](math.md#example-choose2) / [ABC350 D](../tests/atcoder/abc350_d.cpp) / [ABC353 E](../tests/atcoder/abc353_e.cpp) / [ABC306 F](../tests/atcoder/abc306_f.cpp) / [ABC461 D](../tests/atcoder/abc461_d.cpp) / [ABC248 E](../tests/atcoder/abc248_e.cpp) |
| 組合せ・多項係数・カタラン数 | [combination.hpp](../math/combination.hpp) | `Combination`, `multinomial`, `C_large`, `PascalCombination` | [法と組合せの選び方](math.md#example-combination) / [ABC358 E](../tests/atcoder/abc358_e.cpp) / [ABC145 D](../tests/atcoder/abc145_d.cpp) / [ABC483 G](../tests/atcoder/abc483_g.cpp) / [ABC459 E](../tests/atcoder/abc459_e.cpp) / [ABC453 E](../tests/atcoder/abc453_e.cpp) / [ABC458 E](../tests/atcoder/abc458_e.cpp) / [ABC433 F](../tests/atcoder/abc433_f.cpp) / [ABC470 F](../tests/atcoder/abc470_f.cpp) / [ARC115 D](../tests/atcoder/arc115_d.cpp) / [ABC331 G](../tests/atcoder/abc331_g.cpp) / [ABC034 C](../tests/atcoder/abc034_c.cpp) / [ABC217 F](../tests/atcoder/abc217_f.cpp) |
| 巨大盤面の少数の壁を避ける右・下の経路数 | [count_monotone_paths_avoiding.hpp](../math/count_monotone_paths_avoiding.hpp) | `count_monotone_paths_avoiding<Mint>` | [使い方](math.md#example-monotone-paths-avoiding) / [EDPC Y](../tests/atcoder/dp_y.cpp) |
| 大きな n の組合せを合成数の法で計算 | [composite_binomial.hpp](../math/composite_binomial.hpp) | `CompositeBinomial` | [n が大きく法が合成数のときの組合せ](math.md#example-composite-binomial) |
| q 二項係数・ガウス二項係数（q-Lucas） | [q_binomial_coefficient.hpp](../math/q_binomial_coefficient.hpp) | `QBinomialCoefficient` | [素数を法として q 二項係数を求める](math.md#example-q-binomial-coefficient) |
| 第 2 種スターリング数・集合の分割数 | [stirling_second_kind_small_prime.hpp](../math/stirling_second_kind_small_prime.hpp) | `StirlingSecondKindSmallPrime` | [小さい素数を法として第 2 種スターリング数を求める](math.md#example-stirling-second-kind-small-prime) |
| 符号付き第 1 種スターリング数・下降階乗の係数 | [stirling_first_kind_small_prime.hpp](../math/stirling_first_kind_small_prime.hpp) | `StirlingFirstKindSmallPrime` | [小さい素数を法として符号付き第 1 種スターリング数を求める](math.md#example-stirling-first-kind-small-prime) |
| 大きな n の階乗・n! mod 998244353 | [large_factorial.hpp](../math/large_factorial.hpp) | `large_factorial` | [大きな n の階乗を 998244353 で割った余り](math.md#example-large-factorial) |
| 二項係数の累積和・部分和 | [binomial_prefix_sum.hpp](../math/binomial_prefix_sum.hpp) | `binomial_prefix_sum` | [二項係数の累積和をまとめて求める](math.md#example-binomial-prefix-sum) |
| 正の重みを何個ずつ使うかで指定の和を作る組数（法998244353） | [count_unbounded_sum.hpp](../math/count_unbounded_sum.hpp) | `count_unbounded_sum` | [各重みを何回でも選んで目標の和を作る](math.md#example-count-unbounded-sum) / [ABC198 F](../tests/atcoder/abc198_f.cpp) / [ABC436 G](../tests/atcoder/abc436_g.cpp) |
| 各項の上下限つき非減少列・格子経路 | [count_nondecreasing_sequences.hpp](../math/count_nondecreasing_sequences.hpp) | `count_nondecreasing_sequences` | [位置ごとに上下限がある広義単調増加列を数える](math.md#example-count-nondecreasing-sequences) / [ABC222 D](../tests/atcoder/abc222_d.cpp) |
| 撹乱順列・完全順列の個数（モンモール数） | [montmort.hpp](../math/montmort.hpp) | `montmort_numbers_mod` | [撹乱順列（モンモール数）を数える](math.md#example-montmort) |
| 置換群の位数・Schreier–Sims 法 | [permutation_group_order.hpp](../math/permutation_group_order.hpp) | `permutation_group_order` | [生成元から置換群の位数を求める](math.md#example-permutation-group-order) |

<a name="math-int"></a>

### 整数・合同式・分数

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 拡張 GCD・逆元・合同式・中国剰余定理（CRT） | [ext_gcd.hpp](../math/ext_gcd.hpp) | `ext_gcd`, `mod_inv`, `linear_congruence`, `crt` | [合同式を解く](math.md#example-ext-gcd) / [ABC186 E](../tests/atcoder/abc186_e.cpp) / [ABC193 E](../tests/atcoder/abc193_e.cpp) / [ABC340 F](../tests/atcoder/abc340_f.cpp) / [ABC465 G](../tests/atcoder/abc465_g.cpp) / [ABC371 G](../tests/atcoder/abc371_g.cpp) |
| 上限以内の最小公倍数（超過なら -1） | [util.hpp](../utility/util.hpp) | `lcm_at_most` | [使い方](math.md#example-lcm-at-most) / [典型90 038](../tests/atcoder/typical90_038.cpp) / [ABC150 D](../tests/atcoder/abc150_d.cpp) |
| 巨大な周期を扱う中国剰余定理（指定した法で出力） | [crt_mod.hpp](../math/crt_mod.hpp) | `crt_mod` | [巨大な周期の連立合同式（拡張 Garner 法）](math.md#example-crt-mod) |
| 剰余がしきい値未満になる個数 | [count_mod_less.hpp](../math/count_mod_less.hpp) | `count_mod_less` | [等差数列の剰余が指定範囲に入る個数を数える](math.md#example-count-mod-less) / [ABC356 D](../tests/atcoder/abc356_d.cpp) / [ABC465 G](../tests/atcoder/abc465_g.cpp) |
| 合同式の乗法位数 | [multiplicative_order.hpp](../math/multiplicative_order.hpp) | `multiplicative_order` | [合同式の乗法位数を求める](math.md#example-multiplicative-order) / [ABC487 E](../tests/atcoder/abc487_e.cpp) |
| 合同式の離散対数 | [discrete_log.hpp](../math/discrete_log.hpp) | `discrete_log` | [離散対数の最小非負解を求める](math.md#example-discrete-log) / [ABC270 G](../tests/atcoder/abc270_g.cpp) |
| 素数と原始根を固定した離散対数 | [fixed_discrete_log.hpp](../math/fixed_discrete_log.hpp) | `FixedDiscreteLog` | [素数と原始根を固定して離散対数を求める](math.md#example-fixed-discrete-log) |
| 素数法での平方根 | [mod_sqrt.hpp](../math/mod_sqrt.hpp) | `mod_sqrt` | [素数を法とする平方根を求める](math.md#example-mod-sqrt) |
| 素数法での k 乗根 | [kth_root_mod.hpp](../math/kth_root_mod.hpp) | `kth_root_mod` | [素数を法とする k 乗根を求める](math.md#example-kth-root-mod) |
| テトレーション・累乗塔の剰余 | [tetration_mod.hpp](../math/tetration_mod.hpp) | `tetration_mod` | [テトレーションの余りを求める](math.md#example-tetration-mod) |
| 長方形内の一次不定方程式の整数解数 | [count_diophantine.hpp](../math/count_diophantine.hpp) | `count_diophantine` | [長方形内の一次不定方程式の解の個数](math.md#example-count-diophantine) / [ABC315 G](../tests/atcoder/abc315_g.cpp) |
| 一次式の床関数の和・添字との積の和・二乗和 | [floor_sum_moments.hpp](../math/floor_sum_moments.hpp) | `FloorSumMoments`, `floor_sum_moments` | [床関数の二次集計](math.md#example-floor-sum-moments) / [ABC402 G](../tests/atcoder/abc402_g.cpp) |
| 一次式を割って切り捨てた値の和 | [floor_sum.hpp](../math/floor_sum.hpp) | `floor_sum` | [切り捨ての和と商が一定の区間](math.md#example-floor-sum) / [ABC488 G](../tests/atcoder/abc488_g.cpp) / [ABC443 G](../tests/atcoder/abc443_g.cpp) |
| 一次分数の床関数が取る異なる値の個数 | [floor_linear_fraction.hpp](../math/floor_linear_fraction.hpp) | `count_distinct_floor_fraction` | [分母も一次式の床関数の種類数](math.md#example-floor-linear-fraction) / [ABC491 F](../tests/atcoder/abc491_f.cpp) |
| 整数除算の商が一定の区間 | [util.hpp](../utility/util.hpp) | `for_each_quotient` | [切り捨ての和と商が一定の区間](math.md#example-floor-sum) / [ABC172 D](../tests/atcoder/abc172_d.cpp) / [ABC230 E](../tests/atcoder/abc230_e.cpp) |
| 符号付き多倍長整数の比較・四則演算・剰余 | [big_integer.hpp](../math/big_integer.hpp) | `BigInt` | [使い方](math.md#example-big-integer) / [ABC233 E](../tests/atcoder/abc233_e.cpp) |
| 多倍長整数の除算・商と余り（10 進・16 進） | [big_integer_division.hpp](../math/big_integer_division.hpp) | `big_integer_divmod` | [多倍長整数を割る](math.md#example-big-integer-division) |
| 整数の k 乗根・累乗数判定 | [util.hpp](../utility/util.hpp), [perfect_power.hpp](../math/perfect_power.hpp) | `kth_root_integer`, `is_perfect_power` | [ABC250 D](../tests/atcoder/abc250_d.cpp) / [ABC412 E](../tests/atcoder/abc412_e.cpp) |
| 完全累乗数・重複を除いた個数 | [count_perfect_powers.hpp](../math/count_perfect_powers.hpp) | `count_perfect_powers` | [ABC361 F](../tests/atcoder/abc361_f.cpp) |
| 平方根・有理数・実数の分数近似 | [stern_brocot_tree.hpp](../math/stern_brocot_tree.hpp) | `sqrt_approximation`, `sqrt_bounds`, `limit_denominator`, `stern_brocot_search`, `SternBrocotTree` | [分母の上限を指定して平方根を近似する](math.md#example-stern-brocot-tree) / [ABC488 G](../tests/atcoder/abc488_g.cpp) / [ABC333 G](../tests/atcoder/abc333_g.cpp) |
| 丸め誤差のない分数の計算・比較 | [rational.hpp](../math/rational.hpp) | `Rational` | [境界時刻を正確な分数として比較する](math.md#example-rational) / [ABC274 F](../tests/atcoder/abc274_f.cpp) / [ABC479 G](../tests/atcoder/abc479_g.cpp) |
| 等差数列・等比数列の列挙 | [enumerate_sequence.hpp](../math/enumerate_sequence.hpp) | `seq::ap_range`, `seq::gp_take` | [ABC340 A](../tests/atcoder/abc340_a.cpp) |
| 逆元を使わず、累乗と等比和を同時に計算 | [util.hpp](../utility/util.hpp) | `geometric_power_sum` | [ABC448 E](../tests/atcoder/abc448_e.cpp) / [ABC212 H](../tests/atcoder/abc212_h.cpp) |
| ガウス整数の GCD | [gaussian_gcd.hpp](../math/gaussian_gcd.hpp) | `gaussian_gcd` | [ガウス整数の最大公約数を求める](math.md#example-gaussian-gcd) |
| 二平方和・平方数 2 個の和 | [two_square_sum.hpp](../math/two_square_sum.hpp) | `two_square_sum` | [二平方和の表し方を列挙する](math.md#example-two-square-sum) |
| Nim 積・ニム積・ニム数の乗算 | [nim_product.hpp](../math/nim_product.hpp) | `nim_product` | [64 ビット整数の Nim 積を求める](math.md#example-nim-product) |

<a name="math-primes"></a>

### 素数・約数・数論関数

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 素数判定・素因数分解（単体・区間）・約数・数論関数 | [prime.hpp](../math/prime.hpp) | `PrimeSieve`, `prime::is_prime`, `prime::factorize`, `prime::divisors`, `prime::divisor_sum`, `prime::primes_in_range`, `prime::factorize_range` | [素因数分解・約数・数論関数](math.md#example-prime) / [ABC280 D](../tests/atcoder/abc280_d.cpp) / [ABC400 E](../tests/atcoder/abc400_e.cpp) / [ABC284 D](../tests/atcoder/abc284_d.cpp) / [区間内の各整数をまとめて素因数分解](math.md#example-factorize-range) / [ABC227 G](../tests/atcoder/abc227_g.cpp) / [ABC445 E](../tests/atcoder/abc445_e.cpp) / [ABC371 G](../tests/atcoder/abc371_g.cpp) / [ABC210 F](../tests/atcoder/abc210_f.cpp) / [ABC238 G](../tests/atcoder/abc238_g.cpp) / [ABC191 F](../tests/atcoder/abc191_f.cpp) / [ARC197 C](../tests/atcoder/arc197_c.cpp) / [ABC248 G](../tests/atcoder/abc248_g.cpp) / [ABC230 G](../tests/atcoder/abc230_g.cpp) |
| 階乗に含まれる指定素数の指数 | [prime.hpp](../math/prime.hpp) | `prime::factorial_prime_exponent` | [使い方](math.md#example-factorial-prime-exponent) / [ABC052 C](../tests/atcoder/abc052_c.cpp) / [ABC148 E](../tests/atcoder/abc148_e.cpp) |
| 素因数がすべて指定値以下の整数（平滑数）の個数 | [count_smooth_numbers.hpp](../math/count_smooth_numbers.hpp) | `count_smooth_numbers` | [使い方](math.md#example-count-smooth-numbers) / [ABC300 G](../tests/atcoder/abc300_g.cpp) |
| 半開区間の素数列挙・個数 | [fast_prime_sieve.hpp](../math/fast_prime_sieve.hpp) | `segmented_sieve`, `count_primes` | [ABC250 D](../tests/atcoder/abc250_d.cpp) / [ABC412 E](../tests/atcoder/abc412_e.cpp) |
| 大きな n 以下の素数の個数 | [fast_prime_count.hpp](../math/fast_prime_count.hpp) | `prime_pi` | — |
| 大きな M の約数だけでゼータ・メビウス変換 | [divisor_lattice.hpp](../math/divisor_lattice.hpp) | `DivisorLattice` | [M の約数だけで集計する](math.md#example-divisor-lattice) / [ABC349 F](../tests/atcoder/abc349_f.cpp) / [ABC304 F](../tests/atcoder/abc304_f.cpp) |
| オイラーのトーシェント関数の総和 | [summatory_totient.hpp](../math/summatory_totient.hpp) | `summatory_totient` | [オイラー関数の総和](math.md#example-summatory-totient) |
| 無平方数の個数・平方因子を持たない整数（square-free） | [count_squarefrees.hpp](../math/count_squarefrees.hpp) | `count_squarefrees` | [無平方数の個数](math.md#example-count-squarefrees) |
| 乗法的関数の総和・Min_25 篩 | [sum_of_multiplicative_function.hpp](../math/sum_of_multiplicative_function.hpp) | `sum_of_multiplicative_function` | [乗法的関数の総和](math.md#example-sum-of-multiplicative-function) |
| 乗法的関数の総和・大きな n（Min_25 篩・Fenwick 木） | [sum_of_multiplicative_function_large.hpp](../math/sum_of_multiplicative_function_large.hpp) | `sum_of_multiplicative_function_large` | [乗法的関数の総和を求める（大きな n）](math.md#example-sum-of-multiplicative-function-large) |
| ディリクレ積の累積和（商列・Dirichlet convolution） | [dirichlet_convolution.hpp](../math/convolution/dirichlet_convolution.hpp) | `dirichlet_convolution_prefix_sums` | [ディリクレ畳み込みの累積和を求める](math.md#example-dirichlet-convolution) |
| ディリクレ積の逆元・メビウス関数の累積和（Dirichlet inverse） | [dirichlet_inverse.hpp](../math/convolution/dirichlet_inverse.hpp) | `dirichlet_inverse_prefix_sums` | [ディリクレ積の逆元の累積和を求める](math.md#example-dirichlet-inverse) |

<a name="math-matrix"></a>

### 行列・XOR 基底・線形漸化式

漸化式が既知なら `linear_recurrence_nth`、先頭の値から係数も推定するなら `infer_linear_recurrence_nth`。

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 行列累乗・行列式・階数・逆行列・連立方程式 | [matrix.hpp](../math/matrix.hpp) | `Matrix<T>` | [行列累乗・逆行列と連立一次方程式](math.md#example-matrix) / [ABC305 G](../tests/atcoder/abc305_g.cpp) / [ABC293 E](../tests/atcoder/abc293_e.cpp) / [ABC360 E](../tests/atcoder/abc360_e.cpp) |
| GF(2)上の連立一次方程式・解空間の基底・逆行列 | [solve_gf2.hpp](../math/solve_gf2.hpp) | `solve_gf2`, `solve_gf2_space`, `inverse_gf2` | [XOR の連立方程式を解く](math.md#example-solve-gf2) / [ABC366 G](../tests/atcoder/abc366_g.cpp) |
| XOR 基底・部分集合 XOR の最大化 | [xor_basis.hpp](../math/xor_basis.hpp) | `XorBasis32`, `XorBasis64` | [ABC283 G](../tests/atcoder/abc283_g.cpp) / [ABC451 G](../tests/atcoder/abc451_g.cpp) |
| 余因子行列（随伴行列） | [adjugate_matrix.hpp](../math/adjugate_matrix.hpp) | `adjugate_matrix` | [余因子行列を求める](math.md#example-adjugate-matrix) |
| 交代行列のパフィアン（Pfaffian） | [pfaffian.hpp](../math/pfaffian.hpp) | `pfaffian` | [交代行列のパフィアンを求める](math.md#example-pfaffian) |
| 対称行列のハフニアン（Hafnian）・完全マッチング数 | [hafnian.hpp](../math/hafnian.hpp) | `hafnian` | [完全マッチングの重みの総和を求める（ハフニアン）](math.md#example-hafnian) |
| 特性多項式（Hessenberg 行列） | [characteristic_polynomial.hpp](../math/characteristic_polynomial.hpp) | `characteristic_polynomial` | [行列の特性多項式を求める](math.md#example-characteristic-polynomial) |
| 一次式を成分に持つ行列の行列式 det(A+xB) の全係数 | [determinant_linear.hpp](../math/determinant_linear.hpp) | `determinant_linear` | [使い方](math.md#example-determinant-linear) / [ABC323 G](../tests/atcoder/abc323_g.cpp) |
| 合成数を含む任意の法での行列式 | [matrix_det_arbitrary_mod.hpp](../math/matrix_det_arbitrary_mod.hpp) | `matrix_det_arbitrary_mod` | [合成数を含む任意の法での行列式](math.md#example-matrix-det-arbitrary-mod) |
| 疎行列の行列式（Wiedemann 法） | [sparse_matrix_det.hpp](../math/sparse_matrix_det.hpp) | `try_sparse_matrix_det` | [疎行列の行列式](math.md#example-sparse-matrix-det) |
| 線形漸化式の第 n 項・係数復元（Berlekamp–Massey 法） | [linear_recurrence.hpp](../math/polynomial/linear_recurrence.hpp) | `linear_recurrence`, `berlekamp_massey` | [線形漸化式の第 n 項を求める](math.md#example-linear-recurrence) |
| 線形漸化式の高速な第 n 項・先頭列からの外挿（Bostan–Mori 法） | [bostan_mori.hpp](../math/polynomial/bostan_mori.hpp) | `bostan_mori`, `linear_recurrence_nth`, `infer_linear_recurrence_nth` | [ボスタン–モリ法で遠い項を求める](math.md#example-bostan-mori) / [重み付き和の個数](math.md#example-count-unbounded-sum) |
| 線形漸化式の連続項・区間取得 | [linear_recurrence_range.hpp](../math/polynomial/linear_recurrence_range.hpp) | `linear_recurrence_range` | [線形漸化式の遠くの連続項を求める](math.md#example-linear-recurrence-range) |

<a name="math-convolution"></a>

### 畳み込み・集合冪級数

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 多項式の積・畳み込み・数論変換（NTT） | [convolution.hpp](../math/convolution/convolution.hpp) | `convolution`, `ntt` | [多項式とビット演算の畳み込み](math.md#example-convolution) / [ABC358 E](../tests/atcoder/abc358_e.cpp) / [ABC392 G](../tests/atcoder/abc392_g.cpp) / [ABC196 F](../tests/atcoder/abc196_f.cpp) |
| 係数を逐次追加して積を求める（オンライン畳み込み・Relaxed Convolution） | [relaxed_convolution.hpp](../math/convolution/relaxed_convolution.hpp) | `RelaxedConvolution` | [積を使って次の係数を決める](math.md#example-online-convolution) / [ABC315 Ex](../tests/atcoder/abc315_h.cpp) |
| 任意の法での畳み込み | [convolution_mod.hpp](../math/convolution/convolution_mod.hpp) | `convolution_mod` | [任意の法での畳み込み](math.md#example-convolution-mod) |
| 2⁶⁴ を法とする畳み込み | [convolution_mod_2_64.hpp](../math/convolution/convolution_mod_2_64.hpp) | `convolution_mod_2_64` | [2⁶⁴ を法とする畳み込み](math.md#example-convolution-mod-2-64) |
| 2⁶⁴ 元体・GF(2^64)・加法 FFT | [convolution_gf_2_64.hpp](../math/convolution/convolution_gf_2_64.hpp) | `convolution_gf_2_64` | [2⁶⁴ 元体での畳み込み](math.md#example-convolution-gf-2-64) |
| 大規模畳み込み・NTT の変換長を超える積 | [convolution_large.hpp](../math/convolution/convolution_large.hpp) | `convolution_large` | [変換長の上限を超える多項式の積](math.md#example-convolution-large) |
| 多変数多項式の積・打ち切り多次元畳み込み | [multivariate_convolution.hpp](../math/convolution/multivariate_convolution.hpp) | `multivariate_convolution` | [各変数の次数を制限して多項式を掛ける](math.md#example-multivariate-convolution) |
| 多変数多項式の積・多次元巡回畳み込み | [multivariate_convolution_cyclic.hpp](../math/convolution/multivariate_convolution_cyclic.hpp) | `multivariate_convolution_cyclic` | [各軸の端を折り返して多次元配列を畳み込む](math.md#example-multivariate-convolution-cyclic) |
| 2 冪を法とする乗法モノイド上の畳み込み | [mul_mod2n_convolution.hpp](../math/convolution/mul_mod2n_convolution.hpp) | `mul_mod2n_convolution` | [添字の積を 2 冪で割った余りごとに集計する](math.md#example-mul-mod2n-convolution) |
| 凸・凹な列の min-plus 畳み込み | [min_plus_convolution.hpp](../math/convolution/min_plus_convolution.hpp) | `min_plus_convolution_convex_arbitrary / convex_convex / concave_arbitrary` | [凸列・凹列の min-plus 畳み込み](math.md#example-min-plus-convolution) / [ABC348 G](../tests/atcoder/abc348_g.cpp) |
| 約数・倍数変換、GCD・LCM 畳み込み | [divisor_convolution.hpp](../math/convolution/divisor_convolution.hpp) | `divisor_zeta_transform`, `multiple_zeta_transform`, `gcd_convolution`, `lcm_convolution` | [最大公約数・最小公倍数ごとに積を集計する](math.md#example-divisor-convolution) / [ABC393 E](../tests/atcoder/abc393_e.cpp) / [ABC474 F](../tests/atcoder/abc474_f.cpp) / [ABC162 E](../tests/atcoder/abc162_e.cpp) / [AGC038 C](../tests/atcoder/agc038_c.cpp) |
| 約数・倍数方向の max・min・GCD 等の集約 | [divisor_convolution.hpp](../math/convolution/divisor_convolution.hpp) | `divisor_fold`, `multiple_fold` | [使い方](math.md#example-divisor-fold) / [ABC393 E](../tests/atcoder/abc393_e.cpp) |
| OR・AND・XOR 畳み込み、XOR の順変換・逆変換 | [bitwise_convolution.hpp](../math/convolution/bitwise_convolution.hpp) | `or_convolution`, `and_convolution`, `xor_convolution`, `xor_transform` | [多項式とビット演算の畳み込み](math.md#example-convolution) / [XOR 変換](math.md#example-xor-transform) / [ABC367 G](../tests/atcoder/abc367_g.cpp) / [ABC212 H](../tests/atcoder/abc212_h.cpp) |
| 巡回シフトした列と固定列の内積を全シフトで計算 | [cyclic_correlation.hpp](../math/convolution/cyclic_correlation.hpp) | `cyclic_correlation` | [使い方](math.md#example-cyclic-correlation) / [ABC291 G](../tests/atcoder/abc291_g.cpp) |
| 互いに素な部分集合への分割を数え上げる畳み込み | [subset_convolution.hpp](../math/convolution/subset_convolution.hpp) | `subset_convolution` | [部分集合畳み込み](math.md#example-subset-convolution) |
| 集合冪級数の対数・集合分割の重みの復元 | [set_power_series_log.hpp](../math/polynomial/set_power_series_log.hpp) | `set_power_series_log` | [集合冪級数の対数](math.md#example-set-power-series-log) |
| 集合冪級数と多項式の合成 | [set_power_series_composition.hpp](../math/polynomial/set_power_series_composition.hpp) | `set_power_series_composition` | [多項式に集合冪級数を代入する](math.md#example-set-power-series-composition) |
| 集合冪級数の重み付き係数和・Power Projection | [set_power_series_projection.hpp](../math/polynomial/set_power_series_projection.hpp) | `set_power_series_projection` | [集合冪級数の各べきと重みの内積を求める](math.md#example-set-power-series-projection) |

<a name="math-polynomial"></a>

### 多項式・形式的冪級数

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 複数の多項式を掛け、総積の係数を求める（法 998244353） | [polynomial_product.hpp](../math/polynomial/polynomial_product.hpp) | `polynomial_product` | [多項式列の総積](math.md#example-polynomial-product) / [ABC462 G](../tests/atcoder/abc462_g.cpp) / [ABC473 G](../tests/atcoder/abc473_g.cpp) / [ABC422 G](../tests/atcoder/abc422_g.cpp) / [ARC115 D](../tests/atcoder/arc115_d.cpp) / [ABC331 G](../tests/atcoder/abc331_g.cpp) / [重み付き和の個数](math.md#example-count-unbounded-sum) |
| 冪ごとに通常FPSの指定次数の係数を一括取得 | [fps_power_projection.hpp](../math/polynomial/fps_power_projection.hpp) | `fps_power_projection` | [冪ごとの係数を一括で求める](math.md#example-fps-power-projection) / [ABC439 G](../tests/atcoder/abc439_g.cpp) / [ABC345 G](../tests/atcoder/abc345_g.cpp) |
| 形式的冪級数（FPS）の逆元・対数・指数・整数べき・平方根 | [formal_power_series.hpp](../math/polynomial/formal_power_series.hpp) | `fps_inv`, `fps_log`, `fps_exp`, `fps_pow`, `fps_sqrt` | [形式的冪級数（FPS）](math.md#example-formal-power-series) / [CF 438E](../tests/codeforces/cf438e.cpp) |
| 二変数の形式的冪級数の逆元（2D FPS） | [fps_inv_2d.hpp](../math/polynomial/fps_inv_2d.hpp) | `fps_inv_2d` | [二変数の形式的冪級数の逆元を求める](math.md#example-fps-inv-2d) |
| 形式的冪級数の合成 f(g(x))（FPS） | [fps_composition.hpp](../math/polynomial/fps_composition.hpp) | `fps_compose` | [形式的冪級数を合成する](math.md#example-fps-composition) |
| 形式的冪級数の合成逆元・逆関数（FPS） | [fps_compositional_inverse.hpp](../math/polynomial/fps_compositional_inverse.hpp) | `fps_compositional_inverse` | [形式的冪級数の合成逆元を求める](math.md#example-fps-compositional-inverse) |
| 多項式の商と余り（法 998244353） | [polynomial_division.hpp](../math/polynomial/polynomial_division.hpp) | `polynomial_divmod` | [多項式の商と余り](math.md#example-polynomial-division) |
| 多項式を法とする逆元（拡張 Euclid・Half-GCD） | [polynomial_inverse.hpp](../math/polynomial/polynomial_inverse.hpp) | `polynomial_inverse` | [多項式を法とする逆元](math.md#example-polynomial-inverse) |
| 多項式の根・有限体上の方程式（法 998244353） | [polynomial_root_finding.hpp](../math/polynomial/polynomial_root_finding.hpp) | `polynomial_roots` | [有限体上で多項式の根を列挙する](math.md#example-polynomial-root-finding) |
| 多項式の因数分解・既約因子と重複度（素数法） | [polynomial_factorization.hpp](../math/polynomial/polynomial_factorization.hpp) | `factorize_polynomial`, `PolynomialFactorization` | [素数を法として多項式を既約因子に分解する](math.md#example-polynomial-factorization) |
| 連続整数点からの多項式補間 | [interpolate_consecutive.hpp](../math/polynomial/interpolate_consecutive.hpp) | `interpolate_consecutive` | [連続する整数での値から多項式を補間する](math.md#example-interpolate-consecutive) / [CF 622F](../tests/codeforces/cf622f.cpp) |
| 多点評価・多項式補間（法 998244353） | [multipoint_evaluation.hpp](../math/polynomial/multipoint_evaluation.hpp) | `multipoint_evaluation / polynomial_interpolation` | [任意の点での多点評価と多項式補間](math.md#example-multipoint-evaluation) |
| 多項式の標本点の平行移動 | [shift_of_sampling_points.hpp](../math/polynomial/shift_of_sampling_points.hpp) | `shift_of_sampling_points` | [連続する整数での値から別の区間の値を求める](math.md#example-shift-of-sampling-points) |
| 多項式 f(x+c) の係数 | [taylor_shift.hpp](../math/polynomial/taylor_shift.hpp) | `taylor_shift` | [多項式の変数を平行移動する](math.md#example-taylor-shift) |
| Newton 基底への変換・ニュートン基底（法 998244353） | [newton_basis.hpp](../math/polynomial/newton_basis.hpp) | `monomial_to_newton` | [単項式基底から Newton 基底に変換する](math.md#example-newton-basis) |
| 多項式の累積和・離散積分 | [prefix_sum_of_polynomial.hpp](../math/polynomial/prefix_sum_of_polynomial.hpp) | `prefix_sum_of_polynomial` | [多項式の累積和を求める](math.md#example-prefix-sum-of-polynomial) |
| 等比数列とべき乗の積の和・べき乗和・無限和 | [exponential_power_sum.hpp](../math/polynomial/exponential_power_sum.hpp) | `exponential_power_sum`, `exponential_power_sum_limit` | [等比数列にべき乗を掛けた和を求める](math.md#example-exponential-power-sum) |

<a name="section-strings"></a>

## 文字列

[説明と使用例をまとめて読む](strings.md)

[検索・比較・圧縮](#string-search) · [部分文字列・接尾辞](#string-substring) · [部分列・回文](#string-subsequence)

<a name="string-search"></a>

### 検索・比較・圧縮

[整数配列にも直接使える文字列アルゴリズムの一覧](strings.md#example-integer-sequences)。
パターンが 1 個なら `kmp_search`、周期列なら `cyclic_match_positions`、複数なら `AhoCorasick`。同じ値の連続をまとめるなら[ランレングス圧縮](#section-utilities)。

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 文字列・配列での 1 パターンの出現位置、周期（KMP 法） | [kmp.hpp](../string/kmp.hpp) | `kmp_search`, `prefix_function`, `minimum_period` | [重なりを含む出現位置と周期を求める](strings.md#example-kmp) / [CF 471D（隣り合う高さの差）](../tests/codeforces/cf471d.cpp) / [ABC150 B](../tests/atcoder/abc150_b.cpp) / [ABC343 G](../tests/atcoder/abc343_g.cpp) |
| 周期列・巡回シフトの一致位置（複数周にまたがる一致も可） | [kmp.hpp](../string/kmp.hpp) | `cyclic_match_positions` | [重なりを含む出現位置と周期を求める](strings.md#example-kmp) / [ABC430 E](../tests/atcoder/abc430_e.cpp) / [ABC135 F](../tests/atcoder/abc135_f.cpp) / [ABC150 F](../tests/atcoder/abc150_f.cpp) / [ABC207 D](../tests/atcoder/abc207_d.cpp) |
| 左の末尾と右の先頭が一致する最大長 | [kmp.hpp](../string/kmp.hpp) | `suffix_prefix_overlap` | [重なりを含む出現位置と周期を求める](strings.md#example-kmp) / [ABC343 G](../tests/atcoder/abc343_g.cpp) / [CF 1200E](../tests/codeforces/cf1200e.cpp) |
| 先頭との一致長（Z アルゴリズム） | [z_algorithm.hpp](../string/z_algorithm.hpp) | `z_algorithm` | [重なりを含む出現位置と周期を求める](strings.md#example-kmp) / [ABC141 E](../tests/atcoder/abc141_e.cpp) / [ABC257 G](../tests/atcoder/abc257_g.cpp) |
| 複数パターンを一括検索（Aho–Corasick 法） | [aho_corasick.hpp](../string/aho_corasick.hpp) | `AhoCorasick` | [複数のパターンを一度に検索する](strings.md#example-aho-corasick) / [ABC305 G](../tests/atcoder/abc305_g.cpp) / [ABC419 F](../tests/atcoder/abc419_f.cpp) / [ABC295 F](../tests/atcoder/abc295_f.cpp) |
| ワイルドカード付きの完全一致 | [wildcard_search.hpp](../string/wildcard_search.hpp) | `wildcard_search` | [ワイルドカードを含むパターンの一致位置](strings.md#example-wildcard-search) |
| 単語の追加・削除、辞書順で k 番目、接頭辞の個数・最長共通接頭辞（LCP）の総和 | [trie.hpp](../string/trie.hpp) | `Trie`, `step`, `count_prefixes_of`, `longest_prefix_length`, `erase`, `kth_element` | [Trie の接頭辞を1文字ずつたどる](strings.md#example-trie-step) / [ABC475 E](../tests/atcoder/abc475_e.cpp) / [ABC353 E](../tests/atcoder/abc353_e.cpp) / [ABC268 G](../tests/atcoder/abc268_g.cpp) / [ABC377 G](../tests/atcoder/abc377_g.cpp) / [ABC287 E](../tests/atcoder/abc287_e.cpp) / [ARC201 C](../tests/atcoder/arc201_c.cpp) |
| 部分文字列のハッシュ比較・連結（ローリングハッシュ） | [rolling_hash.hpp](../string/rolling_hash.hpp) | `RollingHash` | [部分文字列の比較と連結](strings.md#example-rolling-hash) / [ABC284 F](../tests/atcoder/abc284_f.cpp) / [ABC331 F](../tests/atcoder/abc331_f.cpp) |
| 文字・整数値の一対一の置換で一致するか | [string_isomorphism.hpp](../string/string_isomorphism.hpp) | `is_string_isomorphic`, `string_pattern` | [回転や文字の置換で一致する文字列を分類する](strings.md#example-minimum-rotation) / [ABC110 C](../tests/atcoder/abc110_c.cpp) |
| 文字列・整数列の辞書順最小の巡回シフト | [minimum_rotation.hpp](../string/minimum_rotation.hpp) | `minimum_rotation_index`, `minimum_rotation` | [回転や文字の置換で一致する文字列を分類する](strings.md#example-minimum-rotation) / [ABC223 B](../tests/atcoder/abc223_b.cpp) |
| 文字列・整数列の編集距離・挿入、削除、置換の回数の上限判定 | [edit_distance.hpp](../string/edit_distance.hpp) | `edit_distance`, `edit_distance_at_most` | [編集距離が K 以下か判定](strings.md#example-edit-distance-at-most) / [ABC386 F](../tests/atcoder/abc386_f.cpp) / [ABC185 E](../tests/atcoder/abc185_e.cpp) |
| 編集距離での近似文字列検索 | [approximate_search.hpp](../string/approximate_search.hpp) | `approximate_search` | [編集距離を指定して短いパターンを近似検索する](strings.md#example-approximate-search) |
| 文字列・整数列の Lyndon 分解 | [lyndon_factorization.hpp](../string/lyndon_factorization.hpp) | `lyndon_factorization` | [文字列を Lyndon 語に分解する](strings.md#example-lyndon-factorization) |
| 極大な繰り返し区間の列挙 | [enumerate_runs.hpp](../string/enumerate_runs.hpp) | `enumerate_runs` | [極大な繰り返し区間を列挙する](strings.md#example-enumerate-runs) |

<a name="string-substring"></a>

### 部分文字列・接尾辞

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 文字列・整数列の接尾辞配列（Suffix Array）・最長共通連続部分列 | [suffix_array.hpp](../string/suffix_array.hpp) | `suffix_array`, `lcp_array`, `suffix_array_range`, `count_distinct_substrings`, `longest_common_substring` | [接尾辞を辞書順に並べて検索する](strings.md#example-suffix-array) / [ABC272 F](../tests/atcoder/abc272_f.cpp) / [ABC213 F](../tests/atcoder/abc213_f.cpp) / [ABC452 G](../tests/atcoder/abc452_g.cpp) |
| 接尾辞配列でのパターン検索・LCP | [suffix_array_index.hpp](../string/suffix_array_index.hpp) | `SuffixArrayIndex` | [任意の 2 位置の LCP とパターンの出現区間](strings.md#example-suffix-array-index) / [ABC362 G](../tests/atcoder/abc362_g.cpp) / [ABC485 G](../tests/atcoder/abc485_g.cpp) |
| 異なる部分文字列・出現回数 | [suffix_automaton.hpp](../string/suffix_automaton.hpp) | `SuffixAutomaton` | [末尾に文字を追加しながら部分文字列を検索する](strings.md#example-suffix-automaton) / [ABC347 B](../tests/atcoder/abc347_b.cpp) |
| 辞書順と長さ別の相異なる部分文字列検索 | [distinct_substring_index.hpp](../string/distinct_substring_index.hpp) | `DistinctSubstringIndex` | [辞書順で k 番目の異なる部分文字列を探す](strings.md#example-distinct-substring-index) / [ABC097 C](../tests/atcoder/abc097_c.cpp) |
| 各位置で始まる一意な部分文字列の最短長 | [shortest_unique_substring.hpp](../string/shortest_unique_substring.hpp) | `shortest_unique_substring` | [各位置から始まる一意な部分文字列の最短長](strings.md#example-shortest-unique-substring) / [CF 427D](../tests/codeforces/cf427d.cpp) |
| 複数文字列に共通する最長部分文字列 | [longest_common_substring_many.hpp](../string/longest_common_substring_many.hpp) | `longest_common_substring_many` | [複数の文字列に共通する最長の部分文字列を探す](strings.md#example-longest-common-substring-many) |

<a name="string-subsequence"></a>

### 部分列・回文

部分文字列は連続した範囲、部分列は文字を飛ばしてもよい列です。

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| 部分列判定・種類数（文字列・数列） | [subsequence.hpp](../string/subsequence.hpp) | `is_subsequence`, `SubsequenceIndex`, `SubsequenceIndex::advance_periodic`, `count_distinct_subsequences`, `count_substrings_containing_subsequence` | [部分列の判定・数え上げ・最長共通部分列の復元](strings.md#example-lcs) / [ABC138 E](../tests/atcoder/abc138_e.cpp) / [ABC349 C](../tests/atcoder/abc349_c.cpp) / [ABC452 D](../tests/atcoder/abc452_d.cpp) / [ABC346 F](../tests/atcoder/abc346_f.cpp) / [周期文字列](strings.md#example-periodic-subsequence) |
| 文字列・整数列の最長共通部分列（LCS）の長さ・復元 | [lcs.hpp](../string/lcs.hpp) | `lcs_length`, `longest_common_subsequence` | [部分列の判定・数え上げ・最長共通部分列の復元](strings.md#example-lcs) |
| 固定した 64 バイト以下の列との LCS を1文字ずつ更新 | [lcs_transition_64.hpp](../string/lcs_transition_64.hpp) | `LcsTransition64` | [LCS の状態遷移](strings.md#example-lcs-transition-64) / [ABC391 G](../tests/atcoder/abc391_g.cpp) |
| 接頭辞と部分文字列の LCS（半局所 LCS） | [prefix_substring_lcs.hpp](../string/prefix_substring_lcs.hpp) | `prefix_substring_lcs` | [接頭辞と部分文字列の最長共通部分列をまとめて求める](strings.md#example-prefix-substring-lcs) |
| 最短の存在しない部分列 | [shortest_absent_subsequence.hpp](../string/shortest_absent_subsequence.hpp) | `shortest_absent_subsequence` | [部分列として現れない最短の文字列を求める](strings.md#example-shortest-absent-subsequence) / [CF 1925C](../tests/codeforces/cf1925c.cpp) |
| 文字列・整数列の最長回文部分列の添字を復元 | [longest_palindromic_subsequence.hpp](../string/longest_palindromic_subsequence.hpp) | `longest_palindromic_subsequence` | [連続とは限らない最長回文部分列の復元](strings.md#example-longest-palindromic-subsequence) |
| 文字列・整数列の区間回文判定・最長回文・回文の個数・回文接尾辞 | [manacher.hpp](../string/manacher.hpp) | `Manacher`, `manacher` | [区間が回文か判定する](strings.md#example-manacher) / [ABC398 F](../tests/atcoder/abc398_f.cpp) / [ABC320 B](../tests/atcoder/abc320_b.cpp) |
| 異なる回文部分文字列・出現回数 | [palindromic_tree.hpp](../string/palindromic_tree.hpp) | `PalindromicTree` | [異なる回文部分文字列と出現回数](strings.md#example-palindromic-tree) / [CF 835D](../tests/codeforces/cf835d.cpp) / [ABC237 Ex](../tests/atcoder/abc237_h.cpp) |
| 両端の追加・削除に対応する回文木（両端 Eertree） | [palindromic_deque.hpp](../string/palindromic_deque.hpp) | `PalindromicDeque` | [両端を更新しながら回文の種類数と最長回文長を求める](strings.md#example-palindromic-deque) |
| 回文への最小分割と区間復元 | [minimum_palindrome_partition.hpp](../string/minimum_palindrome_partition.hpp) | `minimum_palindrome_partition` | [最少個の回文に分ける](strings.md#example-minimum-palindrome-partition) |

<a name="section-utilities"></a>

## ユーティリティ

コンテスト用の `template_header.hpp` を読み込んでいれば、`util.hpp` の基本関数は追加 include なしで使えます。単独で使う場合は `#include "utility/util.hpp"`。旧ヘッダは[移動先対応表](include-paths.md)を参照してください。

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| コンテスト用テンプレート | [template_header.hpp](../template_header.hpp) | — | — |
| 実行時間・ベンチマーク | [benchmark.hpp](../utility/benchmark.hpp) | `BenchResult`, `ScopeTimer` | — |
| デバッグ出力 | [debug.hpp](../utility/debug.hpp) | `debug` | — |
| 一行出力・配列や真偽値の整形 | [output.hpp](../utility/output.hpp) | `out` | — |
| 乱数・シャッフル | [random.hpp](../utility/random.hpp) | `FastRandom`, `rng` | — |
| 区間判定・組合せの添字列挙 | [range_util.hpp](../utility/range_util.hpp) | `IndexRange`, `range_closed`, `index_combinations` | [ABC364 D](../tests/atcoder/abc364_d.cpp) |
| 最大・最小の更新、符号、無限大定数・配列初期化 | [util.hpp](../utility/util.hpp) | `chmin`, `chmax`, `sign`, `INF`, `make_vector`, `iota_vec`, `doubled_vec` | — |
| 累積和、座標圧縮、逆順列、直前の大きい値の位置 | [util.hpp](../utility/util.hpp) | `prefix_sums`, `coordinate_compress`, `inverse_permutation`, `previous_greater_indices` | [ABC321 D](../tests/atcoder/abc321_d.cpp) / [ABC213 C](../tests/atcoder/abc213_c.cpp) / [ABC350 C](../tests/atcoder/abc350_c.cpp) / [ABC234 G](../tests/atcoder/abc234_g.cpp) |
| 整数除算・剰余、組数、上限つき LCM、整数根、商区間、等比和 | [util.hpp](../utility/util.hpp) | `div_floor`, `div_ceil`, `mod`, `choose2`, `lcm_at_most`, `kth_root_integer`, `for_each_quotient`, `geometric_power_sum` | [ABC334 B](../tests/atcoder/abc334_b.cpp) / [ABC356 E](../tests/atcoder/abc356_e.cpp) / [ABC150 D](../tests/atcoder/abc150_d.cpp) / [ABC230 E](../tests/atcoder/abc230_e.cpp) |
| 回文判定、基数変換、桁和、連長圧縮・圧縮した2列の同時走査 | [util.hpp](../utility/util.hpp) | `is_palindrome`, `convert_base`, `digit_sum`, `run_length_encoding`, `run_length_zip` | [ABC294 E](../tests/atcoder/abc294_e.cpp) / [ABC452 G](../tests/atcoder/abc452_g.cpp) / [ABC381 C](../tests/atcoder/abc381_c.cpp) |
| 標準入力・配列・グラフ・格子 | [input.hpp](../utility/input.hpp) | `read`, `read_vec`, `read_graph`, `read_weighted_graph` | — |

<a name="section-heuristic"></a>

## ヒューリスティック（AHC）

[AHC の使い方](../heuristic/manual.md) · [拡張機能の使い方](../heuristic/ahc_superset.md)

| やりたいこと | ヘッダ | 主な型・関数 | 使用例 |
|---|---|---|---|
| AHC：焼きなまし・ビームサーチ | [heuristic.hpp](../heuristic/heuristic.hpp) | `Annealer`, `BeamSearch`, `EulerBeamSearch` | — |
| AHC：焼きなまし・Chokudai サーチ・巡回路 | [ahc_superset.hpp](../heuristic/ahc_superset.hpp) | `Annealer`, `ChokudaiSearch`, `TourOptimizer` | — |
