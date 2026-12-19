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
| [1000E](cf1000e.cpp) | [We Need More Bosses](https://codeforces.com/problemset/problem/1000/E) | `lowlink`・`bfs`：橋を残して連結成分を縮約し、できた木の直径を求める。 |
| [380C](cf380c.cpp) | [Sereja and Brackets](https://codeforces.com/problemset/problem/380/C) | `RangeBracket`：区間内で対応が付く括弧の組数から、最長正括弧部分列の長さを求める。 |

リポジトリルートで `bash tests/codeforces/run_examples.sh` を実行すると、9 例をビルドして自作ケースで確認できます。Codeforces への提出は行いません。
