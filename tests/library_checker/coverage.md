# Library Checker 全問一覧

**全256問：AC 256問（ソース収録 249、過去AC 7）、既存ヘッダの候補 0問、未整理 0問。** [検証記録とビルド方法](README.md)

- 2026-12-15（日本時間）の[公式問題一覧](https://v3.api.judge.yosupo.jp/problems)を、[公式リポジトリ `6a94d97`](https://github.com/yosupo06/library-checker-problems/tree/6a94d97d96c5857de0c4b2a96ff85b49062ce9d3) の `*/*/info.toml`（`test/` を除く）と照合。問題 ID は完全一致。
- [カテゴリ一覧](https://v3.api.judge.yosupo.jp/categories)の236問（Sample 3問を含む）に、カテゴリ未掲載の20問を加えた。区分はこの時点のもの。
- 「候補」は再利用を試すヘッダ。入出力の変換・他の部品との併用・制限時間の確認などが必要で、AC を意味しない。「未整理」も新規実装が必要とは限らない。

## Sample（AC 3/3）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [aplusb](https://judge.yosupo.jp/problem/aplusb) | [AC #424256](https://judge.yosupo.jp/submission/424256) |  |
| [many_aplusb](https://judge.yosupo.jp/problem/many_aplusb) | [AC #424257](https://judge.yosupo.jp/submission/424257) |  |
| [many_aplusb_128bit](https://judge.yosupo.jp/problem/many_aplusb_128bit) | [AC #424258](https://judge.yosupo.jp/submission/424258) |  |

## Data Structure（AC 43/43）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [associative_array](https://judge.yosupo.jp/problem/associative_array) | [AC #424145](https://judge.yosupo.jp/submission/424145) |  |
| [predecessor_problem](https://judge.yosupo.jp/problem/predecessor_problem) | [AC #424158](https://judge.yosupo.jp/submission/424158) |  |
| [ordered_set](https://judge.yosupo.jp/problem/ordered_set) | [AC #424157](https://judge.yosupo.jp/submission/424157) |  |
| [double_ended_priority_queue](https://judge.yosupo.jp/problem/double_ended_priority_queue) | [AC #424204](https://judge.yosupo.jp/submission/424204) |  |
| [unionfind](https://judge.yosupo.jp/problem/unionfind) | [AC #423923](https://judge.yosupo.jp/submission/423923) |  |
| [unionfind_with_potential](https://judge.yosupo.jp/problem/unionfind_with_potential) | [AC #424245](https://judge.yosupo.jp/submission/424245) |  |
| [unionfind_with_potential_non_commutative_group](https://judge.yosupo.jp/problem/unionfind_with_potential_non_commutative_group) | [AC #424351](https://judge.yosupo.jp/submission/424351) |  |
| [range_parallel_unionfind](https://judge.yosupo.jp/problem/range_parallel_unionfind) | [AC #424262](https://judge.yosupo.jp/submission/424262) |  |
| [static_range_sum](https://judge.yosupo.jp/problem/static_range_sum) | [AC #424160](https://judge.yosupo.jp/submission/424160) |  |
| [staticrmq](https://judge.yosupo.jp/problem/staticrmq) | [AC #423929](https://judge.yosupo.jp/submission/423929) |  |
| [point_add_range_sum](https://judge.yosupo.jp/problem/point_add_range_sum) | [AC #423926](https://judge.yosupo.jp/submission/423926) |  |
| [point_set_range_composite](https://judge.yosupo.jp/problem/point_set_range_composite) | [AC #423927](https://judge.yosupo.jp/submission/423927) |  |
| [point_set_range_composite_large_array](https://judge.yosupo.jp/problem/point_set_range_composite_large_array) | [AC #424225](https://judge.yosupo.jp/submission/424225) |  |
| [range_affine_point_get](https://judge.yosupo.jp/problem/range_affine_point_get) | [AC #424187](https://judge.yosupo.jp/submission/424187) |  |
| [range_affine_range_sum](https://judge.yosupo.jp/problem/range_affine_range_sum) | [AC #423928](https://judge.yosupo.jp/submission/423928) |  |
| [range_affine_range_sum_large_array](https://judge.yosupo.jp/problem/range_affine_range_sum_large_array) | [AC #424226](https://judge.yosupo.jp/submission/424226) |  |
| [persistent_range_affine_range_sum](https://judge.yosupo.jp/problem/persistent_range_affine_range_sum) | [AC #424354](https://judge.yosupo.jp/submission/424354) |  |
| [range_set_range_composite](https://judge.yosupo.jp/problem/range_set_range_composite) | [AC #424246](https://judge.yosupo.jp/submission/424246) |  |
| [range_chmin_chmax_add_range_sum](https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum) | [AC #424227](https://judge.yosupo.jp/submission/424227) |  |
| [range_kth_smallest](https://judge.yosupo.jp/problem/range_kth_smallest) | [AC #423903](https://judge.yosupo.jp/submission/423903) |  |
| [point_set_range_sort_range_composite](https://judge.yosupo.jp/problem/point_set_range_sort_range_composite) | [AC #424460](https://judge.yosupo.jp/submission/424460) |  |
| [range_reverse_range_sum](https://judge.yosupo.jp/problem/range_reverse_range_sum) | [AC #424229](https://judge.yosupo.jp/submission/424229) |  |
| [dynamic_sequence_range_affine_range_sum](https://judge.yosupo.jp/problem/dynamic_sequence_range_affine_range_sum) | [AC #424230](https://judge.yosupo.jp/submission/424230) |  |
| [range_linear_add_range_min](https://judge.yosupo.jp/problem/range_linear_add_range_min) | [AC #424419](https://judge.yosupo.jp/submission/424419) |  |
| [set_xor_min](https://judge.yosupo.jp/problem/set_xor_min) | [AC #424159](https://judge.yosupo.jp/submission/424159) |  |
| [line_add_get_min](https://judge.yosupo.jp/problem/line_add_get_min) | [AC #424186](https://judge.yosupo.jp/submission/424186) |  |
| [segment_add_get_min](https://judge.yosupo.jp/problem/segment_add_get_min) | [AC #424206](https://judge.yosupo.jp/submission/424206) |  |
| [queue_operate_all_composite](https://judge.yosupo.jp/problem/queue_operate_all_composite) | [AC #424146](https://judge.yosupo.jp/submission/424146) |  |
| [deque_operate_all_composite](https://judge.yosupo.jp/problem/deque_operate_all_composite) | [AC #424004](https://judge.yosupo.jp/submission/424004) |  |
| [static_range_frequency](https://judge.yosupo.jp/problem/static_range_frequency) | [AC #424185](https://judge.yosupo.jp/submission/424185) |  |
| [static_range_count_distinct](https://judge.yosupo.jp/problem/static_range_count_distinct) | [AC #424003](https://judge.yosupo.jp/submission/424003) |  |
| [static_range_mode_query](https://judge.yosupo.jp/problem/static_range_mode_query) | [AC #423904](https://judge.yosupo.jp/submission/423904) |  |
| [static_range_lis_query](https://judge.yosupo.jp/problem/static_range_lis_query) | [AC #424455](https://judge.yosupo.jp/submission/424455) |  |
| [static_range_inversions_query](https://judge.yosupo.jp/problem/static_range_inversions_query) | [AC #424205](https://judge.yosupo.jp/submission/424205) |  |
| [point_set_range_frequency](https://judge.yosupo.jp/problem/point_set_range_frequency) | [AC #424231](https://judge.yosupo.jp/submission/424231) |  |
| [rectangle_sum](https://judge.yosupo.jp/problem/rectangle_sum) | [AC #424221](https://judge.yosupo.jp/submission/424221) |  |
| [point_add_rectangle_sum](https://judge.yosupo.jp/problem/point_add_rectangle_sum) | [AC #424223](https://judge.yosupo.jp/submission/424223) |  |
| [rectangle_add_point_get](https://judge.yosupo.jp/problem/rectangle_add_point_get) | [AC #424248](https://judge.yosupo.jp/submission/424248) |  |
| [static_rectangle_add_rectangle_sum](https://judge.yosupo.jp/problem/static_rectangle_add_rectangle_sum) | [AC #424244](https://judge.yosupo.jp/submission/424244) |  |
| [dynamic_point_set_rectangle_affine_rectangle_sum](https://judge.yosupo.jp/problem/dynamic_point_set_rectangle_affine_rectangle_sum) | [AC #424479](https://judge.yosupo.jp/submission/424479) |  |
| [area_of_union_of_rectangles](https://judge.yosupo.jp/problem/area_of_union_of_rectangles) | [AC #424222](https://judge.yosupo.jp/submission/424222) |  |
| [persistent_queue](https://judge.yosupo.jp/problem/persistent_queue) | [AC #424247](https://judge.yosupo.jp/submission/424247) |  |
| [persistent_unionfind](https://judge.yosupo.jp/problem/persistent_unionfind) | [AC #423905](https://judge.yosupo.jp/submission/423905) |  |

## Graph（AC 36/36）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [cycle_detection](https://judge.yosupo.jp/problem/cycle_detection) | [AC #424150](https://judge.yosupo.jp/submission/424150) |  |
| [cycle_detection_undirected](https://judge.yosupo.jp/problem/cycle_detection_undirected) | [AC #424151](https://judge.yosupo.jp/submission/424151) |  |
| [shortest_path](https://judge.yosupo.jp/problem/shortest_path) | [AC #423921](https://judge.yosupo.jp/submission/423921) |  |
| [scc](https://judge.yosupo.jp/problem/scc) | [AC #423922](https://judge.yosupo.jp/submission/423922) |  |
| [incremental_scc](https://judge.yosupo.jp/problem/incremental_scc) | [AC #424423](https://judge.yosupo.jp/submission/424423) |  |
| [k_shortest_walk](https://judge.yosupo.jp/problem/k_shortest_walk) | [AC #423999](https://judge.yosupo.jp/submission/423999) |  |
| [two_edge_connected_components](https://judge.yosupo.jp/problem/two_edge_connected_components) | [AC #424164](https://judge.yosupo.jp/submission/424164) |  |
| [three_edge_connected_components](https://judge.yosupo.jp/problem/three_edge_connected_components) | [AC #424428](https://judge.yosupo.jp/submission/424428) |  |
| [biconnected_components](https://judge.yosupo.jp/problem/biconnected_components) | [AC #424188](https://judge.yosupo.jp/submission/424188) |  |
| [connected_components_of_complement_graph](https://judge.yosupo.jp/problem/connected_components_of_complement_graph) | [AC #424264](https://judge.yosupo.jp/submission/424264) |  |
| [eulerian_trail_directed](https://judge.yosupo.jp/problem/eulerian_trail_directed) | [AC #424152](https://judge.yosupo.jp/submission/424152) |  |
| [eulerian_trail_undirected](https://judge.yosupo.jp/problem/eulerian_trail_undirected) | [AC #424153](https://judge.yosupo.jp/submission/424153) |  |
| [st_numbering](https://judge.yosupo.jp/problem/st_numbering) | [AC #424365](https://judge.yosupo.jp/submission/424365) |  |
| [min_cost_b_flow](https://judge.yosupo.jp/problem/min_cost_b_flow) | [AC #424461](https://judge.yosupo.jp/submission/424461) |  |
| [bipartitematching](https://judge.yosupo.jp/problem/bipartitematching) | [AC #423932](https://judge.yosupo.jp/submission/423932) |  |
| [general_matching](https://judge.yosupo.jp/problem/general_matching) | [AC #424189](https://judge.yosupo.jp/submission/424189) |  |
| [general_weighted_matching](https://judge.yosupo.jp/problem/general_weighted_matching) | [AC #424476](https://judge.yosupo.jp/submission/424476) |  |
| [bipartite_edge_coloring](https://judge.yosupo.jp/problem/bipartite_edge_coloring) | [AC #424399](https://judge.yosupo.jp/submission/424399) |  |
| [assignment](https://judge.yosupo.jp/problem/assignment) | [AC #424191](https://judge.yosupo.jp/submission/424191) |  |
| [minimum_spanning_tree](https://judge.yosupo.jp/problem/minimum_spanning_tree) | [AC #424163](https://judge.yosupo.jp/submission/424163) |  |
| [directedmst](https://judge.yosupo.jp/problem/directedmst) | [AC #424289](https://judge.yosupo.jp/submission/424289) |  |
| [minimum_diameter_spanning_tree](https://judge.yosupo.jp/problem/minimum_diameter_spanning_tree) | [AC #424437](https://judge.yosupo.jp/submission/424437) |  |
| [dominatortree](https://judge.yosupo.jp/problem/dominatortree) | [AC #424209](https://judge.yosupo.jp/submission/424209) |  |
| [maximum_independent_set](https://judge.yosupo.jp/problem/maximum_independent_set) | [AC #424208](https://judge.yosupo.jp/submission/424208) |  |
| [chromatic_number](https://judge.yosupo.jp/problem/chromatic_number) | [AC #424418](https://judge.yosupo.jp/submission/424418) |  |
| [chromatic_polynomial](https://judge.yosupo.jp/problem/chromatic_polynomial) | [AC #424434](https://judge.yosupo.jp/submission/424434) |  |
| [enumerate_triangles](https://judge.yosupo.jp/problem/enumerate_triangles) | [AC #424298](https://judge.yosupo.jp/submission/424298) |  |
| [enumerate_cliques](https://judge.yosupo.jp/problem/enumerate_cliques) | [AC #424367](https://judge.yosupo.jp/submission/424367) |  |
| [counting_c4](https://judge.yosupo.jp/problem/counting_c4) | [AC #424299](https://judge.yosupo.jp/submission/424299) |  |
| [tree_decomposition_width_2](https://judge.yosupo.jp/problem/tree_decomposition_width_2) | [AC #424438](https://judge.yosupo.jp/submission/424438) |  |
| [global_minimum_cut_of_dynamic_star_augmented_graph](https://judge.yosupo.jp/problem/global_minimum_cut_of_dynamic_star_augmented_graph) | [AC #424480](https://judge.yosupo.jp/submission/424480) |  |
| [chordal_graph_recognition](https://judge.yosupo.jp/problem/chordal_graph_recognition) | [AC #424368](https://judge.yosupo.jp/submission/424368) |  |
| [dynamic_graph_vertex_add_component_sum](https://judge.yosupo.jp/problem/dynamic_graph_vertex_add_component_sum) | [AC #423910](https://judge.yosupo.jp/submission/423910) |  |
| [counting_eulerian_circuits](https://judge.yosupo.jp/problem/counting_eulerian_circuits) | [AC #424265](https://judge.yosupo.jp/submission/424265) |  |
| [counting_spanning_tree_undirected](https://judge.yosupo.jp/problem/counting_spanning_tree_undirected) | [AC #424232](https://judge.yosupo.jp/submission/424232) |  |
| [counting_spanning_tree_directed](https://judge.yosupo.jp/problem/counting_spanning_tree_directed) | [AC #424233](https://judge.yosupo.jp/submission/424233) |  |

## Tree（AC 20/20）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [tree_diameter](https://judge.yosupo.jp/problem/tree_diameter) | [AC #424165](https://judge.yosupo.jp/submission/424165) |  |
| [lca](https://judge.yosupo.jp/problem/lca) | [AC #424162](https://judge.yosupo.jp/submission/424162) |  |
| [jump_on_tree](https://judge.yosupo.jp/problem/jump_on_tree) | [AC #424192](https://judge.yosupo.jp/submission/424192) |  |
| [frequency_table_of_tree_distance](https://judge.yosupo.jp/problem/frequency_table_of_tree_distance) | [AC #424352](https://judge.yosupo.jp/submission/424352) |  |
| [rooted_tree_isomorphism_classification](https://judge.yosupo.jp/problem/rooted_tree_isomorphism_classification) | [AC #424194](https://judge.yosupo.jp/submission/424194) |  |
| [tree_path_composite_sum](https://judge.yosupo.jp/problem/tree_path_composite_sum) | [AC #424235](https://judge.yosupo.jp/submission/424235) |  |
| [vertex_add_path_sum](https://judge.yosupo.jp/problem/vertex_add_path_sum) | [AC #424210](https://judge.yosupo.jp/submission/424210) |  |
| [vertex_set_path_composite](https://judge.yosupo.jp/problem/vertex_set_path_composite) | [AC #424211](https://judge.yosupo.jp/submission/424211) |  |
| [vertex_add_subtree_sum](https://judge.yosupo.jp/problem/vertex_add_subtree_sum) | [AC #424213](https://judge.yosupo.jp/submission/424213) |  |
| [vertex_add_range_contour_sum_on_tree](https://judge.yosupo.jp/problem/vertex_add_range_contour_sum_on_tree) | [AC #423939](https://judge.yosupo.jp/submission/423939) |  |
| [vertex_get_range_contour_add_on_tree](https://judge.yosupo.jp/problem/vertex_get_range_contour_add_on_tree) | [AC #423940](https://judge.yosupo.jp/submission/423940) |  |
| [point_set_tree_path_composite_sum_fixed_root](https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum_fixed_root) | [AC #424386](https://judge.yosupo.jp/submission/424386) |  |
| [point_set_tree_path_composite_sum](https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum) | [AC #424469](https://judge.yosupo.jp/submission/424469) |  |
| [dynamic_tree_vertex_add_path_sum](https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_path_sum) | [AC #423909](https://judge.yosupo.jp/submission/423909) |  |
| [dynamic_tree_vertex_set_path_composite](https://judge.yosupo.jp/problem/dynamic_tree_vertex_set_path_composite) | [AC #423911](https://judge.yosupo.jp/submission/423911) |  |
| [dynamic_tree_vertex_add_subtree_sum](https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_subtree_sum) | [AC #424263](https://judge.yosupo.jp/submission/424263) |  |
| [dynamic_tree_subtree_add_subtree_sum](https://judge.yosupo.jp/problem/dynamic_tree_subtree_add_subtree_sum) | [AC #424462](https://judge.yosupo.jp/submission/424462) |  |
| [cartesian_tree](https://judge.yosupo.jp/problem/cartesian_tree) | [AC #424193](https://judge.yosupo.jp/submission/424193) |  |
| [common_interval_decomposition_tree](https://judge.yosupo.jp/problem/common_interval_decomposition_tree) | [AC #424465](https://judge.yosupo.jp/submission/424465) |  |
| [rooted_tree_topological_order_with_minimum_inversions](https://judge.yosupo.jp/problem/rooted_tree_topological_order_with_minimum_inversions) | [AC #424409](https://judge.yosupo.jp/submission/424409) |  |

## Convolution（AC 15/15）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [convolution_mod](https://judge.yosupo.jp/problem/convolution_mod) | [AC #424161](https://judge.yosupo.jp/submission/424161) |  |
| [convolution_mod_1000000007](https://judge.yosupo.jp/problem/convolution_mod_1000000007) | [AC #423908](https://judge.yosupo.jp/submission/423908) |  |
| [convolution_mod_2_64](https://judge.yosupo.jp/problem/convolution_mod_2_64) | [AC #424295](https://judge.yosupo.jp/submission/424295) |  |
| [convolution_mod_large](https://judge.yosupo.jp/problem/convolution_mod_large) | [AC #424481](https://judge.yosupo.jp/submission/424481) |  |
| [bitwise_and_convolution](https://judge.yosupo.jp/problem/bitwise_and_convolution) | [AC #424168](https://judge.yosupo.jp/submission/424168) |  |
| [bitwise_xor_convolution](https://judge.yosupo.jp/problem/bitwise_xor_convolution) | [AC #424149](https://judge.yosupo.jp/submission/424149) |  |
| [gcd_convolution](https://judge.yosupo.jp/problem/gcd_convolution) | [AC #424147](https://judge.yosupo.jp/submission/424147) |  |
| [lcm_convolution](https://judge.yosupo.jp/problem/lcm_convolution) | [AC #424148](https://judge.yosupo.jp/submission/424148) |  |
| [multivariate_convolution](https://judge.yosupo.jp/problem/multivariate_convolution) | [AC #424413](https://judge.yosupo.jp/submission/424413) |  |
| [multivariate_convolution_cyclic](https://judge.yosupo.jp/problem/multivariate_convolution_cyclic) | [AC #424463](https://judge.yosupo.jp/submission/424463) |  |
| [mul_modp_convolution](https://judge.yosupo.jp/problem/mul_modp_convolution) | [AC #424266](https://judge.yosupo.jp/submission/424266) |  |
| [mul_mod2n_convolution](https://judge.yosupo.jp/problem/mul_mod2n_convolution) | [AC #424445](https://judge.yosupo.jp/submission/424445) |  |
| [min_plus_convolution_convex_arbitrary](https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary) | [AC #423912](https://judge.yosupo.jp/submission/423912) |  |
| [min_plus_convolution_convex_convex](https://judge.yosupo.jp/problem/min_plus_convolution_convex_convex) | [AC #423913](https://judge.yosupo.jp/submission/423913) |  |
| [min_plus_convolution_concave_arbitrary](https://judge.yosupo.jp/problem/min_plus_convolution_concave_arbitrary) | [AC #423914](https://judge.yosupo.jp/submission/423914) |  |

## Number Theory（AC 22/22）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [enumerate_quotients](https://judge.yosupo.jp/problem/enumerate_quotients) | [AC #424195](https://judge.yosupo.jp/submission/424195) |  |
| [primality_test](https://judge.yosupo.jp/problem/primality_test) | [AC #424172](https://judge.yosupo.jp/submission/424172) |  |
| [counting_primes](https://judge.yosupo.jp/problem/counting_primes) | [AC #424170](https://judge.yosupo.jp/submission/424170) |  |
| [enumerate_primes](https://judge.yosupo.jp/problem/enumerate_primes) | [AC #424214](https://judge.yosupo.jp/submission/424214) |  |
| [factorize](https://judge.yosupo.jp/problem/factorize) | [AC #423925](https://judge.yosupo.jp/submission/423925) |  |
| [primitive_root](https://judge.yosupo.jp/problem/primitive_root) | [AC #424196](https://judge.yosupo.jp/submission/424196) |  |
| [sum_of_floor_of_linear](https://judge.yosupo.jp/problem/sum_of_floor_of_linear) | [AC #424173](https://judge.yosupo.jp/submission/424173) |  |
| [min_of_mod_of_linear](https://judge.yosupo.jp/problem/min_of_mod_of_linear) | [AC #424216](https://judge.yosupo.jp/submission/424216) |  |
| [rational_approximation](https://judge.yosupo.jp/problem/rational_approximation) | [AC #424215](https://judge.yosupo.jp/submission/424215) |  |
| [stern_brocot_tree](https://judge.yosupo.jp/problem/stern_brocot_tree) | [AC #424250](https://judge.yosupo.jp/submission/424250) |  |
| [counting_squarefrees](https://judge.yosupo.jp/problem/counting_squarefrees) | [AC #424443](https://judge.yosupo.jp/submission/424443) |  |
| [sum_of_totient_function](https://judge.yosupo.jp/problem/sum_of_totient_function) | [AC #424197](https://judge.yosupo.jp/submission/424197) |  |
| [sum_of_multiplicative_function_large](https://judge.yosupo.jp/problem/sum_of_multiplicative_function_large) | [AC #424457](https://judge.yosupo.jp/submission/424457) |  |
| [bernoulli_number](https://judge.yosupo.jp/problem/bernoulli_number) | [AC #424259](https://judge.yosupo.jp/submission/424259) |  |
| [sqrt_mod](https://judge.yosupo.jp/problem/sqrt_mod) | [AC #424005](https://judge.yosupo.jp/submission/424005) |  |
| [kth_root_mod](https://judge.yosupo.jp/problem/kth_root_mod) | [AC #424382](https://judge.yosupo.jp/submission/424382) |  |
| [kth_root_integer](https://judge.yosupo.jp/problem/kth_root_integer) | [AC #423924](https://judge.yosupo.jp/submission/423924) |  |
| [discrete_logarithm_mod](https://judge.yosupo.jp/problem/discrete_logarithm_mod) | [AC #424171](https://judge.yosupo.jp/submission/424171) |  |
| [tetration_mod](https://judge.yosupo.jp/problem/tetration_mod) | [AC #424355](https://judge.yosupo.jp/submission/424355) |  |
| [gcd_of_gaussian_integers](https://judge.yosupo.jp/problem/gcd_of_gaussian_integers) | [AC #424356](https://judge.yosupo.jp/submission/424356) |  |
| [two_square_sum](https://judge.yosupo.jp/problem/two_square_sum) | [AC #424396](https://judge.yosupo.jp/submission/424396) |  |
| [nim_product_64](https://judge.yosupo.jp/problem/nim_product_64) | [AC #424415](https://judge.yosupo.jp/submission/424415) |  |

## Polynomial（AC 26/26）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [inv_of_formal_power_series](https://judge.yosupo.jp/problem/inv_of_formal_power_series) | [過去AC #423873](https://judge.yosupo.jp/submission/423873) |  |
| [exp_of_formal_power_series](https://judge.yosupo.jp/problem/exp_of_formal_power_series) | [過去AC #423875](https://judge.yosupo.jp/submission/423875) |  |
| [log_of_formal_power_series](https://judge.yosupo.jp/problem/log_of_formal_power_series) | [過去AC #423874](https://judge.yosupo.jp/submission/423874) |  |
| [pow_of_formal_power_series](https://judge.yosupo.jp/problem/pow_of_formal_power_series) | [過去AC #423876](https://judge.yosupo.jp/submission/423876) |  |
| [sqrt_of_formal_power_series](https://judge.yosupo.jp/problem/sqrt_of_formal_power_series) | [過去AC #423877](https://judge.yosupo.jp/submission/423877) |  |
| [composition_of_formal_power_series](https://judge.yosupo.jp/problem/composition_of_formal_power_series) | [AC #424400](https://judge.yosupo.jp/submission/424400) |  |
| [compositional_inverse_of_formal_power_series](https://judge.yosupo.jp/problem/compositional_inverse_of_formal_power_series) | [AC #424408](https://judge.yosupo.jp/submission/424408) |  |
| [inv_of_formal_power_series_sparse](https://judge.yosupo.jp/problem/inv_of_formal_power_series_sparse) | [AC #424239](https://judge.yosupo.jp/submission/424239) |  |
| [exp_of_formal_power_series_sparse](https://judge.yosupo.jp/problem/exp_of_formal_power_series_sparse) | [AC #424249](https://judge.yosupo.jp/submission/424249) |  |
| [log_of_formal_power_series_sparse](https://judge.yosupo.jp/problem/log_of_formal_power_series_sparse) | [AC #424240](https://judge.yosupo.jp/submission/424240) |  |
| [pow_of_formal_power_series_sparse](https://judge.yosupo.jp/problem/pow_of_formal_power_series_sparse) | [AC #424254](https://judge.yosupo.jp/submission/424254) |  |
| [sqrt_of_formal_power_series_sparse](https://judge.yosupo.jp/problem/sqrt_of_formal_power_series_sparse) | [AC #424255](https://judge.yosupo.jp/submission/424255) |  |
| [product_of_polynomial_sequence](https://judge.yosupo.jp/problem/product_of_polynomial_sequence) | [AC #424241](https://judge.yosupo.jp/submission/424241) |  |
| [multipoint_evaluation](https://judge.yosupo.jp/problem/multipoint_evaluation) | [AC #423916](https://judge.yosupo.jp/submission/423916) |  |
| [multipoint_evaluation_on_geometric_sequence](https://judge.yosupo.jp/problem/multipoint_evaluation_on_geometric_sequence) | [AC #424275](https://judge.yosupo.jp/submission/424275) |  |
| [polynomial_interpolation](https://judge.yosupo.jp/problem/polynomial_interpolation) | [AC #423917](https://judge.yosupo.jp/submission/423917) |  |
| [polynomial_interpolation_on_geometric_sequence](https://judge.yosupo.jp/problem/polynomial_interpolation_on_geometric_sequence) | [AC #424280](https://judge.yosupo.jp/submission/424280) |  |
| [polynomial_taylor_shift](https://judge.yosupo.jp/problem/polynomial_taylor_shift) | [AC #424166](https://judge.yosupo.jp/submission/424166) |  |
| [shift_of_sampling_points_of_polynomial](https://judge.yosupo.jp/problem/shift_of_sampling_points_of_polynomial) | [AC #424353](https://judge.yosupo.jp/submission/424353) |  |
| [division_of_polynomials](https://judge.yosupo.jp/problem/division_of_polynomials) | [AC #423915](https://judge.yosupo.jp/submission/423915) |  |
| [inv_of_polynomials](https://judge.yosupo.jp/problem/inv_of_polynomials) | [AC #424425](https://judge.yosupo.jp/submission/424425) |  |
| [factorization_of_polynomials](https://judge.yosupo.jp/problem/factorization_of_polynomials) | [AC #424446](https://judge.yosupo.jp/submission/424446) |  |
| [conversion_from_monomial_basis_to_newton_basis](https://judge.yosupo.jp/problem/conversion_from_monomial_basis_to_newton_basis) | [AC #424407](https://judge.yosupo.jp/submission/424407) |  |
| [polynomial_root_finding](https://judge.yosupo.jp/problem/polynomial_root_finding) | [AC #424388](https://judge.yosupo.jp/submission/424388) |  |
| [composition_of_formal_power_series_large](https://judge.yosupo.jp/problem/composition_of_formal_power_series_large) | [AC #424441](https://judge.yosupo.jp/submission/424441) |  |
| [compositional_inverse_of_formal_power_series_large](https://judge.yosupo.jp/problem/compositional_inverse_of_formal_power_series_large) | [AC #424456](https://judge.yosupo.jp/submission/424456) |  |

## Set Power Series（AC 4/4）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [subset_convolution](https://judge.yosupo.jp/problem/subset_convolution) | [AC #424169](https://judge.yosupo.jp/submission/424169) |  |
| [power_projection_of_set_power_series](https://judge.yosupo.jp/problem/power_projection_of_set_power_series) | [AC #424468](https://judge.yosupo.jp/submission/424468) |  |
| [exp_of_set_power_series](https://judge.yosupo.jp/problem/exp_of_set_power_series) | [AC #424267](https://judge.yosupo.jp/submission/424267) |  |
| [polynomial_composite_set_power_series](https://judge.yosupo.jp/problem/polynomial_composite_set_power_series) | [AC #424464](https://judge.yosupo.jp/submission/424464) |  |

## Enumerative Combinatorics（AC 18/18）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [factorial](https://judge.yosupo.jp/problem/factorial) | [AC #424430](https://judge.yosupo.jp/submission/424430) |  |
| [many_factorials](https://judge.yosupo.jp/problem/many_factorials) | [AC #424433](https://judge.yosupo.jp/submission/424433) |  |
| [montmort_number_mod](https://judge.yosupo.jp/problem/montmort_number_mod) | [AC #424366](https://judge.yosupo.jp/submission/424366) |  |
| [bell_number](https://judge.yosupo.jp/problem/bell_number) | [AC #424236](https://judge.yosupo.jp/submission/424236) |  |
| [binomial_coefficient](https://judge.yosupo.jp/problem/binomial_coefficient) | [AC #424237](https://judge.yosupo.jp/submission/424237) |  |
| [prefix_sum_of_binomial_coefficient](https://judge.yosupo.jp/problem/prefix_sum_of_binomial_coefficient) | [AC #424406](https://judge.yosupo.jp/submission/424406) |  |
| [binomial_coefficient_prime_mod](https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod) | [AC #424238](https://judge.yosupo.jp/submission/424238) |  |
| [q_binomial_coefficient_prime_mod](https://judge.yosupo.jp/problem/q_binomial_coefficient_prime_mod) | [AC #424442](https://judge.yosupo.jp/submission/424442) |  |
| [partition_function](https://judge.yosupo.jp/problem/partition_function) | [AC #424260](https://judge.yosupo.jp/submission/424260) |  |
| [stirling_number_of_the_first_kind](https://judge.yosupo.jp/problem/stirling_number_of_the_first_kind) | [AC #424271](https://judge.yosupo.jp/submission/424271) |  |
| [stirling_number_of_the_first_kind_fixed_k](https://judge.yosupo.jp/problem/stirling_number_of_the_first_kind_fixed_k) | [AC #424272](https://judge.yosupo.jp/submission/424272) |  |
| [stirling_number_of_the_second_kind](https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind) | [AC #424251](https://judge.yosupo.jp/submission/424251) |  |
| [stirling_number_of_the_second_kind_fixed_k](https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind_fixed_k) | [AC #424273](https://judge.yosupo.jp/submission/424273) |  |
| [stirling_number_of_the_first_kind_small_p_large_n](https://judge.yosupo.jp/problem/stirling_number_of_the_first_kind_small_p_large_n) | [AC #424451](https://judge.yosupo.jp/submission/424451) |  |
| [stirling_number_of_the_second_kind_small_p_large_n](https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind_small_p_large_n) | [AC #424453](https://judge.yosupo.jp/submission/424453) |  |
| [sharp_p_subset_sum](https://judge.yosupo.jp/problem/sharp_p_subset_sum) | [AC #424274](https://judge.yosupo.jp/submission/424274) |  |
| [number_of_subsequences](https://judge.yosupo.jp/problem/number_of_subsequences) | [AC #424359](https://judge.yosupo.jp/submission/424359) |  |
| [number_of_increasing_sequences_between_two_sequences](https://judge.yosupo.jp/problem/number_of_increasing_sequences_between_two_sequences) | [AC #424478](https://judge.yosupo.jp/submission/424478) |  |

## Linear Algebra（AC 17/17）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [matrix_product](https://judge.yosupo.jp/problem/matrix_product) | [AC #424198](https://judge.yosupo.jp/submission/424198) |  |
| [matrix_product_mod_2](https://judge.yosupo.jp/problem/matrix_product_mod_2) | [AC #424282](https://judge.yosupo.jp/submission/424282) |  |
| [pow_of_matrix](https://judge.yosupo.jp/problem/pow_of_matrix) | [AC #424199](https://judge.yosupo.jp/submission/424199) |  |
| [matrix_det](https://judge.yosupo.jp/problem/matrix_det) | [AC #424218](https://judge.yosupo.jp/submission/424218) |  |
| [matrix_det_arbitrary_mod](https://judge.yosupo.jp/problem/matrix_det_arbitrary_mod) | [AC #424363](https://judge.yosupo.jp/submission/424363) |  |
| [matrix_det_mod_2](https://judge.yosupo.jp/problem/matrix_det_mod_2) | [AC #424200](https://judge.yosupo.jp/submission/424200) |  |
| [sparse_matrix_det](https://judge.yosupo.jp/problem/sparse_matrix_det) | [AC #424358](https://judge.yosupo.jp/submission/424358) |  |
| [matrix_rank](https://judge.yosupo.jp/problem/matrix_rank) | [AC #424219](https://judge.yosupo.jp/submission/424219) |  |
| [matrix_rank_mod_2](https://judge.yosupo.jp/problem/matrix_rank_mod_2) | [AC #424220](https://judge.yosupo.jp/submission/424220) |  |
| [system_of_linear_equations](https://judge.yosupo.jp/problem/system_of_linear_equations) | [AC #424292](https://judge.yosupo.jp/submission/424292) |  |
| [system_of_linear_equations_mod_2](https://judge.yosupo.jp/problem/system_of_linear_equations_mod_2) | [AC #424294](https://judge.yosupo.jp/submission/424294) |  |
| [inverse_matrix](https://judge.yosupo.jp/problem/inverse_matrix) | [AC #424290](https://judge.yosupo.jp/submission/424290) |  |
| [inverse_matrix_mod_2](https://judge.yosupo.jp/problem/inverse_matrix_mod_2) | [AC #424293](https://judge.yosupo.jp/submission/424293) |  |
| [adjugate_matrix](https://judge.yosupo.jp/problem/adjugate_matrix) | [AC #424381](https://judge.yosupo.jp/submission/424381) |  |
| [characteristic_polynomial](https://judge.yosupo.jp/problem/characteristic_polynomial) | [AC #424371](https://judge.yosupo.jp/submission/424371) |  |
| [hafnian_of_matrix](https://judge.yosupo.jp/problem/hafnian_of_matrix) | [AC #424436](https://judge.yosupo.jp/submission/424436) |  |
| [intersection_of_f2_vector_spaces](https://judge.yosupo.jp/problem/intersection_of_f2_vector_spaces) | [AC #424268](https://judge.yosupo.jp/submission/424268) |  |

## String（AC 11/11）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [zalgorithm](https://judge.yosupo.jp/problem/zalgorithm) | [AC #423930](https://judge.yosupo.jp/submission/423930) |  |
| [enumerate_palindromes](https://judge.yosupo.jp/problem/enumerate_palindromes) | [AC #424175](https://judge.yosupo.jp/submission/424175) |  |
| [suffixarray](https://judge.yosupo.jp/problem/suffixarray) | [AC #423931](https://judge.yosupo.jp/submission/423931) |  |
| [number_of_substrings](https://judge.yosupo.jp/problem/number_of_substrings) | [AC #424177](https://judge.yosupo.jp/submission/424177) |  |
| [runenumerate](https://judge.yosupo.jp/problem/runenumerate) | [AC #423906](https://judge.yosupo.jp/submission/423906) |  |
| [prefix_substring_lcs](https://judge.yosupo.jp/problem/prefix_substring_lcs) | [AC #424444](https://judge.yosupo.jp/submission/424444) |  |
| [lyndon_factorization](https://judge.yosupo.jp/problem/lyndon_factorization) | [AC #424176](https://judge.yosupo.jp/submission/424176) |  |
| [longest_common_substring](https://judge.yosupo.jp/problem/longest_common_substring) | [AC #424178](https://judge.yosupo.jp/submission/424178) |  |
| [eertree](https://judge.yosupo.jp/problem/eertree) | [AC #424201](https://judge.yosupo.jp/submission/424201) |  |
| [palindromes_in_deque](https://judge.yosupo.jp/problem/palindromes_in_deque) | [AC #424454](https://judge.yosupo.jp/submission/424454) |  |
| [wildcard_pattern_matching](https://judge.yosupo.jp/problem/wildcard_pattern_matching) | [AC #424283](https://judge.yosupo.jp/submission/424283) |  |

## Geometry（AC 8/8）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [sort_points_by_argument](https://judge.yosupo.jp/problem/sort_points_by_argument) | [AC #424179](https://judge.yosupo.jp/submission/424179) |  |
| [static_convex_hull](https://judge.yosupo.jp/problem/static_convex_hull) | [AC #424180](https://judge.yosupo.jp/submission/424180) |  |
| [count_points_in_triangle](https://judge.yosupo.jp/problem/count_points_in_triangle) | [AC #424405](https://judge.yosupo.jp/submission/424405) |  |
| [closest_pair](https://judge.yosupo.jp/problem/closest_pair) | [AC #424181](https://judge.yosupo.jp/submission/424181) |  |
| [furthest_pair](https://judge.yosupo.jp/problem/furthest_pair) | [AC #424183](https://judge.yosupo.jp/submission/424183) |  |
| [convex_layers](https://judge.yosupo.jp/problem/convex_layers) | [AC #424384](https://judge.yosupo.jp/submission/424384) |  |
| [manhattanmst](https://judge.yosupo.jp/problem/manhattanmst) | [AC #424202](https://judge.yosupo.jp/submission/424202) |  |
| [euclidean_mst](https://judge.yosupo.jp/problem/euclidean_mst) | [AC #424477](https://judge.yosupo.jp/submission/424477) |  |

## Big Integer（AC 6/6）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [addition_of_big_integers](https://judge.yosupo.jp/problem/addition_of_big_integers) | [AC #424370](https://judge.yosupo.jp/submission/424370) |  |
| [multiplication_of_big_integers](https://judge.yosupo.jp/problem/multiplication_of_big_integers) | [AC #424269](https://judge.yosupo.jp/submission/424269) |  |
| [division_of_big_integers](https://judge.yosupo.jp/problem/division_of_big_integers) | [AC #424472](https://judge.yosupo.jp/submission/424472) |  |
| [addition_of_hex_big_integers](https://judge.yosupo.jp/problem/addition_of_hex_big_integers) | [AC #424296](https://judge.yosupo.jp/submission/424296) |  |
| [multiplication_of_hex_big_integers](https://judge.yosupo.jp/problem/multiplication_of_hex_big_integers) | [AC #424297](https://judge.yosupo.jp/submission/424297) |  |
| [division_of_hex_big_integers](https://judge.yosupo.jp/problem/division_of_hex_big_integers) | [AC #424486](https://judge.yosupo.jp/submission/424486) |  |

## Other（AC 7/7）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [two_sat](https://judge.yosupo.jp/problem/two_sat) | [AC #424207](https://judge.yosupo.jp/submission/424207) |  |
| [longest_increasing_subsequence](https://judge.yosupo.jp/problem/longest_increasing_subsequence) | [AC #424203](https://judge.yosupo.jp/submission/424203) |  |
| [sum_of_exponential_times_polynomial](https://judge.yosupo.jp/problem/sum_of_exponential_times_polynomial) | [AC #424372](https://judge.yosupo.jp/submission/424372) |  |
| [sum_of_exponential_times_polynomial_limit](https://judge.yosupo.jp/problem/sum_of_exponential_times_polynomial_limit) | [AC #424373](https://judge.yosupo.jp/submission/424373) |  |
| [find_linear_recurrence](https://judge.yosupo.jp/problem/find_linear_recurrence) | [過去AC #423898](https://judge.yosupo.jp/submission/423898) |  |
| [kth_term_of_linearly_recurrent_sequence](https://judge.yosupo.jp/problem/kth_term_of_linearly_recurrent_sequence) | [過去AC #423899](https://judge.yosupo.jp/submission/423899) |  |
| [consecutive_terms_of_linear_recurrent_sequence](https://judge.yosupo.jp/problem/consecutive_terms_of_linear_recurrent_sequence) | [AC #424364](https://judge.yosupo.jp/submission/424364) |  |

## カテゴリ未掲載（AC 20/20）

| 問題 | 状態 | 利用候補・補足 |
|---|---|---|
| [aho_corasick](https://judge.yosupo.jp/problem/aho_corasick) | [AC #424261](https://judge.yosupo.jp/submission/424261) |  |
| [all_furthest_neighbors](https://judge.yosupo.jp/problem/all_furthest_neighbors) | [AC #424417](https://judge.yosupo.jp/submission/424417) |  |
| [bipartite_independent_set](https://judge.yosupo.jp/problem/bipartite_independent_set) | [AC #424252](https://judge.yosupo.jp/submission/424252) |  |
| [convolution_F_2_64](https://judge.yosupo.jp/problem/convolution_F_2_64) | [AC #424470](https://judge.yosupo.jp/submission/424470) |  |
| [deque](https://judge.yosupo.jp/problem/deque) | [AC #424253](https://judge.yosupo.jp/submission/424253) |  |
| [dirichlet_convolution_and_prefix_sums](https://judge.yosupo.jp/problem/dirichlet_convolution_and_prefix_sums) | [AC #424402](https://judge.yosupo.jp/submission/424402) |  |
| [dirichlet_inverse_and_prefix_sums](https://judge.yosupo.jp/problem/dirichlet_inverse_and_prefix_sums) | [AC #424426](https://judge.yosupo.jp/submission/424426) |  |
| [discrete_logarithm_fixed_mod](https://judge.yosupo.jp/problem/discrete_logarithm_fixed_mod) | [AC #424397](https://judge.yosupo.jp/submission/424397) |  |
| [incremental_minimum_spanning_forest](https://judge.yosupo.jp/problem/incremental_minimum_spanning_forest) | [AC #424270](https://judge.yosupo.jp/submission/424270) |  |
| [inv_of_formal_power_series_2d](https://judge.yosupo.jp/problem/inv_of_formal_power_series_2d) | [AC #424414](https://judge.yosupo.jp/submission/424414) |  |
| [log_of_set_power_series](https://judge.yosupo.jp/problem/log_of_set_power_series) | [AC #424401](https://judge.yosupo.jp/submission/424401) |  |
| [majority_voting](https://judge.yosupo.jp/problem/majority_voting) | [AC #424362](https://judge.yosupo.jp/submission/424362) |  |
| [minimum_enclosing_circle](https://judge.yosupo.jp/problem/minimum_enclosing_circle) | [AC #424361](https://judge.yosupo.jp/submission/424361) |  |
| [minimum_steiner_tree](https://judge.yosupo.jp/problem/minimum_steiner_tree) | [AC #424006](https://judge.yosupo.jp/submission/424006) |  |
| [permutation_group_order](https://judge.yosupo.jp/problem/permutation_group_order) | [AC #424424](https://judge.yosupo.jp/submission/424424) |  |
| [pfaffian_of_matrix](https://judge.yosupo.jp/problem/pfaffian_of_matrix) | [AC #424404](https://judge.yosupo.jp/submission/424404) |  |
| [prefix_sum_of_polynomial](https://judge.yosupo.jp/problem/prefix_sum_of_polynomial) | [AC #424369](https://judge.yosupo.jp/submission/424369) |  |
| [range_add_range_min](https://judge.yosupo.jp/problem/range_add_range_min) | [AC #424242](https://judge.yosupo.jp/submission/424242) |  |
| [static_range_sum_with_upper_bound](https://judge.yosupo.jp/problem/static_range_sum_with_upper_bound) | [AC #424243](https://judge.yosupo.jp/submission/424243) |  |
| [sum_of_multiplicative_function](https://judge.yosupo.jp/problem/sum_of_multiplicative_function) | [AC #424435](https://judge.yosupo.jp/submission/424435) |  |
