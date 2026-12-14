# Library Checker の検証

[全問の対応状況と既存ヘッダの候補](coverage.md)

下のソースはリポジトリのヘッダを直接利用する検証用プログラムです。提出時はローカルヘッダを展開しています。リンク先で提出内容と結果を確認できます。

既存の公開ヘッダを優先して使い、問題固有の入出力処理はこのフォルダに置きます。

手元でのビルド例（リポジトリのルートで実行）:

```sh
g++ -std=c++23 -O2 -I. tests/library_checker/range_kth_smallest.cpp -o check
```

| 問題 | 検証用ソース | Library Checker (C++23) |
|---|---|---|
| [associative_array](https://judge.yosupo.jp/problem/associative_array) | [associative_array.cpp](associative_array.cpp) | [AC #424145](https://judge.yosupo.jp/submission/424145) |
| [bipartitematching](https://judge.yosupo.jp/problem/bipartitematching) | [bipartitematching.cpp](bipartitematching.cpp) | [AC #423932](https://judge.yosupo.jp/submission/423932) |
| [bitwise_xor_convolution](https://judge.yosupo.jp/problem/bitwise_xor_convolution) | [bitwise_xor_convolution.cpp](bitwise_xor_convolution.cpp) | [AC #424149](https://judge.yosupo.jp/submission/424149) |
| [convolution_mod_1000000007](https://judge.yosupo.jp/problem/convolution_mod_1000000007) | [convolution_mod_1000000007.cpp](convolution_mod_1000000007.cpp) | [AC #423908](https://judge.yosupo.jp/submission/423908) |
| [cycle_detection](https://judge.yosupo.jp/problem/cycle_detection) | [cycle_detection.cpp](cycle_detection.cpp) | [AC #424150](https://judge.yosupo.jp/submission/424150) |
| [cycle_detection_undirected](https://judge.yosupo.jp/problem/cycle_detection_undirected) | [cycle_detection_undirected.cpp](cycle_detection_undirected.cpp) | [AC #424151](https://judge.yosupo.jp/submission/424151) |
| [deque_operate_all_composite](https://judge.yosupo.jp/problem/deque_operate_all_composite) | [deque_operate_all_composite.cpp](deque_operate_all_composite.cpp) | [AC #424004](https://judge.yosupo.jp/submission/424004) |
| [division_of_polynomials](https://judge.yosupo.jp/problem/division_of_polynomials) | [division_of_polynomials.cpp](division_of_polynomials.cpp) | [AC #423915](https://judge.yosupo.jp/submission/423915) |
| [dynamic_graph_vertex_add_component_sum](https://judge.yosupo.jp/problem/dynamic_graph_vertex_add_component_sum) | [dynamic_graph_vertex_add_component_sum.cpp](dynamic_graph_vertex_add_component_sum.cpp) | [AC #423910](https://judge.yosupo.jp/submission/423910) |
| [dynamic_tree_vertex_add_path_sum](https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_path_sum) | [dynamic_tree_vertex_add_path_sum.cpp](dynamic_tree_vertex_add_path_sum.cpp) | [AC #423909](https://judge.yosupo.jp/submission/423909) |
| [dynamic_tree_vertex_set_path_composite](https://judge.yosupo.jp/problem/dynamic_tree_vertex_set_path_composite) | [dynamic_tree_vertex_set_path_composite.cpp](dynamic_tree_vertex_set_path_composite.cpp) | [AC #423911](https://judge.yosupo.jp/submission/423911) |
| [eulerian_trail_directed](https://judge.yosupo.jp/problem/eulerian_trail_directed) | [eulerian_trail_directed.cpp](eulerian_trail_directed.cpp) | [AC #424152](https://judge.yosupo.jp/submission/424152) |
| [eulerian_trail_undirected](https://judge.yosupo.jp/problem/eulerian_trail_undirected) | [eulerian_trail_undirected.cpp](eulerian_trail_undirected.cpp) | [AC #424153](https://judge.yosupo.jp/submission/424153) |
| [factorize](https://judge.yosupo.jp/problem/factorize) | [factorize.cpp](factorize.cpp) | [AC #423925](https://judge.yosupo.jp/submission/423925) |
| [gcd_convolution](https://judge.yosupo.jp/problem/gcd_convolution) | [gcd_convolution.cpp](gcd_convolution.cpp) | [AC #424147](https://judge.yosupo.jp/submission/424147) |
| [k_shortest_walk](https://judge.yosupo.jp/problem/k_shortest_walk) | [k_shortest_walk.cpp](k_shortest_walk.cpp) | [AC #423999](https://judge.yosupo.jp/submission/423999) |
| [kth_root_integer](https://judge.yosupo.jp/problem/kth_root_integer) | [kth_root_integer.cpp](kth_root_integer.cpp) | [AC #423924](https://judge.yosupo.jp/submission/423924) |
| [lcm_convolution](https://judge.yosupo.jp/problem/lcm_convolution) | [lcm_convolution.cpp](lcm_convolution.cpp) | [AC #424148](https://judge.yosupo.jp/submission/424148) |
| [min_plus_convolution_concave_arbitrary](https://judge.yosupo.jp/problem/min_plus_convolution_concave_arbitrary) | [min_plus_convolution_concave_arbitrary.cpp](min_plus_convolution_concave_arbitrary.cpp) | [AC #423914](https://judge.yosupo.jp/submission/423914) |
| [min_plus_convolution_convex_arbitrary](https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary) | [min_plus_convolution_convex_arbitrary.cpp](min_plus_convolution_convex_arbitrary.cpp) | [AC #423912](https://judge.yosupo.jp/submission/423912) |
| [min_plus_convolution_convex_convex](https://judge.yosupo.jp/problem/min_plus_convolution_convex_convex) | [min_plus_convolution_convex_convex.cpp](min_plus_convolution_convex_convex.cpp) | [AC #423913](https://judge.yosupo.jp/submission/423913) |
| [minimum_steiner_tree](https://judge.yosupo.jp/problem/minimum_steiner_tree) | [minimum_steiner_tree.cpp](minimum_steiner_tree.cpp) | [AC #424006](https://judge.yosupo.jp/submission/424006) |
| [multipoint_evaluation](https://judge.yosupo.jp/problem/multipoint_evaluation) | [multipoint_evaluation.cpp](multipoint_evaluation.cpp) | [AC #423916](https://judge.yosupo.jp/submission/423916) |
| [persistent_unionfind](https://judge.yosupo.jp/problem/persistent_unionfind) | [persistent_unionfind.cpp](persistent_unionfind.cpp) | [AC #423905](https://judge.yosupo.jp/submission/423905) |
| [point_add_range_sum](https://judge.yosupo.jp/problem/point_add_range_sum) | [point_add_range_sum.cpp](point_add_range_sum.cpp) | [AC #423926](https://judge.yosupo.jp/submission/423926) |
| [point_set_range_composite](https://judge.yosupo.jp/problem/point_set_range_composite) | [point_set_range_composite.cpp](point_set_range_composite.cpp) | [AC #423927](https://judge.yosupo.jp/submission/423927) |
| [polynomial_interpolation](https://judge.yosupo.jp/problem/polynomial_interpolation) | [polynomial_interpolation.cpp](polynomial_interpolation.cpp) | [AC #423917](https://judge.yosupo.jp/submission/423917) |
| [queue_operate_all_composite](https://judge.yosupo.jp/problem/queue_operate_all_composite) | [queue_operate_all_composite.cpp](queue_operate_all_composite.cpp) | [AC #424146](https://judge.yosupo.jp/submission/424146) |
| [range_affine_range_sum](https://judge.yosupo.jp/problem/range_affine_range_sum) | [range_affine_range_sum.cpp](range_affine_range_sum.cpp) | [AC #423928](https://judge.yosupo.jp/submission/423928) |
| [range_kth_smallest](https://judge.yosupo.jp/problem/range_kth_smallest) | [range_kth_smallest.cpp](range_kth_smallest.cpp) | [AC #423903](https://judge.yosupo.jp/submission/423903) |
| [runenumerate](https://judge.yosupo.jp/problem/runenumerate) | [runenumerate.cpp](runenumerate.cpp) | [AC #423906](https://judge.yosupo.jp/submission/423906) |
| [scc](https://judge.yosupo.jp/problem/scc) | [scc.cpp](scc.cpp) | [AC #423922](https://judge.yosupo.jp/submission/423922) |
| [shortest_path](https://judge.yosupo.jp/problem/shortest_path) | [shortest_path.cpp](shortest_path.cpp) | [AC #423921](https://judge.yosupo.jp/submission/423921) |
| [sqrt_mod](https://judge.yosupo.jp/problem/sqrt_mod) | [sqrt_mod.cpp](sqrt_mod.cpp) | [AC #424005](https://judge.yosupo.jp/submission/424005) |
| [static_range_count_distinct](https://judge.yosupo.jp/problem/static_range_count_distinct) | [static_range_count_distinct.cpp](static_range_count_distinct.cpp) | [AC #424003](https://judge.yosupo.jp/submission/424003) |
| [static_range_mode_query](https://judge.yosupo.jp/problem/static_range_mode_query) | [static_range_mode_query.cpp](static_range_mode_query.cpp) | [AC #423904](https://judge.yosupo.jp/submission/423904) |
| [staticrmq](https://judge.yosupo.jp/problem/staticrmq) | [staticrmq.cpp](staticrmq.cpp) | [AC #423929](https://judge.yosupo.jp/submission/423929) |
| [suffixarray](https://judge.yosupo.jp/problem/suffixarray) | [suffixarray.cpp](suffixarray.cpp) | [AC #423931](https://judge.yosupo.jp/submission/423931) |
| [unionfind](https://judge.yosupo.jp/problem/unionfind) | [unionfind.cpp](unionfind.cpp) | [AC #423923](https://judge.yosupo.jp/submission/423923) |
| [vertex_add_range_contour_sum_on_tree](https://judge.yosupo.jp/problem/vertex_add_range_contour_sum_on_tree) | [vertex_add_range_contour_sum_on_tree.cpp](vertex_add_range_contour_sum_on_tree.cpp) | [AC #423939](https://judge.yosupo.jp/submission/423939) |
| [vertex_get_range_contour_add_on_tree](https://judge.yosupo.jp/problem/vertex_get_range_contour_add_on_tree) | [vertex_get_range_contour_add_on_tree.cpp](vertex_get_range_contour_add_on_tree.cpp) | [AC #423940](https://judge.yosupo.jp/submission/423940) |
| [zalgorithm](https://judge.yosupo.jp/problem/zalgorithm) | [zalgorithm.cpp](zalgorithm.cpp) | [AC #423930](https://judge.yosupo.jp/submission/423930) |

注: Bipartite Matching は、ライブラリの MaxFlow を使う帰着で検証しています。一般グラフの最大流を直接検証した結果ではありません。

## 過去の AC（検証用ソース未収録）

以下は過去の提出結果です。リポジトリには回帰テストがありますが、Library Checker 用の検証ソースは収録していません。

| 問題 | Library Checker (C++23) |
|---|---|
| [FPS Inverse](https://judge.yosupo.jp/problem/inv_of_formal_power_series) | [AC #423873](https://judge.yosupo.jp/submission/423873) |
| [FPS Log](https://judge.yosupo.jp/problem/log_of_formal_power_series) | [AC #423874](https://judge.yosupo.jp/submission/423874) |
| [FPS Exp](https://judge.yosupo.jp/problem/exp_of_formal_power_series) | [AC #423875](https://judge.yosupo.jp/submission/423875) |
| [FPS Power](https://judge.yosupo.jp/problem/pow_of_formal_power_series) | [AC #423876](https://judge.yosupo.jp/submission/423876) |
| [FPS Square Root](https://judge.yosupo.jp/problem/sqrt_of_formal_power_series) | [AC #423877](https://judge.yosupo.jp/submission/423877) |
| [Find Linear Recurrence](https://judge.yosupo.jp/problem/find_linear_recurrence) | [AC #423898](https://judge.yosupo.jp/submission/423898) |
| [K-th Term of Linearly Recurrent Sequence](https://judge.yosupo.jp/problem/kth_term_of_linearly_recurrent_sequence) | [AC #423899](https://judge.yosupo.jp/submission/423899) |
