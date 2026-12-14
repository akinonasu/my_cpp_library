# フォルダ構成と使い方

[トップ](../README.md) · [ヘッダ・機能一覧](library-index.md)

用途別のサブフォルダは大分類の直下にだけ作ります。ヘッダは[分野別ガイド](../README.md#分野別ガイド)の使用例にあるパスで読み込んでください。以前のパスを使っている場合は、対応するサブフォルダのパスに変更してください。

| 大分類 | サブフォルダ |
|---|---|
| [algorithm](../algorithm/) | [doubling](../algorithm/doubling/), [dp](../algorithm/dp/), [interval](../algorithm/interval/), [range_query](../algorithm/range_query/), [rectangle_sum](../algorithm/rectangle_sum/), [sequence](../algorithm/sequence/), [set](../algorithm/set/) |
| [data_structure](../data_structure/) | [binary_trie](../data_structure/binary_trie/), [convex_hull_trick](../data_structure/convex_hull_trick/), [fenwick_tree](../data_structure/fenwick_tree/), [interval](../data_structure/interval/), [lazy_segtree](../data_structure/lazy_segtree/), [map](../data_structure/map/), [ordered_set](../data_structure/ordered_set/), [range_query](../data_structure/range_query/), [segtree](../data_structure/segtree/), [sequence](../data_structure/sequence/), [sparse_table](../data_structure/sparse_table/), [unionfind](../data_structure/unionfind/) |
| [geometry](../geometry/) | [circle](../geometry/circle/), [convex](../geometry/convex/), [distance](../geometry/distance/), [polygon](../geometry/polygon/), [sweep](../geometry/sweep/) |
| [graph](../graph/) | [connectivity](../graph/connectivity/), [constraints](../graph/constraints/), [dag](../graph/dag/), [flow](../graph/flow/), [matching](../graph/matching/), [shortest_path](../graph/shortest_path/), [spanning_tree](../graph/spanning_tree/), [structure](../graph/structure/), [traversal](../graph/traversal/), [tree](../graph/tree/) |
| [grid_graph](../grid_graph/) | [core](../grid_graph/core/), [rectangle](../grid_graph/rectangle/), [search](../grid_graph/search/) |
| [heuristic](../heuristic/) | [examples](../heuristic/examples/) |
| [math](../math/) | [combinatorics](../math/combinatorics/), [convolution](../math/convolution/), [integer](../math/integer/), [linear_algebra](../math/linear_algebra/), [modular](../math/modular/), [polynomial](../math/polynomial/), [power](../math/power/), [prime](../math/prime/) |
| [string](../string/) | [matching](../string/matching/), [palindrome](../string/palindrome/), [periodicity](../string/periodicity/), [sequence](../string/sequence/), [suffix](../string/suffix/) |
| [utility](../utility/) | [diagnostics](../utility/diagnostics/), [io](../utility/io/) |

テストは `tests/<大分類>/` にあり、`bash tests/run_added_library_tests.sh` でまとめて実行できます。 [GitHub Actions](https://github.com/akinonasu/my_cpp_library/actions/workflows/cpp-regression.yml) では main への PR と main の更新時に、GCC 15.2／C++23 で同じ回帰テスト、Library Checker 用ソースのコンパイル、ABC 使用例の入出力確認を行います。外部ジャッジへの自動提出は行いません。個別に実行する例: `g++ -std=c++23 -O2 -I. tests/math/formal_power_series_test.cpp -o check && ./check`

## 使用例をビルドする

コード例はそのまま `main.cpp` にコピーし、リポジトリルートでビルドできます。添字は 0 始まり、区間は半開区間 `[l, r)` です。

```sh
g++ -std=c++23 -O2 -I. main.cpp -o main
./main
```

## ライブラリを追加するとき

[ヘッダ・機能一覧](library-index.md) の該当分野に、用途・ヘッダ・主な型や関数を1行追加します。使用例は対応する分野ページに置き、索引からリンクします。
