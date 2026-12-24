# Codeforces でのライブラリ使用例

[トップ](../../README.md) · [ライブラリ索引](../../docs/library-index.md) · [AtCoder の使用例](../atcoder/README.md)

| 解答コード | 問題 | 既存 API と見どころ |
|---|---|---|
| [1083E](cf1083e.cpp) | [The Fair Nut and Rectangles](https://codeforces.com/problemset/problem/1083/E) | `MonotoneCHT`：長方形を足したときの面積差から単調な直線クエリを作る。 |
| [613A](cf613a.cpp) | [Peter and Snow Blower](https://codeforces.com/problemset/problem/613/A) | `point_segment_distance`：円環の内半径は辺まで、外半径は頂点までの距離。 |
| [566D](cf566d.cpp) | [Restructuring Company](https://codeforces.com/problemset/problem/566/D) | `RangeParallelUnionFind`：1 つずらした区間同士を併合して、区間全体をつなぐ。 |
| [160D](cf160d.cpp) | [Edges in MST](https://codeforces.com/problemset/problem/160/D) | `classify_msf_edges`：各辺が全て・一部・どの最小全域木にも入らないかを判定。 |
| [2060E](cf2060e.cpp) | [Graph Composition](https://codeforces.com/problemset/problem/2060/E) | `UnionFind`：辺集合ではなく連結成分をそろえる。 |
| [786B](cf786b.cpp) | [Legacy](https://codeforces.com/problemset/problem/786/B) | `RangeEdgeGraph`：点・区間の間にまとめて辺を張り、補助頂点込みで最短路を求める。 |
| [1925C](cf1925c.cpp) | [Did We Get Everything Covered?](https://codeforces.com/problemset/problem/1925/C) | `shortest_absent_subsequence`：最短の欠けた部分列から、指定長で欠けた文字列を作る。 |
| [1000E](cf1000e.cpp) | [We Need More Bosses](https://codeforces.com/problemset/problem/1000/E) | `bridge_forest()`・`bfs`：二重辺連結成分を縮約し、橋だけからなる木の直径を求める。 |
| [380C](cf380c.cpp) | [Sereja and Brackets](https://codeforces.com/problemset/problem/380/C) | `RangeBracket`：区間内で対応が付く括弧の組数から、最長正括弧部分列の長さを求める。 |
| [471D](cf471d.cpp) | [MUH and Cube Walls](https://codeforces.com/problemset/problem/471/D) | `kmp_search`：隣り合う塔の高さの差を照合し、上下にずらして重なる区間を数える。 |
| [427D](cf427d.cpp) | [Match & Catch](https://codeforces.com/problemset/problem/427/D) | `shortest_unique_substring`：両方の文字列にちょうど1回ずつ現れる最短部分文字列を探す。 |
| [1100F](cf1100f.cpp) | [Ivan and Burgers](https://codeforces.com/problemset/problem/1100/F) | `range_max_subset_xor`：各区間から選んだ価格の XOR を最大化する。 |
| [342E](cf342e.cpp) | [Xenia and Tree](https://codeforces.com/problemset/problem/342/E) | `centroid_decomposition`：重心の祖先をたどって、追加済みの赤頂点への最近距離を求める。 |
| [87E](cf87e.cpp) | [Mogohu-Rea Idol](https://codeforces.com/problemset/problem/87/E) | `minkowski_sum`：3つの凸多角形から一点ずつ選べる重心の範囲を求める。 |
| [622F](cf622f.cpp) | [The Sum of the k-th Powers](https://codeforces.com/problemset/problem/622/F) | `interpolate_consecutive`：小さい整数点で求めた冪和から、大きい整数点の値を補間で求める。 |
| [706D](cf706d.cpp) | [Vasiliy's Multiset](https://codeforces.com/problemset/problem/706/D) | `BinaryTrie`：追加・1個削除をしながら、指定値との最大 XOR を求める。 |
| [817E](cf817e.cpp) | [Choosing The Commander](https://codeforces.com/problemset/problem/817/E) | `BinaryTrie::count_less(upper, xor_mask)`：追加・削除をしながら、指定値との XOR がしきい値未満になる要素を数える。 |
| [546E](cf546e.cpp) | [Soldier and Traveling](https://codeforces.com/problemset/problem/546/E) | `MaxFlow::get_edge`：各辺に流れた量を読み出し、都市間の移動表を復元する。 |
| [429D](cf429d.cpp) | [Tricky Function](https://codeforces.com/problemset/problem/429/D) | `closest_pair`：添字差と区間和の二乗の和を、累積和で作った点の距離に置き換える。 |
| [438E](cf438e.cpp) | [The Child and Binary Tree](https://codeforces.com/problemset/problem/438/E) | `fps_sqrt`：二分木の個数を表す母関数の二次方程式を、級数の平方根と逆元で解く。 |
| [835D](cf835d.cpp) | [Palindromic characteristics](https://codeforces.com/problemset/problem/835/D) | `PalindromicTree`：回文の接尾辞リンクを使い、半分の長さの回文から次数を求めて出現回数を足す。 |
| [628D](cf628d.cpp) | [Magic Numbers](https://codeforces.com/problemset/problem/628/D) | `digit_dp_fold`：桁位置で使える数字を切り替え、剰余を状態にして範囲内の数を数える。 |
| [1200E](cf1200e.cpp) | [Compress Words](https://codeforces.com/problemset/problem/1200/E) | `suffix_prefix_overlap`：直前までの文字列の末尾と次の語の先頭の重なりを除いて連結する。 |

リポジトリルートで `bash tests/codeforces/run_examples.sh` を実行すると、23 例をビルドし、公式サンプルまたは自作ケースで確認できます。Codeforces への提出は行いません。
