# Library Checker の検証

下のソースはリポジトリのヘッダを直接利用する検証用プログラムです。提出時はローカルヘッダを展開しています。リンク先で提出内容と結果を確認できます。

手元でのビルド例（リポジトリのルートで実行）:

```sh
g++ -std=c++23 -O2 -I. tests/library_checker/range_kth_smallest.cpp -o check
```

| 問題 | 検証用ソース | Library Checker (C++23) |
|---|---|---|
| [convolution_mod_1000000007](https://judge.yosupo.jp/problem/convolution_mod_1000000007) | [convolution_mod_1000000007.cpp](convolution_mod_1000000007.cpp) | [AC #423908](https://judge.yosupo.jp/submission/423908) |
| [division_of_polynomials](https://judge.yosupo.jp/problem/division_of_polynomials) | [division_of_polynomials.cpp](division_of_polynomials.cpp) | [AC #423915](https://judge.yosupo.jp/submission/423915) |
| [dynamic_graph_vertex_add_component_sum](https://judge.yosupo.jp/problem/dynamic_graph_vertex_add_component_sum) | [dynamic_graph_vertex_add_component_sum.cpp](dynamic_graph_vertex_add_component_sum.cpp) | [AC #423910](https://judge.yosupo.jp/submission/423910) |
| [dynamic_tree_vertex_add_path_sum](https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_path_sum) | [dynamic_tree_vertex_add_path_sum.cpp](dynamic_tree_vertex_add_path_sum.cpp) | [AC #423909](https://judge.yosupo.jp/submission/423909) |
| [dynamic_tree_vertex_set_path_composite](https://judge.yosupo.jp/problem/dynamic_tree_vertex_set_path_composite) | [dynamic_tree_vertex_set_path_composite.cpp](dynamic_tree_vertex_set_path_composite.cpp) | [AC #423911](https://judge.yosupo.jp/submission/423911) |
| [min_plus_convolution_concave_arbitrary](https://judge.yosupo.jp/problem/min_plus_convolution_concave_arbitrary) | [min_plus_convolution_concave_arbitrary.cpp](min_plus_convolution_concave_arbitrary.cpp) | [AC #423914](https://judge.yosupo.jp/submission/423914) |
| [min_plus_convolution_convex_arbitrary](https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary) | [min_plus_convolution_convex_arbitrary.cpp](min_plus_convolution_convex_arbitrary.cpp) | [AC #423912](https://judge.yosupo.jp/submission/423912) |
| [min_plus_convolution_convex_convex](https://judge.yosupo.jp/problem/min_plus_convolution_convex_convex) | [min_plus_convolution_convex_convex.cpp](min_plus_convolution_convex_convex.cpp) | [AC #423913](https://judge.yosupo.jp/submission/423913) |
| [multipoint_evaluation](https://judge.yosupo.jp/problem/multipoint_evaluation) | [multipoint_evaluation.cpp](multipoint_evaluation.cpp) | [AC #423916](https://judge.yosupo.jp/submission/423916) |
| [persistent_unionfind](https://judge.yosupo.jp/problem/persistent_unionfind) | [persistent_unionfind.cpp](persistent_unionfind.cpp) | [AC #423905](https://judge.yosupo.jp/submission/423905) |
| [polynomial_interpolation](https://judge.yosupo.jp/problem/polynomial_interpolation) | [polynomial_interpolation.cpp](polynomial_interpolation.cpp) | [AC #423917](https://judge.yosupo.jp/submission/423917) |
| [range_kth_smallest](https://judge.yosupo.jp/problem/range_kth_smallest) | [range_kth_smallest.cpp](range_kth_smallest.cpp) | [AC #423903](https://judge.yosupo.jp/submission/423903) |
| [runenumerate](https://judge.yosupo.jp/problem/runenumerate) | [runenumerate.cpp](runenumerate.cpp) | [AC #423906](https://judge.yosupo.jp/submission/423906) |
| [static_range_mode_query](https://judge.yosupo.jp/problem/static_range_mode_query) | [static_range_mode_query.cpp](static_range_mode_query.cpp) | [AC #423904](https://judge.yosupo.jp/submission/423904) |
