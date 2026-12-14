# Library Checker 全問一覧

**全256問：AC 49問（ソース収録 42、過去AC 7）、既存ヘッダの候補 89問、未整理 118問。** [検証記録とビルド方法](README.md)

- 2026-12-15（日本時間）の[公式問題一覧](https://v3.api.judge.yosupo.jp/problems)を、[公式リポジトリ `6a94d97`](https://github.com/yosupo06/library-checker-problems/tree/6a94d97d96c5857de0c4b2a96ff85b49062ce9d3) の `*/*/info.toml`（`test/` を除く）と照合。問題 ID は完全一致。
- [カテゴリ一覧](https://v3.api.judge.yosupo.jp/categories)の236問（Sample 3問を含む）に、カテゴリ未掲載の20問を加えた。区分はこの時点のもの。
- 「候補」は再利用を試すヘッダ。入出力の変換・他の部品との併用・制限時間の確認などが必要で、AC を意味しない。「未整理」も新規実装が必要とは限らない。

## Sample（AC 0/3）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [aplusb](https://judge.yosupo.jp/problem/aplusb) | 未整理 |  |
| [many_aplusb](https://judge.yosupo.jp/problem/many_aplusb) | 未整理 |  |
| [many_aplusb_128bit](https://judge.yosupo.jp/problem/many_aplusb_128bit) | 未整理 |  |

## Data Structure（AC 12/43）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [associative_array](https://judge.yosupo.jp/problem/associative_array) | [AC #424145](https://judge.yosupo.jp/submission/424145) |  |
| [predecessor_problem](https://judge.yosupo.jp/problem/predecessor_problem) | 候補 | [ordered_set.hpp](../../data_structure/ordered_set.hpp) |
| [ordered_set](https://judge.yosupo.jp/problem/ordered_set) | 候補 | [ordered_set.hpp](../../data_structure/ordered_set.hpp) |
| [double_ended_priority_queue](https://judge.yosupo.jp/problem/double_ended_priority_queue) | 候補 | [ordered_set.hpp](../../data_structure/ordered_set.hpp)：重複を許す |
| [unionfind](https://judge.yosupo.jp/problem/unionfind) | [AC #423923](https://judge.yosupo.jp/submission/423923) |  |
| [unionfind_with_potential](https://judge.yosupo.jp/problem/unionfind_with_potential) | 候補 | [unionfind.hpp](../../data_structure/unionfind/unionfind.hpp)：WeightedUnionFind と ModInt |
| [unionfind_with_potential_non_commutative_group](https://judge.yosupo.jp/problem/unionfind_with_potential_non_commutative_group) | 未整理 |  |
| [range_parallel_unionfind](https://judge.yosupo.jp/problem/range_parallel_unionfind) | 未整理 |  |
| [static_range_sum](https://judge.yosupo.jp/problem/static_range_sum) | 候補 | [fenwick_tree.hpp](../../data_structure/fenwick_tree.hpp)：累積和でも可 |
| [staticrmq](https://judge.yosupo.jp/problem/staticrmq) | [AC #423929](https://judge.yosupo.jp/submission/423929) |  |
| [point_add_range_sum](https://judge.yosupo.jp/problem/point_add_range_sum) | [AC #423926](https://judge.yosupo.jp/submission/423926) |  |
| [point_set_range_composite](https://judge.yosupo.jp/problem/point_set_range_composite) | [AC #423927](https://judge.yosupo.jp/submission/423927) |  |
| [point_set_range_composite_large_array](https://judge.yosupo.jp/problem/point_set_range_composite_large_array) | 候補 | [sparse_segtree.hpp](../../data_structure/segtree/sparse_segtree.hpp)：アフィン写像の合成 |
| [range_affine_point_get](https://judge.yosupo.jp/problem/range_affine_point_get) | 候補 | [dual_segtree.hpp](../../data_structure/segtree/dual_segtree.hpp) |
| [range_affine_range_sum](https://judge.yosupo.jp/problem/range_affine_range_sum) | [AC #423928](https://judge.yosupo.jp/submission/423928) |  |
| [range_affine_range_sum_large_array](https://judge.yosupo.jp/problem/range_affine_range_sum_large_array) | 候補 | [lazy_segtree.hpp](../../data_structure/segtree/lazy_segtree.hpp)：端点を圧縮し区間長を持つ |
| [persistent_range_affine_range_sum](https://judge.yosupo.jp/problem/persistent_range_affine_range_sum) | 未整理 |  |
| [range_set_range_composite](https://judge.yosupo.jp/problem/range_set_range_composite) | 候補 | [lazy_segtree.hpp](../../data_structure/segtree/lazy_segtree.hpp)：代入した写像の区間長乗 |
| [range_chmin_chmax_add_range_sum](https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum) | 候補 | [segtree_beats.hpp](../../data_structure/segtree/segtree_beats.hpp) |
| [range_kth_smallest](https://judge.yosupo.jp/problem/range_kth_smallest) | [AC #423903](https://judge.yosupo.jp/submission/423903) |  |
| [point_set_range_sort_range_composite](https://judge.yosupo.jp/problem/point_set_range_sort_range_composite) | 未整理 |  |
| [range_reverse_range_sum](https://judge.yosupo.jp/problem/range_reverse_range_sum) | 候補 | [lazy_reversible_treap.hpp](../../data_structure/lazy_reversible_treap.hpp) |
| [dynamic_sequence_range_affine_range_sum](https://judge.yosupo.jp/problem/dynamic_sequence_range_affine_range_sum) | 候補 | [lazy_reversible_treap.hpp](../../data_structure/lazy_reversible_treap.hpp) |
| [range_linear_add_range_min](https://judge.yosupo.jp/problem/range_linear_add_range_min) | 未整理 |  |
| [set_xor_min](https://judge.yosupo.jp/problem/set_xor_min) | 候補 | [binary_trie.hpp](../../data_structure/binary_trie.hpp)：重複を除く |
| [line_add_get_min](https://judge.yosupo.jp/problem/line_add_get_min) | 候補 | [li_chao_tree.hpp](../../data_structure/li_chao_tree.hpp) |
| [segment_add_get_min](https://judge.yosupo.jp/problem/segment_add_get_min) | 候補 | [li_chao_tree.hpp](../../data_structure/li_chao_tree.hpp) |
| [queue_operate_all_composite](https://judge.yosupo.jp/problem/queue_operate_all_composite) | [AC #424146](https://judge.yosupo.jp/submission/424146) |  |
| [deque_operate_all_composite](https://judge.yosupo.jp/problem/deque_operate_all_composite) | [AC #424004](https://judge.yosupo.jp/submission/424004) |  |
| [static_range_frequency](https://judge.yosupo.jp/problem/static_range_frequency) | 候補 | [wavelet_matrix.hpp](../../data_structure/wavelet_matrix.hpp) |
| [static_range_count_distinct](https://judge.yosupo.jp/problem/static_range_count_distinct) | [AC #424003](https://judge.yosupo.jp/submission/424003) |  |
| [static_range_mode_query](https://judge.yosupo.jp/problem/static_range_mode_query) | [AC #423904](https://judge.yosupo.jp/submission/423904) |  |
| [static_range_lis_query](https://judge.yosupo.jp/problem/static_range_lis_query) | 未整理 |  |
| [static_range_inversions_query](https://judge.yosupo.jp/problem/static_range_inversions_query) | 候補 | [range_inversions.hpp](../../algorithm/range_inversions.hpp) |
| [point_set_range_frequency](https://judge.yosupo.jp/problem/point_set_range_frequency) | 候補 | [ordered_set.hpp](../../data_structure/ordered_set.hpp)：(値, 添字) の順位差 |
| [rectangle_sum](https://judge.yosupo.jp/problem/rectangle_sum) | 候補 | [plane_sweap.hpp](../../algorithm/plane_sweap.hpp) |
| [point_add_rectangle_sum](https://judge.yosupo.jp/problem/point_add_rectangle_sum) | 候補 | [compressed_fenwick_tree_2d.hpp](../../data_structure/compressed_fenwick_tree_2d.hpp) |
| [rectangle_add_point_get](https://judge.yosupo.jp/problem/rectangle_add_point_get) | 候補 | [compressed_fenwick_tree_2d.hpp](../../data_structure/compressed_fenwick_tree_2d.hpp)：四隅の差分と累積和 |
| [static_rectangle_add_rectangle_sum](https://judge.yosupo.jp/problem/static_rectangle_add_rectangle_sum) | 候補 | [plane_sweap.hpp](../../algorithm/plane_sweap.hpp)：RectangleIntersectionAreaSum |
| [dynamic_point_set_rectangle_affine_rectangle_sum](https://judge.yosupo.jp/problem/dynamic_point_set_rectangle_affine_rectangle_sum) | 未整理 |  |
| [area_of_union_of_rectangles](https://judge.yosupo.jp/problem/area_of_union_of_rectangles) | 候補 | [plane_sweap.hpp](../../algorithm/plane_sweap.hpp) |
| [persistent_queue](https://judge.yosupo.jp/problem/persistent_queue) | 候補 | [persistent_segtree.hpp](../../data_structure/segtree/persistent_segtree.hpp)：版ごとに先頭・末尾を管理 |
| [persistent_unionfind](https://judge.yosupo.jp/problem/persistent_unionfind) | [AC #423905](https://judge.yosupo.jp/submission/423905) |  |

## Graph（AC 9/36）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [cycle_detection](https://judge.yosupo.jp/problem/cycle_detection) | [AC #424150](https://judge.yosupo.jp/submission/424150) |  |
| [cycle_detection_undirected](https://judge.yosupo.jp/problem/cycle_detection_undirected) | [AC #424151](https://judge.yosupo.jp/submission/424151) |  |
| [shortest_path](https://judge.yosupo.jp/problem/shortest_path) | [AC #423921](https://judge.yosupo.jp/submission/423921) |  |
| [scc](https://judge.yosupo.jp/problem/scc) | [AC #423922](https://judge.yosupo.jp/submission/423922) |  |
| [incremental_scc](https://judge.yosupo.jp/problem/incremental_scc) | 未整理 |  |
| [k_shortest_walk](https://judge.yosupo.jp/problem/k_shortest_walk) | [AC #423999](https://judge.yosupo.jp/submission/423999) |  |
| [two_edge_connected_components](https://judge.yosupo.jp/problem/two_edge_connected_components) | 候補 | [lowlink.hpp](../../graph/lowlink.hpp) |
| [three_edge_connected_components](https://judge.yosupo.jp/problem/three_edge_connected_components) | 未整理 |  |
| [biconnected_components](https://judge.yosupo.jp/problem/biconnected_components) | 候補 | [block_cut_forest.hpp](../../graph/block_cut_forest.hpp) |
| [connected_components_of_complement_graph](https://judge.yosupo.jp/problem/connected_components_of_complement_graph) | 未整理 |  |
| [eulerian_trail_directed](https://judge.yosupo.jp/problem/eulerian_trail_directed) | [AC #424152](https://judge.yosupo.jp/submission/424152) |  |
| [eulerian_trail_undirected](https://judge.yosupo.jp/problem/eulerian_trail_undirected) | [AC #424153](https://judge.yosupo.jp/submission/424153) |  |
| [st_numbering](https://judge.yosupo.jp/problem/st_numbering) | 未整理 |  |
| [min_cost_b_flow](https://judge.yosupo.jp/problem/min_cost_b_flow) | 未整理 |  |
| [bipartitematching](https://judge.yosupo.jp/problem/bipartitematching) | [AC #423932](https://judge.yosupo.jp/submission/423932) |  |
| [general_matching](https://judge.yosupo.jp/problem/general_matching) | 候補 | [general_matching.hpp](../../graph/general_matching.hpp) |
| [general_weighted_matching](https://judge.yosupo.jp/problem/general_weighted_matching) | 未整理 |  |
| [bipartite_edge_coloring](https://judge.yosupo.jp/problem/bipartite_edge_coloring) | 未整理 |  |
| [assignment](https://judge.yosupo.jp/problem/assignment) | 候補 | [hungarian.hpp](../../graph/hungarian.hpp) |
| [minimum_spanning_tree](https://judge.yosupo.jp/problem/minimum_spanning_tree) | 候補 | [minimum_spanning_tree.hpp](../../graph/minimum_spanning_tree.hpp)：元の辺番号を復元 |
| [directedmst](https://judge.yosupo.jp/problem/directedmst) | 未整理 |  |
| [minimum_diameter_spanning_tree](https://judge.yosupo.jp/problem/minimum_diameter_spanning_tree) | 未整理 |  |
| [dominatortree](https://judge.yosupo.jp/problem/dominatortree) | 候補 | [dominator_tree.hpp](../../graph/dominator_tree.hpp) |
| [maximum_independent_set](https://judge.yosupo.jp/problem/maximum_independent_set) | 候補 | [maximum_independent_set.hpp](../../graph/maximum_independent_set.hpp) |
| [chromatic_number](https://judge.yosupo.jp/problem/chromatic_number) | 未整理 |  |
| [chromatic_polynomial](https://judge.yosupo.jp/problem/chromatic_polynomial) | 未整理 |  |
| [enumerate_triangles](https://judge.yosupo.jp/problem/enumerate_triangles) | 未整理 |  |
| [enumerate_cliques](https://judge.yosupo.jp/problem/enumerate_cliques) | 未整理 |  |
| [counting_c4](https://judge.yosupo.jp/problem/counting_c4) | 未整理 |  |
| [tree_decomposition_width_2](https://judge.yosupo.jp/problem/tree_decomposition_width_2) | 未整理 |  |
| [global_minimum_cut_of_dynamic_star_augmented_graph](https://judge.yosupo.jp/problem/global_minimum_cut_of_dynamic_star_augmented_graph) | 未整理 |  |
| [chordal_graph_recognition](https://judge.yosupo.jp/problem/chordal_graph_recognition) | 未整理 |  |
| [dynamic_graph_vertex_add_component_sum](https://judge.yosupo.jp/problem/dynamic_graph_vertex_add_component_sum) | [AC #423910](https://judge.yosupo.jp/submission/423910) |  |
| [counting_eulerian_circuits](https://judge.yosupo.jp/problem/counting_eulerian_circuits) | 未整理 |  |
| [counting_spanning_tree_undirected](https://judge.yosupo.jp/problem/counting_spanning_tree_undirected) | 候補 | [matrix.hpp](../../math/matrix.hpp)：行列木定理 |
| [counting_spanning_tree_directed](https://judge.yosupo.jp/problem/counting_spanning_tree_directed) | 候補 | [matrix.hpp](../../math/matrix.hpp)：行列木定理 |

## Tree（AC 4/20）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [tree_diameter](https://judge.yosupo.jp/problem/tree_diameter) | 候補 | [tree_diameter.hpp](../../graph/tree_diameter.hpp) |
| [lca](https://judge.yosupo.jp/problem/lca) | 候補 | [heavy_light_decomposition.hpp](../../graph/heavy_light_decomposition.hpp) |
| [jump_on_tree](https://judge.yosupo.jp/problem/jump_on_tree) | 候補 | [heavy_light_decomposition.hpp](../../graph/heavy_light_decomposition.hpp) |
| [frequency_table_of_tree_distance](https://judge.yosupo.jp/problem/frequency_table_of_tree_distance) | 未整理 |  |
| [rooted_tree_isomorphism_classification](https://judge.yosupo.jp/problem/rooted_tree_isomorphism_classification) | 候補 | [tree_isomorphism.hpp](../../graph/tree_isomorphism.hpp) |
| [tree_path_composite_sum](https://judge.yosupo.jp/problem/tree_path_composite_sum) | 候補 | [tree_dp.hpp](../../graph/tree_dp.hpp)：全方位木 DP |
| [vertex_add_path_sum](https://judge.yosupo.jp/problem/vertex_add_path_sum) | 候補 | [heavy_light_decomposition.hpp](../../graph/heavy_light_decomposition.hpp)：Fenwick 木と併用 |
| [vertex_set_path_composite](https://judge.yosupo.jp/problem/vertex_set_path_composite) | 候補 | [heavy_light_decomposition.hpp](../../graph/heavy_light_decomposition.hpp)：順・逆方向の区間積 |
| [vertex_add_subtree_sum](https://judge.yosupo.jp/problem/vertex_add_subtree_sum) | 候補 | [heavy_light_decomposition.hpp](../../graph/heavy_light_decomposition.hpp)：Fenwick 木と併用 |
| [vertex_add_range_contour_sum_on_tree](https://judge.yosupo.jp/problem/vertex_add_range_contour_sum_on_tree) | [AC #423939](https://judge.yosupo.jp/submission/423939) |  |
| [vertex_get_range_contour_add_on_tree](https://judge.yosupo.jp/problem/vertex_get_range_contour_add_on_tree) | [AC #423940](https://judge.yosupo.jp/submission/423940) |  |
| [point_set_tree_path_composite_sum_fixed_root](https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum_fixed_root) | 未整理 |  |
| [point_set_tree_path_composite_sum](https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum) | 未整理 |  |
| [dynamic_tree_vertex_add_path_sum](https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_path_sum) | [AC #423909](https://judge.yosupo.jp/submission/423909) |  |
| [dynamic_tree_vertex_set_path_composite](https://judge.yosupo.jp/problem/dynamic_tree_vertex_set_path_composite) | [AC #423911](https://judge.yosupo.jp/submission/423911) |  |
| [dynamic_tree_vertex_add_subtree_sum](https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_subtree_sum) | 未整理 |  |
| [dynamic_tree_subtree_add_subtree_sum](https://judge.yosupo.jp/problem/dynamic_tree_subtree_add_subtree_sum) | 未整理 |  |
| [cartesian_tree](https://judge.yosupo.jp/problem/cartesian_tree) | 候補 | [cartesian_tree.hpp](../../graph/cartesian_tree.hpp) |
| [common_interval_decomposition_tree](https://judge.yosupo.jp/problem/common_interval_decomposition_tree) | 未整理 |  |
| [rooted_tree_topological_order_with_minimum_inversions](https://judge.yosupo.jp/problem/rooted_tree_topological_order_with_minimum_inversions) | 未整理 |  |

## Convolution（AC 7/15）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [convolution_mod](https://judge.yosupo.jp/problem/convolution_mod) | 候補 | [convolution.hpp](../../math/convolution/convolution.hpp) |
| [convolution_mod_1000000007](https://judge.yosupo.jp/problem/convolution_mod_1000000007) | [AC #423908](https://judge.yosupo.jp/submission/423908) |  |
| [convolution_mod_2_64](https://judge.yosupo.jp/problem/convolution_mod_2_64) | 未整理 |  |
| [convolution_mod_large](https://judge.yosupo.jp/problem/convolution_mod_large) | 未整理 |  |
| [bitwise_and_convolution](https://judge.yosupo.jp/problem/bitwise_and_convolution) | 候補 | [bitwise_convolution.hpp](../../math/convolution/bitwise_convolution.hpp) |
| [bitwise_xor_convolution](https://judge.yosupo.jp/problem/bitwise_xor_convolution) | [AC #424149](https://judge.yosupo.jp/submission/424149) |  |
| [gcd_convolution](https://judge.yosupo.jp/problem/gcd_convolution) | [AC #424147](https://judge.yosupo.jp/submission/424147) |  |
| [lcm_convolution](https://judge.yosupo.jp/problem/lcm_convolution) | [AC #424148](https://judge.yosupo.jp/submission/424148) |  |
| [multivariate_convolution](https://judge.yosupo.jp/problem/multivariate_convolution) | 未整理 |  |
| [multivariate_convolution_cyclic](https://judge.yosupo.jp/problem/multivariate_convolution_cyclic) | 未整理 |  |
| [mul_modp_convolution](https://judge.yosupo.jp/problem/mul_modp_convolution) | 未整理 |  |
| [mul_mod2n_convolution](https://judge.yosupo.jp/problem/mul_mod2n_convolution) | 未整理 |  |
| [min_plus_convolution_convex_arbitrary](https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary) | [AC #423912](https://judge.yosupo.jp/submission/423912) |  |
| [min_plus_convolution_convex_convex](https://judge.yosupo.jp/problem/min_plus_convolution_convex_convex) | [AC #423913](https://judge.yosupo.jp/submission/423913) |  |
| [min_plus_convolution_concave_arbitrary](https://judge.yosupo.jp/problem/min_plus_convolution_concave_arbitrary) | [AC #423914](https://judge.yosupo.jp/submission/423914) |  |

## Number Theory（AC 3/22）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [enumerate_quotients](https://judge.yosupo.jp/problem/enumerate_quotients) | 候補 | [quotient_ranges.hpp](../../math/quotient_ranges.hpp) |
| [primality_test](https://judge.yosupo.jp/problem/primality_test) | 候補 | [prime.hpp](../../math/prime.hpp) |
| [counting_primes](https://judge.yosupo.jp/problem/counting_primes) | 候補 | [fast_prime_count.hpp](../../math/fast_prime_count.hpp) |
| [enumerate_primes](https://judge.yosupo.jp/problem/enumerate_primes) | 候補 | [fast_prime_sieve.hpp](../../math/fast_prime_sieve.hpp) |
| [factorize](https://judge.yosupo.jp/problem/factorize) | [AC #423925](https://judge.yosupo.jp/submission/423925) |  |
| [primitive_root](https://judge.yosupo.jp/problem/primitive_root) | 候補 | [prime.hpp](../../math/prime.hpp) |
| [sum_of_floor_of_linear](https://judge.yosupo.jp/problem/sum_of_floor_of_linear) | 候補 | [floor_sum.hpp](../../math/floor_sum.hpp) |
| [min_of_mod_of_linear](https://judge.yosupo.jp/problem/min_of_mod_of_linear) | 候補 | [count_mod_less.hpp](../../math/count_mod_less.hpp)：答えを二分探索、時間要確認 |
| [rational_approximation](https://judge.yosupo.jp/problem/rational_approximation) | 候補 | [stern_brocot_tree.hpp](../../math/stern_brocot_tree.hpp) |
| [stern_brocot_tree](https://judge.yosupo.jp/problem/stern_brocot_tree) | 候補 | [stern_brocot_tree.hpp](../../math/stern_brocot_tree.hpp)：経路の符号化・復号を追加 |
| [counting_squarefrees](https://judge.yosupo.jp/problem/counting_squarefrees) | 未整理 |  |
| [sum_of_totient_function](https://judge.yosupo.jp/problem/sum_of_totient_function) | 候補 | [summatory_totient.hpp](../../math/summatory_totient.hpp) |
| [sum_of_multiplicative_function_large](https://judge.yosupo.jp/problem/sum_of_multiplicative_function_large) | 未整理 |  |
| [bernoulli_number](https://judge.yosupo.jp/problem/bernoulli_number) | 未整理 |  |
| [sqrt_mod](https://judge.yosupo.jp/problem/sqrt_mod) | [AC #424005](https://judge.yosupo.jp/submission/424005) |  |
| [kth_root_mod](https://judge.yosupo.jp/problem/kth_root_mod) | 未整理 |  |
| [kth_root_integer](https://judge.yosupo.jp/problem/kth_root_integer) | [AC #423924](https://judge.yosupo.jp/submission/423924) |  |
| [discrete_logarithm_mod](https://judge.yosupo.jp/problem/discrete_logarithm_mod) | 候補 | [discrete_log.hpp](../../math/discrete_log.hpp) |
| [tetration_mod](https://judge.yosupo.jp/problem/tetration_mod) | 未整理 |  |
| [gcd_of_gaussian_integers](https://judge.yosupo.jp/problem/gcd_of_gaussian_integers) | 未整理 |  |
| [two_square_sum](https://judge.yosupo.jp/problem/two_square_sum) | 未整理 |  |
| [nim_product_64](https://judge.yosupo.jp/problem/nim_product_64) | 未整理 |  |

## Polynomial（AC 8/26）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [inv_of_formal_power_series](https://judge.yosupo.jp/problem/inv_of_formal_power_series) | [過去AC #423873](https://judge.yosupo.jp/submission/423873) |  |
| [exp_of_formal_power_series](https://judge.yosupo.jp/problem/exp_of_formal_power_series) | [過去AC #423875](https://judge.yosupo.jp/submission/423875) |  |
| [log_of_formal_power_series](https://judge.yosupo.jp/problem/log_of_formal_power_series) | [過去AC #423874](https://judge.yosupo.jp/submission/423874) |  |
| [pow_of_formal_power_series](https://judge.yosupo.jp/problem/pow_of_formal_power_series) | [過去AC #423876](https://judge.yosupo.jp/submission/423876) |  |
| [sqrt_of_formal_power_series](https://judge.yosupo.jp/problem/sqrt_of_formal_power_series) | [過去AC #423877](https://judge.yosupo.jp/submission/423877) |  |
| [composition_of_formal_power_series](https://judge.yosupo.jp/problem/composition_of_formal_power_series) | 未整理 |  |
| [compositional_inverse_of_formal_power_series](https://judge.yosupo.jp/problem/compositional_inverse_of_formal_power_series) | 未整理 |  |
| [inv_of_formal_power_series_sparse](https://judge.yosupo.jp/problem/inv_of_formal_power_series_sparse) | 候補 | [formal_power_series.hpp](../../math/polynomial/formal_power_series.hpp)：密形式に展開した場合の時間要確認 |
| [exp_of_formal_power_series_sparse](https://judge.yosupo.jp/problem/exp_of_formal_power_series_sparse) | 候補 | [formal_power_series.hpp](../../math/polynomial/formal_power_series.hpp)：密形式に展開した場合の時間要確認 |
| [log_of_formal_power_series_sparse](https://judge.yosupo.jp/problem/log_of_formal_power_series_sparse) | 候補 | [formal_power_series.hpp](../../math/polynomial/formal_power_series.hpp)：密形式に展開した場合の時間要確認 |
| [pow_of_formal_power_series_sparse](https://judge.yosupo.jp/problem/pow_of_formal_power_series_sparse) | 候補 | [formal_power_series.hpp](../../math/polynomial/formal_power_series.hpp)：密形式に展開した場合の時間要確認 |
| [sqrt_of_formal_power_series_sparse](https://judge.yosupo.jp/problem/sqrt_of_formal_power_series_sparse) | 候補 | [formal_power_series.hpp](../../math/polynomial/formal_power_series.hpp)：密形式に展開した場合の時間要確認 |
| [product_of_polynomial_sequence](https://judge.yosupo.jp/problem/product_of_polynomial_sequence) | 候補 | [convolution.hpp](../../math/convolution/convolution.hpp)：分割統治 |
| [multipoint_evaluation](https://judge.yosupo.jp/problem/multipoint_evaluation) | [AC #423916](https://judge.yosupo.jp/submission/423916) |  |
| [multipoint_evaluation_on_geometric_sequence](https://judge.yosupo.jp/problem/multipoint_evaluation_on_geometric_sequence) | 未整理 |  |
| [polynomial_interpolation](https://judge.yosupo.jp/problem/polynomial_interpolation) | [AC #423917](https://judge.yosupo.jp/submission/423917) |  |
| [polynomial_interpolation_on_geometric_sequence](https://judge.yosupo.jp/problem/polynomial_interpolation_on_geometric_sequence) | 未整理 |  |
| [polynomial_taylor_shift](https://judge.yosupo.jp/problem/polynomial_taylor_shift) | 候補 | [taylor_shift.hpp](../../math/polynomial/taylor_shift.hpp) |
| [shift_of_sampling_points_of_polynomial](https://judge.yosupo.jp/problem/shift_of_sampling_points_of_polynomial) | 未整理 |  |
| [division_of_polynomials](https://judge.yosupo.jp/problem/division_of_polynomials) | [AC #423915](https://judge.yosupo.jp/submission/423915) |  |
| [inv_of_polynomials](https://judge.yosupo.jp/problem/inv_of_polynomials) | 未整理 |  |
| [factorization_of_polynomials](https://judge.yosupo.jp/problem/factorization_of_polynomials) | 未整理 |  |
| [conversion_from_monomial_basis_to_newton_basis](https://judge.yosupo.jp/problem/conversion_from_monomial_basis_to_newton_basis) | 未整理 |  |
| [polynomial_root_finding](https://judge.yosupo.jp/problem/polynomial_root_finding) | 未整理 |  |
| [composition_of_formal_power_series_large](https://judge.yosupo.jp/problem/composition_of_formal_power_series_large) | 未整理 |  |
| [compositional_inverse_of_formal_power_series_large](https://judge.yosupo.jp/problem/compositional_inverse_of_formal_power_series_large) | 未整理 |  |

## Set Power Series（AC 0/4）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [subset_convolution](https://judge.yosupo.jp/problem/subset_convolution) | 候補 | [subset_convolution.hpp](../../math/convolution/subset_convolution.hpp) |
| [power_projection_of_set_power_series](https://judge.yosupo.jp/problem/power_projection_of_set_power_series) | 未整理 |  |
| [exp_of_set_power_series](https://judge.yosupo.jp/problem/exp_of_set_power_series) | 未整理 |  |
| [polynomial_composite_set_power_series](https://judge.yosupo.jp/problem/polynomial_composite_set_power_series) | 未整理 |  |

## Enumerative Combinatorics（AC 0/18）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [factorial](https://judge.yosupo.jp/problem/factorial) | 未整理 |  |
| [many_factorials](https://judge.yosupo.jp/problem/many_factorials) | 未整理 |  |
| [montmort_number_mod](https://judge.yosupo.jp/problem/montmort_number_mod) | 未整理 |  |
| [bell_number](https://judge.yosupo.jp/problem/bell_number) | 候補 | [formal_power_series.hpp](../../math/polynomial/formal_power_series.hpp)：指数型母関数 |
| [binomial_coefficient](https://judge.yosupo.jp/problem/binomial_coefficient) | 候補 | [composite_binomial.hpp](../../math/composite_binomial.hpp) |
| [prefix_sum_of_binomial_coefficient](https://judge.yosupo.jp/problem/prefix_sum_of_binomial_coefficient) | 未整理 |  |
| [binomial_coefficient_prime_mod](https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod) | 候補 | [combination.hpp](../../math/combination.hpp)：動的な法 |
| [q_binomial_coefficient_prime_mod](https://judge.yosupo.jp/problem/q_binomial_coefficient_prime_mod) | 未整理 |  |
| [partition_function](https://judge.yosupo.jp/problem/partition_function) | 未整理 |  |
| [stirling_number_of_the_first_kind](https://judge.yosupo.jp/problem/stirling_number_of_the_first_kind) | 未整理 |  |
| [stirling_number_of_the_first_kind_fixed_k](https://judge.yosupo.jp/problem/stirling_number_of_the_first_kind_fixed_k) | 未整理 |  |
| [stirling_number_of_the_second_kind](https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind) | 候補 | [convolution.hpp](../../math/convolution/convolution.hpp)：階乗の逆数を使う畳み込み |
| [stirling_number_of_the_second_kind_fixed_k](https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind_fixed_k) | 未整理 |  |
| [stirling_number_of_the_first_kind_small_p_large_n](https://judge.yosupo.jp/problem/stirling_number_of_the_first_kind_small_p_large_n) | 未整理 |  |
| [stirling_number_of_the_second_kind_small_p_large_n](https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind_small_p_large_n) | 未整理 |  |
| [sharp_p_subset_sum](https://judge.yosupo.jp/problem/sharp_p_subset_sum) | 未整理 |  |
| [number_of_subsequences](https://judge.yosupo.jp/problem/number_of_subsequences) | 未整理 |  |
| [number_of_increasing_sequences_between_two_sequences](https://judge.yosupo.jp/problem/number_of_increasing_sequences_between_two_sequences) | 未整理 |  |

## Linear Algebra（AC 0/17）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [matrix_product](https://judge.yosupo.jp/problem/matrix_product) | 候補 | [matrix.hpp](../../math/matrix.hpp) |
| [matrix_product_mod_2](https://judge.yosupo.jp/problem/matrix_product_mod_2) | 未整理 |  |
| [pow_of_matrix](https://judge.yosupo.jp/problem/pow_of_matrix) | 候補 | [matrix.hpp](../../math/matrix.hpp) |
| [matrix_det](https://judge.yosupo.jp/problem/matrix_det) | 候補 | [matrix.hpp](../../math/matrix.hpp) |
| [matrix_det_arbitrary_mod](https://judge.yosupo.jp/problem/matrix_det_arbitrary_mod) | 未整理 |  |
| [matrix_det_mod_2](https://judge.yosupo.jp/problem/matrix_det_mod_2) | 候補 | [solve_gf2.hpp](../../math/solve_gf2.hpp)：係数行列の階数を利用 |
| [sparse_matrix_det](https://judge.yosupo.jp/problem/sparse_matrix_det) | 未整理 |  |
| [matrix_rank](https://judge.yosupo.jp/problem/matrix_rank) | 候補 | [matrix.hpp](../../math/matrix.hpp) |
| [matrix_rank_mod_2](https://judge.yosupo.jp/problem/matrix_rank_mod_2) | 候補 | [solve_gf2.hpp](../../math/solve_gf2.hpp)：係数行列の階数を利用 |
| [system_of_linear_equations](https://judge.yosupo.jp/problem/system_of_linear_equations) | 未整理 |  |
| [system_of_linear_equations_mod_2](https://judge.yosupo.jp/problem/system_of_linear_equations_mod_2) | 未整理 |  |
| [inverse_matrix](https://judge.yosupo.jp/problem/inverse_matrix) | 未整理 |  |
| [inverse_matrix_mod_2](https://judge.yosupo.jp/problem/inverse_matrix_mod_2) | 未整理 |  |
| [adjugate_matrix](https://judge.yosupo.jp/problem/adjugate_matrix) | 未整理 |  |
| [characteristic_polynomial](https://judge.yosupo.jp/problem/characteristic_polynomial) | 未整理 |  |
| [hafnian_of_matrix](https://judge.yosupo.jp/problem/hafnian_of_matrix) | 未整理 |  |
| [intersection_of_f2_vector_spaces](https://judge.yosupo.jp/problem/intersection_of_f2_vector_spaces) | 未整理 |  |

## String（AC 3/11）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [zalgorithm](https://judge.yosupo.jp/problem/zalgorithm) | [AC #423930](https://judge.yosupo.jp/submission/423930) |  |
| [enumerate_palindromes](https://judge.yosupo.jp/problem/enumerate_palindromes) | 候補 | [manacher.hpp](../../string/manacher.hpp) |
| [suffixarray](https://judge.yosupo.jp/problem/suffixarray) | [AC #423931](https://judge.yosupo.jp/submission/423931) |  |
| [number_of_substrings](https://judge.yosupo.jp/problem/number_of_substrings) | 候補 | [distinct_substring_index.hpp](../../string/distinct_substring_index.hpp) |
| [runenumerate](https://judge.yosupo.jp/problem/runenumerate) | [AC #423906](https://judge.yosupo.jp/submission/423906) |  |
| [prefix_substring_lcs](https://judge.yosupo.jp/problem/prefix_substring_lcs) | 未整理 |  |
| [lyndon_factorization](https://judge.yosupo.jp/problem/lyndon_factorization) | 候補 | [lyndon_factorization.hpp](../../string/lyndon_factorization.hpp) |
| [longest_common_substring](https://judge.yosupo.jp/problem/longest_common_substring) | 候補 | [longest_common_substring_many.hpp](../../string/longest_common_substring_many.hpp) |
| [eertree](https://judge.yosupo.jp/problem/eertree) | 候補 | [palindromic_tree.hpp](../../string/palindromic_tree.hpp)：親の復元・節点番号の変換 |
| [palindromes_in_deque](https://judge.yosupo.jp/problem/palindromes_in_deque) | 未整理 |  |
| [wildcard_pattern_matching](https://judge.yosupo.jp/problem/wildcard_pattern_matching) | 未整理 |  |

## Geometry（AC 0/8）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [sort_points_by_argument](https://judge.yosupo.jp/problem/sort_points_by_argument) | 候補 | [arg_sort.hpp](../../geometry/arg_sort.hpp) |
| [static_convex_hull](https://judge.yosupo.jp/problem/static_convex_hull) | 候補 | [convex_hull.hpp](../../geometry/convex_hull.hpp) |
| [count_points_in_triangle](https://judge.yosupo.jp/problem/count_points_in_triangle) | 未整理 |  |
| [closest_pair](https://judge.yosupo.jp/problem/closest_pair) | 候補 | [closest_pair.hpp](../../geometry/closest_pair.hpp) |
| [furthest_pair](https://judge.yosupo.jp/problem/furthest_pair) | 候補 | [farthest_pair.hpp](../../geometry/farthest_pair.hpp) |
| [convex_layers](https://judge.yosupo.jp/problem/convex_layers) | 未整理 |  |
| [manhattanmst](https://judge.yosupo.jp/problem/manhattanmst) | 候補 | [manhattan_mst.hpp](../../geometry/manhattan_mst.hpp) |
| [euclidean_mst](https://judge.yosupo.jp/problem/euclidean_mst) | 未整理 |  |

## Big Integer（AC 0/6）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [addition_of_big_integers](https://judge.yosupo.jp/problem/addition_of_big_integers) | 未整理 |  |
| [multiplication_of_big_integers](https://judge.yosupo.jp/problem/multiplication_of_big_integers) | 未整理 |  |
| [division_of_big_integers](https://judge.yosupo.jp/problem/division_of_big_integers) | 未整理 |  |
| [addition_of_hex_big_integers](https://judge.yosupo.jp/problem/addition_of_hex_big_integers) | 未整理 |  |
| [multiplication_of_hex_big_integers](https://judge.yosupo.jp/problem/multiplication_of_hex_big_integers) | 未整理 |  |
| [division_of_hex_big_integers](https://judge.yosupo.jp/problem/division_of_hex_big_integers) | 未整理 |  |

## Other（AC 2/7）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [two_sat](https://judge.yosupo.jp/problem/two_sat) | 候補 | [two_sat.hpp](../../graph/two_sat.hpp) |
| [longest_increasing_subsequence](https://judge.yosupo.jp/problem/longest_increasing_subsequence) | 候補 | [lis.hpp](../../algorithm/lis.hpp) |
| [sum_of_exponential_times_polynomial](https://judge.yosupo.jp/problem/sum_of_exponential_times_polynomial) | 未整理 |  |
| [sum_of_exponential_times_polynomial_limit](https://judge.yosupo.jp/problem/sum_of_exponential_times_polynomial_limit) | 未整理 |  |
| [find_linear_recurrence](https://judge.yosupo.jp/problem/find_linear_recurrence) | [過去AC #423898](https://judge.yosupo.jp/submission/423898) |  |
| [kth_term_of_linearly_recurrent_sequence](https://judge.yosupo.jp/problem/kth_term_of_linearly_recurrent_sequence) | [過去AC #423899](https://judge.yosupo.jp/submission/423899) |  |
| [consecutive_terms_of_linear_recurrent_sequence](https://judge.yosupo.jp/problem/consecutive_terms_of_linear_recurrent_sequence) | 未整理 |  |

## カテゴリ未掲載（AC 1/20）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [aho_corasick](https://judge.yosupo.jp/problem/aho_corasick) | 未整理 |  |
| [all_furthest_neighbors](https://judge.yosupo.jp/problem/all_furthest_neighbors) | 未整理 |  |
| [bipartite_independent_set](https://judge.yosupo.jp/problem/bipartite_independent_set) | 候補 | [bipartite_matching.hpp](../../graph/bipartite_matching.hpp)：交互路探索で復元 |
| [convolution_F_2_64](https://judge.yosupo.jp/problem/convolution_F_2_64) | 未整理 |  |
| [deque](https://judge.yosupo.jp/problem/deque) | 候補 | [lazy_reversible_treap.hpp](../../data_structure/lazy_reversible_treap.hpp)：標準の deque でも可 |
| [dirichlet_convolution_and_prefix_sums](https://judge.yosupo.jp/problem/dirichlet_convolution_and_prefix_sums) | 未整理 |  |
| [dirichlet_inverse_and_prefix_sums](https://judge.yosupo.jp/problem/dirichlet_inverse_and_prefix_sums) | 未整理 |  |
| [discrete_logarithm_fixed_mod](https://judge.yosupo.jp/problem/discrete_logarithm_fixed_mod) | 未整理 |  |
| [incremental_minimum_spanning_forest](https://judge.yosupo.jp/problem/incremental_minimum_spanning_forest) | 未整理 |  |
| [inv_of_formal_power_series_2d](https://judge.yosupo.jp/problem/inv_of_formal_power_series_2d) | 未整理 |  |
| [log_of_set_power_series](https://judge.yosupo.jp/problem/log_of_set_power_series) | 未整理 |  |
| [majority_voting](https://judge.yosupo.jp/problem/majority_voting) | 未整理 |  |
| [minimum_enclosing_circle](https://judge.yosupo.jp/problem/minimum_enclosing_circle) | 未整理 |  |
| [minimum_steiner_tree](https://judge.yosupo.jp/problem/minimum_steiner_tree) | [AC #424006](https://judge.yosupo.jp/submission/424006) |  |
| [permutation_group_order](https://judge.yosupo.jp/problem/permutation_group_order) | 未整理 |  |
| [pfaffian_of_matrix](https://judge.yosupo.jp/problem/pfaffian_of_matrix) | 未整理 |  |
| [prefix_sum_of_polynomial](https://judge.yosupo.jp/problem/prefix_sum_of_polynomial) | 未整理 |  |
| [range_add_range_min](https://judge.yosupo.jp/problem/range_add_range_min) | 候補 | [lazy_segtree.hpp](../../data_structure/segtree/lazy_segtree.hpp) |
| [static_range_sum_with_upper_bound](https://judge.yosupo.jp/problem/static_range_sum_with_upper_bound) | 候補 | [wavelet_matrix.hpp](../../data_structure/wavelet_matrix.hpp)：個数と和 |
| [sum_of_multiplicative_function](https://judge.yosupo.jp/problem/sum_of_multiplicative_function) | 未整理 |  |
