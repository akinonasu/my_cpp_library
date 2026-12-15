# Library Checker の検証

[全問の対応状況と既存ヘッダの候補](coverage.md)

下のソースは検証用プログラムです。既存のヘッダを優先し、標準ライブラリだけで足りる問題は追加の実装を置きません。提出時は必要なローカルヘッダを展開しています。リンク先で提出内容と結果を確認できます。

既存の公開ヘッダを優先して使い、問題固有の入出力処理はこのフォルダに置きます。

手元でのビルド例（リポジトリのルートで実行）:

```sh
g++ -std=c++23 -O2 -I. tests/library_checker/range_kth_smallest.cpp -o check
```

| 問題 | 検証用ソース | Library Checker (C++23) |
|---|---|---|
| [addition_of_big_integers](https://judge.yosupo.jp/problem/addition_of_big_integers) | [addition_of_big_integers.cpp](addition_of_big_integers.cpp) | [AC #424370](https://judge.yosupo.jp/submission/424370) |
| [addition_of_hex_big_integers](https://judge.yosupo.jp/problem/addition_of_hex_big_integers) | [addition_of_hex_big_integers.cpp](addition_of_hex_big_integers.cpp) | [AC #424296](https://judge.yosupo.jp/submission/424296) |
| [adjugate_matrix](https://judge.yosupo.jp/problem/adjugate_matrix) | [adjugate_matrix.cpp](adjugate_matrix.cpp) | [AC #424381](https://judge.yosupo.jp/submission/424381) |
| [aho_corasick](https://judge.yosupo.jp/problem/aho_corasick) | [aho_corasick.cpp](aho_corasick.cpp) | [AC #424261](https://judge.yosupo.jp/submission/424261) |
| [all_furthest_neighbors](https://judge.yosupo.jp/problem/all_furthest_neighbors) | [all_furthest_neighbors.cpp](all_furthest_neighbors.cpp) | [AC #424417](https://judge.yosupo.jp/submission/424417) |
| [aplusb](https://judge.yosupo.jp/problem/aplusb) | [aplusb.cpp](aplusb.cpp) | [AC #424256](https://judge.yosupo.jp/submission/424256) |
| [area_of_union_of_rectangles](https://judge.yosupo.jp/problem/area_of_union_of_rectangles) | [area_of_union_of_rectangles.cpp](area_of_union_of_rectangles.cpp) | [AC #424222](https://judge.yosupo.jp/submission/424222) |
| [assignment](https://judge.yosupo.jp/problem/assignment) | [assignment.cpp](assignment.cpp) | [AC #424191](https://judge.yosupo.jp/submission/424191) |
| [associative_array](https://judge.yosupo.jp/problem/associative_array) | [associative_array.cpp](associative_array.cpp) | [AC #424145](https://judge.yosupo.jp/submission/424145) |
| [bell_number](https://judge.yosupo.jp/problem/bell_number) | [bell_number.cpp](bell_number.cpp) | [AC #424236](https://judge.yosupo.jp/submission/424236) |
| [bernoulli_number](https://judge.yosupo.jp/problem/bernoulli_number) | [bernoulli_number.cpp](bernoulli_number.cpp) | [AC #424259](https://judge.yosupo.jp/submission/424259) |
| [biconnected_components](https://judge.yosupo.jp/problem/biconnected_components) | [biconnected_components.cpp](biconnected_components.cpp) | [AC #424188](https://judge.yosupo.jp/submission/424188) |
| [binomial_coefficient](https://judge.yosupo.jp/problem/binomial_coefficient) | [binomial_coefficient.cpp](binomial_coefficient.cpp) | [AC #424237](https://judge.yosupo.jp/submission/424237) |
| [binomial_coefficient_prime_mod](https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod) | [binomial_coefficient_prime_mod.cpp](binomial_coefficient_prime_mod.cpp) | [AC #424238](https://judge.yosupo.jp/submission/424238) |
| [bipartite_edge_coloring](https://judge.yosupo.jp/problem/bipartite_edge_coloring) | [bipartite_edge_coloring.cpp](bipartite_edge_coloring.cpp) | [AC #424399](https://judge.yosupo.jp/submission/424399) |
| [bipartite_independent_set](https://judge.yosupo.jp/problem/bipartite_independent_set) | [bipartite_independent_set.cpp](bipartite_independent_set.cpp) | [AC #424252](https://judge.yosupo.jp/submission/424252) |
| [bipartitematching](https://judge.yosupo.jp/problem/bipartitematching) | [bipartitematching.cpp](bipartitematching.cpp) | [AC #423932](https://judge.yosupo.jp/submission/423932) |
| [bitwise_and_convolution](https://judge.yosupo.jp/problem/bitwise_and_convolution) | [bitwise_and_convolution.cpp](bitwise_and_convolution.cpp) | [AC #424168](https://judge.yosupo.jp/submission/424168) |
| [bitwise_xor_convolution](https://judge.yosupo.jp/problem/bitwise_xor_convolution) | [bitwise_xor_convolution.cpp](bitwise_xor_convolution.cpp) | [AC #424149](https://judge.yosupo.jp/submission/424149) |
| [cartesian_tree](https://judge.yosupo.jp/problem/cartesian_tree) | [cartesian_tree.cpp](cartesian_tree.cpp) | [AC #424193](https://judge.yosupo.jp/submission/424193) |
| [characteristic_polynomial](https://judge.yosupo.jp/problem/characteristic_polynomial) | [characteristic_polynomial.cpp](characteristic_polynomial.cpp) | [AC #424371](https://judge.yosupo.jp/submission/424371) |
| [chordal_graph_recognition](https://judge.yosupo.jp/problem/chordal_graph_recognition) | [chordal_graph_recognition.cpp](chordal_graph_recognition.cpp) | [AC #424368](https://judge.yosupo.jp/submission/424368) |
| [chromatic_number](https://judge.yosupo.jp/problem/chromatic_number) | [chromatic_number.cpp](chromatic_number.cpp) | [AC #424418](https://judge.yosupo.jp/submission/424418) |
| [chromatic_polynomial](https://judge.yosupo.jp/problem/chromatic_polynomial) | [chromatic_polynomial.cpp](chromatic_polynomial.cpp) | [AC #424434](https://judge.yosupo.jp/submission/424434) |
| [closest_pair](https://judge.yosupo.jp/problem/closest_pair) | [closest_pair.cpp](closest_pair.cpp) | [AC #424181](https://judge.yosupo.jp/submission/424181) |
| [common_interval_decomposition_tree](https://judge.yosupo.jp/problem/common_interval_decomposition_tree) | [common_interval_decomposition_tree.cpp](common_interval_decomposition_tree.cpp) | [AC #424465](https://judge.yosupo.jp/submission/424465) |
| [composition_of_formal_power_series](https://judge.yosupo.jp/problem/composition_of_formal_power_series) | [composition_of_formal_power_series.cpp](composition_of_formal_power_series.cpp) | [AC #424400](https://judge.yosupo.jp/submission/424400) |
| [composition_of_formal_power_series_large](https://judge.yosupo.jp/problem/composition_of_formal_power_series_large) | [composition_of_formal_power_series_large.cpp](composition_of_formal_power_series_large.cpp) | [AC #424441](https://judge.yosupo.jp/submission/424441) |
| [compositional_inverse_of_formal_power_series](https://judge.yosupo.jp/problem/compositional_inverse_of_formal_power_series) | [compositional_inverse_of_formal_power_series.cpp](compositional_inverse_of_formal_power_series.cpp) | [AC #424408](https://judge.yosupo.jp/submission/424408) |
| [compositional_inverse_of_formal_power_series_large](https://judge.yosupo.jp/problem/compositional_inverse_of_formal_power_series_large) | [compositional_inverse_of_formal_power_series_large.cpp](compositional_inverse_of_formal_power_series_large.cpp) | [AC #424456](https://judge.yosupo.jp/submission/424456) |
| [connected_components_of_complement_graph](https://judge.yosupo.jp/problem/connected_components_of_complement_graph) | [connected_components_of_complement_graph.cpp](connected_components_of_complement_graph.cpp) | [AC #424264](https://judge.yosupo.jp/submission/424264) |
| [consecutive_terms_of_linear_recurrent_sequence](https://judge.yosupo.jp/problem/consecutive_terms_of_linear_recurrent_sequence) | [consecutive_terms_of_linear_recurrent_sequence.cpp](consecutive_terms_of_linear_recurrent_sequence.cpp) | [AC #424364](https://judge.yosupo.jp/submission/424364) |
| [conversion_from_monomial_basis_to_newton_basis](https://judge.yosupo.jp/problem/conversion_from_monomial_basis_to_newton_basis) | [conversion_from_monomial_basis_to_newton_basis.cpp](conversion_from_monomial_basis_to_newton_basis.cpp) | [AC #424407](https://judge.yosupo.jp/submission/424407) |
| [convex_layers](https://judge.yosupo.jp/problem/convex_layers) | [convex_layers.cpp](convex_layers.cpp) | [AC #424384](https://judge.yosupo.jp/submission/424384) |
| [convolution_F_2_64](https://judge.yosupo.jp/problem/convolution_F_2_64) | [convolution_F_2_64.cpp](convolution_F_2_64.cpp) | [AC #424470](https://judge.yosupo.jp/submission/424470) |
| [convolution_mod](https://judge.yosupo.jp/problem/convolution_mod) | [convolution_mod.cpp](convolution_mod.cpp) | [AC #424161](https://judge.yosupo.jp/submission/424161) |
| [convolution_mod_1000000007](https://judge.yosupo.jp/problem/convolution_mod_1000000007) | [convolution_mod_1000000007.cpp](convolution_mod_1000000007.cpp) | [AC #423908](https://judge.yosupo.jp/submission/423908) |
| [convolution_mod_2_64](https://judge.yosupo.jp/problem/convolution_mod_2_64) | [convolution_mod_2_64.cpp](convolution_mod_2_64.cpp) | [AC #424295](https://judge.yosupo.jp/submission/424295) |
| [convolution_mod_large](https://judge.yosupo.jp/problem/convolution_mod_large) | [convolution_mod_large.cpp](convolution_mod_large.cpp) | [AC #424481](https://judge.yosupo.jp/submission/424481) |
| [count_points_in_triangle](https://judge.yosupo.jp/problem/count_points_in_triangle) | [count_points_in_triangle.cpp](count_points_in_triangle.cpp) | [AC #424405](https://judge.yosupo.jp/submission/424405) |
| [counting_c4](https://judge.yosupo.jp/problem/counting_c4) | [counting_c4.cpp](counting_c4.cpp) | [AC #424299](https://judge.yosupo.jp/submission/424299) |
| [counting_eulerian_circuits](https://judge.yosupo.jp/problem/counting_eulerian_circuits) | [counting_eulerian_circuits.cpp](counting_eulerian_circuits.cpp) | [AC #424265](https://judge.yosupo.jp/submission/424265) |
| [counting_primes](https://judge.yosupo.jp/problem/counting_primes) | [counting_primes.cpp](counting_primes.cpp) | [AC #424170](https://judge.yosupo.jp/submission/424170) |
| [counting_spanning_tree_directed](https://judge.yosupo.jp/problem/counting_spanning_tree_directed) | [counting_spanning_tree_directed.cpp](counting_spanning_tree_directed.cpp) | [AC #424233](https://judge.yosupo.jp/submission/424233) |
| [counting_spanning_tree_undirected](https://judge.yosupo.jp/problem/counting_spanning_tree_undirected) | [counting_spanning_tree_undirected.cpp](counting_spanning_tree_undirected.cpp) | [AC #424232](https://judge.yosupo.jp/submission/424232) |
| [counting_squarefrees](https://judge.yosupo.jp/problem/counting_squarefrees) | [counting_squarefrees.cpp](counting_squarefrees.cpp) | [AC #424443](https://judge.yosupo.jp/submission/424443) |
| [cycle_detection](https://judge.yosupo.jp/problem/cycle_detection) | [cycle_detection.cpp](cycle_detection.cpp) | [AC #424150](https://judge.yosupo.jp/submission/424150) |
| [cycle_detection_undirected](https://judge.yosupo.jp/problem/cycle_detection_undirected) | [cycle_detection_undirected.cpp](cycle_detection_undirected.cpp) | [AC #424151](https://judge.yosupo.jp/submission/424151) |
| [deque](https://judge.yosupo.jp/problem/deque) | [deque.cpp](deque.cpp) | [AC #424253](https://judge.yosupo.jp/submission/424253) |
| [deque_operate_all_composite](https://judge.yosupo.jp/problem/deque_operate_all_composite) | [deque_operate_all_composite.cpp](deque_operate_all_composite.cpp) | [AC #424004](https://judge.yosupo.jp/submission/424004) |
| [directedmst](https://judge.yosupo.jp/problem/directedmst) | [directedmst.cpp](directedmst.cpp) | [AC #424289](https://judge.yosupo.jp/submission/424289) |
| [dirichlet_convolution_and_prefix_sums](https://judge.yosupo.jp/problem/dirichlet_convolution_and_prefix_sums) | [dirichlet_convolution_and_prefix_sums.cpp](dirichlet_convolution_and_prefix_sums.cpp) | [AC #424402](https://judge.yosupo.jp/submission/424402) |
| [dirichlet_inverse_and_prefix_sums](https://judge.yosupo.jp/problem/dirichlet_inverse_and_prefix_sums) | [dirichlet_inverse_and_prefix_sums.cpp](dirichlet_inverse_and_prefix_sums.cpp) | [AC #424426](https://judge.yosupo.jp/submission/424426) |
| [discrete_logarithm_fixed_mod](https://judge.yosupo.jp/problem/discrete_logarithm_fixed_mod) | [discrete_logarithm_fixed_mod.cpp](discrete_logarithm_fixed_mod.cpp) | [AC #424397](https://judge.yosupo.jp/submission/424397) |
| [discrete_logarithm_mod](https://judge.yosupo.jp/problem/discrete_logarithm_mod) | [discrete_logarithm_mod.cpp](discrete_logarithm_mod.cpp) | [AC #424171](https://judge.yosupo.jp/submission/424171) |
| [division_of_big_integers](https://judge.yosupo.jp/problem/division_of_big_integers) | [division_of_big_integers.cpp](division_of_big_integers.cpp) | [AC #424472](https://judge.yosupo.jp/submission/424472) |
| [division_of_hex_big_integers](https://judge.yosupo.jp/problem/division_of_hex_big_integers) | [division_of_hex_big_integers.cpp](division_of_hex_big_integers.cpp) | [AC #424486](https://judge.yosupo.jp/submission/424486) |
| [division_of_polynomials](https://judge.yosupo.jp/problem/division_of_polynomials) | [division_of_polynomials.cpp](division_of_polynomials.cpp) | [AC #423915](https://judge.yosupo.jp/submission/423915) |
| [dominatortree](https://judge.yosupo.jp/problem/dominatortree) | [dominatortree.cpp](dominatortree.cpp) | [AC #424209](https://judge.yosupo.jp/submission/424209) |
| [double_ended_priority_queue](https://judge.yosupo.jp/problem/double_ended_priority_queue) | [double_ended_priority_queue.cpp](double_ended_priority_queue.cpp) | [AC #424204](https://judge.yosupo.jp/submission/424204) |
| [dynamic_graph_vertex_add_component_sum](https://judge.yosupo.jp/problem/dynamic_graph_vertex_add_component_sum) | [dynamic_graph_vertex_add_component_sum.cpp](dynamic_graph_vertex_add_component_sum.cpp) | [AC #423910](https://judge.yosupo.jp/submission/423910) |
| [dynamic_point_set_rectangle_affine_rectangle_sum](https://judge.yosupo.jp/problem/dynamic_point_set_rectangle_affine_rectangle_sum) | [dynamic_point_set_rectangle_affine_rectangle_sum.cpp](dynamic_point_set_rectangle_affine_rectangle_sum.cpp) | [AC #424479](https://judge.yosupo.jp/submission/424479) |
| [dynamic_sequence_range_affine_range_sum](https://judge.yosupo.jp/problem/dynamic_sequence_range_affine_range_sum) | [dynamic_sequence_range_affine_range_sum.cpp](dynamic_sequence_range_affine_range_sum.cpp) | [AC #424230](https://judge.yosupo.jp/submission/424230) |
| [dynamic_tree_subtree_add_subtree_sum](https://judge.yosupo.jp/problem/dynamic_tree_subtree_add_subtree_sum) | [dynamic_tree_subtree_add_subtree_sum.cpp](dynamic_tree_subtree_add_subtree_sum.cpp) | [AC #424462](https://judge.yosupo.jp/submission/424462) |
| [dynamic_tree_vertex_add_path_sum](https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_path_sum) | [dynamic_tree_vertex_add_path_sum.cpp](dynamic_tree_vertex_add_path_sum.cpp) | [AC #423909](https://judge.yosupo.jp/submission/423909) |
| [dynamic_tree_vertex_add_subtree_sum](https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_subtree_sum) | [dynamic_tree_vertex_add_subtree_sum.cpp](dynamic_tree_vertex_add_subtree_sum.cpp) | [AC #424263](https://judge.yosupo.jp/submission/424263) |
| [dynamic_tree_vertex_set_path_composite](https://judge.yosupo.jp/problem/dynamic_tree_vertex_set_path_composite) | [dynamic_tree_vertex_set_path_composite.cpp](dynamic_tree_vertex_set_path_composite.cpp) | [AC #423911](https://judge.yosupo.jp/submission/423911) |
| [eertree](https://judge.yosupo.jp/problem/eertree) | [eertree.cpp](eertree.cpp) | [AC #424201](https://judge.yosupo.jp/submission/424201) |
| [enumerate_cliques](https://judge.yosupo.jp/problem/enumerate_cliques) | [enumerate_cliques.cpp](enumerate_cliques.cpp) | [AC #424367](https://judge.yosupo.jp/submission/424367) |
| [enumerate_palindromes](https://judge.yosupo.jp/problem/enumerate_palindromes) | [enumerate_palindromes.cpp](enumerate_palindromes.cpp) | [AC #424175](https://judge.yosupo.jp/submission/424175) |
| [enumerate_primes](https://judge.yosupo.jp/problem/enumerate_primes) | [enumerate_primes.cpp](enumerate_primes.cpp) | [AC #424214](https://judge.yosupo.jp/submission/424214) |
| [enumerate_quotients](https://judge.yosupo.jp/problem/enumerate_quotients) | [enumerate_quotients.cpp](enumerate_quotients.cpp) | [AC #424195](https://judge.yosupo.jp/submission/424195) |
| [enumerate_triangles](https://judge.yosupo.jp/problem/enumerate_triangles) | [enumerate_triangles.cpp](enumerate_triangles.cpp) | [AC #424298](https://judge.yosupo.jp/submission/424298) |
| [euclidean_mst](https://judge.yosupo.jp/problem/euclidean_mst) | [euclidean_mst.cpp](euclidean_mst.cpp) | [AC #424477](https://judge.yosupo.jp/submission/424477) |
| [eulerian_trail_directed](https://judge.yosupo.jp/problem/eulerian_trail_directed) | [eulerian_trail_directed.cpp](eulerian_trail_directed.cpp) | [AC #424152](https://judge.yosupo.jp/submission/424152) |
| [eulerian_trail_undirected](https://judge.yosupo.jp/problem/eulerian_trail_undirected) | [eulerian_trail_undirected.cpp](eulerian_trail_undirected.cpp) | [AC #424153](https://judge.yosupo.jp/submission/424153) |
| [exp_of_formal_power_series_sparse](https://judge.yosupo.jp/problem/exp_of_formal_power_series_sparse) | [exp_of_formal_power_series_sparse.cpp](exp_of_formal_power_series_sparse.cpp) | [AC #424249](https://judge.yosupo.jp/submission/424249) |
| [exp_of_set_power_series](https://judge.yosupo.jp/problem/exp_of_set_power_series) | [exp_of_set_power_series.cpp](exp_of_set_power_series.cpp) | [AC #424267](https://judge.yosupo.jp/submission/424267) |
| [factorial](https://judge.yosupo.jp/problem/factorial) | [factorial.cpp](factorial.cpp) | [AC #424430](https://judge.yosupo.jp/submission/424430) |
| [factorization_of_polynomials](https://judge.yosupo.jp/problem/factorization_of_polynomials) | [factorization_of_polynomials.cpp](factorization_of_polynomials.cpp) | [AC #424446](https://judge.yosupo.jp/submission/424446) |
| [factorize](https://judge.yosupo.jp/problem/factorize) | [factorize.cpp](factorize.cpp) | [AC #423925](https://judge.yosupo.jp/submission/423925) |
| [frequency_table_of_tree_distance](https://judge.yosupo.jp/problem/frequency_table_of_tree_distance) | [frequency_table_of_tree_distance.cpp](frequency_table_of_tree_distance.cpp) | [AC #424352](https://judge.yosupo.jp/submission/424352) |
| [furthest_pair](https://judge.yosupo.jp/problem/furthest_pair) | [furthest_pair.cpp](furthest_pair.cpp) | [AC #424183](https://judge.yosupo.jp/submission/424183) |
| [gcd_convolution](https://judge.yosupo.jp/problem/gcd_convolution) | [gcd_convolution.cpp](gcd_convolution.cpp) | [AC #424147](https://judge.yosupo.jp/submission/424147) |
| [gcd_of_gaussian_integers](https://judge.yosupo.jp/problem/gcd_of_gaussian_integers) | [gcd_of_gaussian_integers.cpp](gcd_of_gaussian_integers.cpp) | [AC #424356](https://judge.yosupo.jp/submission/424356) |
| [general_matching](https://judge.yosupo.jp/problem/general_matching) | [general_matching.cpp](general_matching.cpp) | [AC #424189](https://judge.yosupo.jp/submission/424189) |
| [general_weighted_matching](https://judge.yosupo.jp/problem/general_weighted_matching) | [general_weighted_matching.cpp](general_weighted_matching.cpp) | [AC #424476](https://judge.yosupo.jp/submission/424476) |
| [global_minimum_cut_of_dynamic_star_augmented_graph](https://judge.yosupo.jp/problem/global_minimum_cut_of_dynamic_star_augmented_graph) | [global_minimum_cut_of_dynamic_star_augmented_graph.cpp](global_minimum_cut_of_dynamic_star_augmented_graph.cpp) | [AC #424480](https://judge.yosupo.jp/submission/424480) |
| [hafnian_of_matrix](https://judge.yosupo.jp/problem/hafnian_of_matrix) | [hafnian_of_matrix.cpp](hafnian_of_matrix.cpp) | [AC #424436](https://judge.yosupo.jp/submission/424436) |
| [incremental_minimum_spanning_forest](https://judge.yosupo.jp/problem/incremental_minimum_spanning_forest) | [incremental_minimum_spanning_forest.cpp](incremental_minimum_spanning_forest.cpp) | [AC #424270](https://judge.yosupo.jp/submission/424270) |
| [incremental_scc](https://judge.yosupo.jp/problem/incremental_scc) | [incremental_scc.cpp](incremental_scc.cpp) | [AC #424423](https://judge.yosupo.jp/submission/424423) |
| [intersection_of_f2_vector_spaces](https://judge.yosupo.jp/problem/intersection_of_f2_vector_spaces) | [intersection_of_f2_vector_spaces.cpp](intersection_of_f2_vector_spaces.cpp) | [AC #424268](https://judge.yosupo.jp/submission/424268) |
| [inv_of_formal_power_series_2d](https://judge.yosupo.jp/problem/inv_of_formal_power_series_2d) | [inv_of_formal_power_series_2d.cpp](inv_of_formal_power_series_2d.cpp) | [AC #424414](https://judge.yosupo.jp/submission/424414) |
| [inv_of_formal_power_series_sparse](https://judge.yosupo.jp/problem/inv_of_formal_power_series_sparse) | [inv_of_formal_power_series_sparse.cpp](inv_of_formal_power_series_sparse.cpp) | [AC #424239](https://judge.yosupo.jp/submission/424239) |
| [inv_of_polynomials](https://judge.yosupo.jp/problem/inv_of_polynomials) | [inv_of_polynomials.cpp](inv_of_polynomials.cpp) | [AC #424425](https://judge.yosupo.jp/submission/424425) |
| [inverse_matrix](https://judge.yosupo.jp/problem/inverse_matrix) | [inverse_matrix.cpp](inverse_matrix.cpp) | [AC #424290](https://judge.yosupo.jp/submission/424290) |
| [inverse_matrix_mod_2](https://judge.yosupo.jp/problem/inverse_matrix_mod_2) | [inverse_matrix_mod_2.cpp](inverse_matrix_mod_2.cpp) | [AC #424293](https://judge.yosupo.jp/submission/424293) |
| [jump_on_tree](https://judge.yosupo.jp/problem/jump_on_tree) | [jump_on_tree.cpp](jump_on_tree.cpp) | [AC #424192](https://judge.yosupo.jp/submission/424192) |
| [k_shortest_walk](https://judge.yosupo.jp/problem/k_shortest_walk) | [k_shortest_walk.cpp](k_shortest_walk.cpp) | [AC #423999](https://judge.yosupo.jp/submission/423999) |
| [kth_root_integer](https://judge.yosupo.jp/problem/kth_root_integer) | [kth_root_integer.cpp](kth_root_integer.cpp) | [AC #423924](https://judge.yosupo.jp/submission/423924) |
| [kth_root_mod](https://judge.yosupo.jp/problem/kth_root_mod) | [kth_root_mod.cpp](kth_root_mod.cpp) | [AC #424382](https://judge.yosupo.jp/submission/424382) |
| [lca](https://judge.yosupo.jp/problem/lca) | [lca.cpp](lca.cpp) | [AC #424162](https://judge.yosupo.jp/submission/424162) |
| [lcm_convolution](https://judge.yosupo.jp/problem/lcm_convolution) | [lcm_convolution.cpp](lcm_convolution.cpp) | [AC #424148](https://judge.yosupo.jp/submission/424148) |
| [line_add_get_min](https://judge.yosupo.jp/problem/line_add_get_min) | [line_add_get_min.cpp](line_add_get_min.cpp) | [AC #424186](https://judge.yosupo.jp/submission/424186) |
| [log_of_formal_power_series_sparse](https://judge.yosupo.jp/problem/log_of_formal_power_series_sparse) | [log_of_formal_power_series_sparse.cpp](log_of_formal_power_series_sparse.cpp) | [AC #424240](https://judge.yosupo.jp/submission/424240) |
| [log_of_set_power_series](https://judge.yosupo.jp/problem/log_of_set_power_series) | [log_of_set_power_series.cpp](log_of_set_power_series.cpp) | [AC #424401](https://judge.yosupo.jp/submission/424401) |
| [longest_common_substring](https://judge.yosupo.jp/problem/longest_common_substring) | [longest_common_substring.cpp](longest_common_substring.cpp) | [AC #424178](https://judge.yosupo.jp/submission/424178) |
| [longest_increasing_subsequence](https://judge.yosupo.jp/problem/longest_increasing_subsequence) | [longest_increasing_subsequence.cpp](longest_increasing_subsequence.cpp) | [AC #424203](https://judge.yosupo.jp/submission/424203) |
| [lyndon_factorization](https://judge.yosupo.jp/problem/lyndon_factorization) | [lyndon_factorization.cpp](lyndon_factorization.cpp) | [AC #424176](https://judge.yosupo.jp/submission/424176) |
| [majority_voting](https://judge.yosupo.jp/problem/majority_voting) | [majority_voting.cpp](majority_voting.cpp) | [AC #424362](https://judge.yosupo.jp/submission/424362) |
| [manhattanmst](https://judge.yosupo.jp/problem/manhattanmst) | [manhattanmst.cpp](manhattanmst.cpp) | [AC #424202](https://judge.yosupo.jp/submission/424202) |
| [many_aplusb](https://judge.yosupo.jp/problem/many_aplusb) | [many_aplusb.cpp](many_aplusb.cpp) | [AC #424257](https://judge.yosupo.jp/submission/424257) |
| [many_aplusb_128bit](https://judge.yosupo.jp/problem/many_aplusb_128bit) | [many_aplusb_128bit.cpp](many_aplusb_128bit.cpp) | [AC #424258](https://judge.yosupo.jp/submission/424258) |
| [many_factorials](https://judge.yosupo.jp/problem/many_factorials) | [many_factorials.cpp](many_factorials.cpp) | [AC #424433](https://judge.yosupo.jp/submission/424433) |
| [matrix_det](https://judge.yosupo.jp/problem/matrix_det) | [matrix_det.cpp](matrix_det.cpp) | [AC #424218](https://judge.yosupo.jp/submission/424218) |
| [matrix_det_arbitrary_mod](https://judge.yosupo.jp/problem/matrix_det_arbitrary_mod) | [matrix_det_arbitrary_mod.cpp](matrix_det_arbitrary_mod.cpp) | [AC #424363](https://judge.yosupo.jp/submission/424363) |
| [matrix_det_mod_2](https://judge.yosupo.jp/problem/matrix_det_mod_2) | [matrix_det_mod_2.cpp](matrix_det_mod_2.cpp) | [AC #424200](https://judge.yosupo.jp/submission/424200) |
| [matrix_product](https://judge.yosupo.jp/problem/matrix_product) | [matrix_product.cpp](matrix_product.cpp) | [AC #424198](https://judge.yosupo.jp/submission/424198) |
| [matrix_product_mod_2](https://judge.yosupo.jp/problem/matrix_product_mod_2) | [matrix_product_mod_2.cpp](matrix_product_mod_2.cpp) | [AC #424282](https://judge.yosupo.jp/submission/424282) |
| [matrix_rank](https://judge.yosupo.jp/problem/matrix_rank) | [matrix_rank.cpp](matrix_rank.cpp) | [AC #424219](https://judge.yosupo.jp/submission/424219) |
| [matrix_rank_mod_2](https://judge.yosupo.jp/problem/matrix_rank_mod_2) | [matrix_rank_mod_2.cpp](matrix_rank_mod_2.cpp) | [AC #424220](https://judge.yosupo.jp/submission/424220) |
| [maximum_independent_set](https://judge.yosupo.jp/problem/maximum_independent_set) | [maximum_independent_set.cpp](maximum_independent_set.cpp) | [AC #424208](https://judge.yosupo.jp/submission/424208) |
| [min_cost_b_flow](https://judge.yosupo.jp/problem/min_cost_b_flow) | [min_cost_b_flow.cpp](min_cost_b_flow.cpp) | [AC #424461](https://judge.yosupo.jp/submission/424461) |
| [min_of_mod_of_linear](https://judge.yosupo.jp/problem/min_of_mod_of_linear) | [min_of_mod_of_linear.cpp](min_of_mod_of_linear.cpp) | [AC #424216](https://judge.yosupo.jp/submission/424216) |
| [min_plus_convolution_concave_arbitrary](https://judge.yosupo.jp/problem/min_plus_convolution_concave_arbitrary) | [min_plus_convolution_concave_arbitrary.cpp](min_plus_convolution_concave_arbitrary.cpp) | [AC #423914](https://judge.yosupo.jp/submission/423914) |
| [min_plus_convolution_convex_arbitrary](https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary) | [min_plus_convolution_convex_arbitrary.cpp](min_plus_convolution_convex_arbitrary.cpp) | [AC #423912](https://judge.yosupo.jp/submission/423912) |
| [min_plus_convolution_convex_convex](https://judge.yosupo.jp/problem/min_plus_convolution_convex_convex) | [min_plus_convolution_convex_convex.cpp](min_plus_convolution_convex_convex.cpp) | [AC #423913](https://judge.yosupo.jp/submission/423913) |
| [minimum_diameter_spanning_tree](https://judge.yosupo.jp/problem/minimum_diameter_spanning_tree) | [minimum_diameter_spanning_tree.cpp](minimum_diameter_spanning_tree.cpp) | [AC #424437](https://judge.yosupo.jp/submission/424437) |
| [minimum_enclosing_circle](https://judge.yosupo.jp/problem/minimum_enclosing_circle) | [minimum_enclosing_circle.cpp](minimum_enclosing_circle.cpp) | [AC #424361](https://judge.yosupo.jp/submission/424361) |
| [minimum_spanning_tree](https://judge.yosupo.jp/problem/minimum_spanning_tree) | [minimum_spanning_tree.cpp](minimum_spanning_tree.cpp) | [AC #424163](https://judge.yosupo.jp/submission/424163) |
| [minimum_steiner_tree](https://judge.yosupo.jp/problem/minimum_steiner_tree) | [minimum_steiner_tree.cpp](minimum_steiner_tree.cpp) | [AC #424006](https://judge.yosupo.jp/submission/424006) |
| [montmort_number_mod](https://judge.yosupo.jp/problem/montmort_number_mod) | [montmort_number_mod.cpp](montmort_number_mod.cpp) | [AC #424366](https://judge.yosupo.jp/submission/424366) |
| [mul_mod2n_convolution](https://judge.yosupo.jp/problem/mul_mod2n_convolution) | [mul_mod2n_convolution.cpp](mul_mod2n_convolution.cpp) | [AC #424445](https://judge.yosupo.jp/submission/424445) |
| [mul_modp_convolution](https://judge.yosupo.jp/problem/mul_modp_convolution) | [mul_modp_convolution.cpp](mul_modp_convolution.cpp) | [AC #424266](https://judge.yosupo.jp/submission/424266) |
| [multiplication_of_big_integers](https://judge.yosupo.jp/problem/multiplication_of_big_integers) | [multiplication_of_big_integers.cpp](multiplication_of_big_integers.cpp) | [AC #424269](https://judge.yosupo.jp/submission/424269) |
| [multiplication_of_hex_big_integers](https://judge.yosupo.jp/problem/multiplication_of_hex_big_integers) | [multiplication_of_hex_big_integers.cpp](multiplication_of_hex_big_integers.cpp) | [AC #424297](https://judge.yosupo.jp/submission/424297) |
| [multipoint_evaluation](https://judge.yosupo.jp/problem/multipoint_evaluation) | [multipoint_evaluation.cpp](multipoint_evaluation.cpp) | [AC #423916](https://judge.yosupo.jp/submission/423916) |
| [multipoint_evaluation_on_geometric_sequence](https://judge.yosupo.jp/problem/multipoint_evaluation_on_geometric_sequence) | [multipoint_evaluation_on_geometric_sequence.cpp](multipoint_evaluation_on_geometric_sequence.cpp) | [AC #424275](https://judge.yosupo.jp/submission/424275) |
| [multivariate_convolution](https://judge.yosupo.jp/problem/multivariate_convolution) | [multivariate_convolution.cpp](multivariate_convolution.cpp) | [AC #424413](https://judge.yosupo.jp/submission/424413) |
| [multivariate_convolution_cyclic](https://judge.yosupo.jp/problem/multivariate_convolution_cyclic) | [multivariate_convolution_cyclic.cpp](multivariate_convolution_cyclic.cpp) | [AC #424463](https://judge.yosupo.jp/submission/424463) |
| [nim_product_64](https://judge.yosupo.jp/problem/nim_product_64) | [nim_product_64.cpp](nim_product_64.cpp) | [AC #424415](https://judge.yosupo.jp/submission/424415) |
| [number_of_increasing_sequences_between_two_sequences](https://judge.yosupo.jp/problem/number_of_increasing_sequences_between_two_sequences) | [number_of_increasing_sequences_between_two_sequences.cpp](number_of_increasing_sequences_between_two_sequences.cpp) | [AC #424478](https://judge.yosupo.jp/submission/424478) |
| [number_of_subsequences](https://judge.yosupo.jp/problem/number_of_subsequences) | [number_of_subsequences.cpp](number_of_subsequences.cpp) | [AC #424359](https://judge.yosupo.jp/submission/424359) |
| [number_of_substrings](https://judge.yosupo.jp/problem/number_of_substrings) | [number_of_substrings.cpp](number_of_substrings.cpp) | [AC #424177](https://judge.yosupo.jp/submission/424177) |
| [ordered_set](https://judge.yosupo.jp/problem/ordered_set) | [ordered_set.cpp](ordered_set.cpp) | [AC #424157](https://judge.yosupo.jp/submission/424157) |
| [palindromes_in_deque](https://judge.yosupo.jp/problem/palindromes_in_deque) | [palindromes_in_deque.cpp](palindromes_in_deque.cpp) | [AC #424454](https://judge.yosupo.jp/submission/424454) |
| [partition_function](https://judge.yosupo.jp/problem/partition_function) | [partition_function.cpp](partition_function.cpp) | [AC #424260](https://judge.yosupo.jp/submission/424260) |
| [permutation_group_order](https://judge.yosupo.jp/problem/permutation_group_order) | [permutation_group_order.cpp](permutation_group_order.cpp) | [AC #424424](https://judge.yosupo.jp/submission/424424) |
| [persistent_queue](https://judge.yosupo.jp/problem/persistent_queue) | [persistent_queue.cpp](persistent_queue.cpp) | [AC #424247](https://judge.yosupo.jp/submission/424247) |
| [persistent_range_affine_range_sum](https://judge.yosupo.jp/problem/persistent_range_affine_range_sum) | [persistent_range_affine_range_sum.cpp](persistent_range_affine_range_sum.cpp) | [AC #424354](https://judge.yosupo.jp/submission/424354) |
| [persistent_unionfind](https://judge.yosupo.jp/problem/persistent_unionfind) | [persistent_unionfind.cpp](persistent_unionfind.cpp) | [AC #423905](https://judge.yosupo.jp/submission/423905) |
| [pfaffian_of_matrix](https://judge.yosupo.jp/problem/pfaffian_of_matrix) | [pfaffian_of_matrix.cpp](pfaffian_of_matrix.cpp) | [AC #424404](https://judge.yosupo.jp/submission/424404) |
| [point_add_range_sum](https://judge.yosupo.jp/problem/point_add_range_sum) | [point_add_range_sum.cpp](point_add_range_sum.cpp) | [AC #423926](https://judge.yosupo.jp/submission/423926) |
| [point_add_rectangle_sum](https://judge.yosupo.jp/problem/point_add_rectangle_sum) | [point_add_rectangle_sum.cpp](point_add_rectangle_sum.cpp) | [AC #424223](https://judge.yosupo.jp/submission/424223) |
| [point_set_range_composite](https://judge.yosupo.jp/problem/point_set_range_composite) | [point_set_range_composite.cpp](point_set_range_composite.cpp) | [AC #423927](https://judge.yosupo.jp/submission/423927) |
| [point_set_range_composite_large_array](https://judge.yosupo.jp/problem/point_set_range_composite_large_array) | [point_set_range_composite_large_array.cpp](point_set_range_composite_large_array.cpp) | [AC #424225](https://judge.yosupo.jp/submission/424225) |
| [point_set_range_frequency](https://judge.yosupo.jp/problem/point_set_range_frequency) | [point_set_range_frequency.cpp](point_set_range_frequency.cpp) | [AC #424231](https://judge.yosupo.jp/submission/424231) |
| [point_set_range_sort_range_composite](https://judge.yosupo.jp/problem/point_set_range_sort_range_composite) | [point_set_range_sort_range_composite.cpp](point_set_range_sort_range_composite.cpp) | [AC #424460](https://judge.yosupo.jp/submission/424460) |
| [point_set_tree_path_composite_sum](https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum) | [point_set_tree_path_composite_sum.cpp](point_set_tree_path_composite_sum.cpp) | [AC #424469](https://judge.yosupo.jp/submission/424469) |
| [point_set_tree_path_composite_sum_fixed_root](https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum_fixed_root) | [point_set_tree_path_composite_sum_fixed_root.cpp](point_set_tree_path_composite_sum_fixed_root.cpp) | [AC #424386](https://judge.yosupo.jp/submission/424386) |
| [polynomial_composite_set_power_series](https://judge.yosupo.jp/problem/polynomial_composite_set_power_series) | [polynomial_composite_set_power_series.cpp](polynomial_composite_set_power_series.cpp) | [AC #424464](https://judge.yosupo.jp/submission/424464) |
| [polynomial_interpolation](https://judge.yosupo.jp/problem/polynomial_interpolation) | [polynomial_interpolation.cpp](polynomial_interpolation.cpp) | [AC #423917](https://judge.yosupo.jp/submission/423917) |
| [polynomial_interpolation_on_geometric_sequence](https://judge.yosupo.jp/problem/polynomial_interpolation_on_geometric_sequence) | [polynomial_interpolation_on_geometric_sequence.cpp](polynomial_interpolation_on_geometric_sequence.cpp) | [AC #424280](https://judge.yosupo.jp/submission/424280) |
| [polynomial_root_finding](https://judge.yosupo.jp/problem/polynomial_root_finding) | [polynomial_root_finding.cpp](polynomial_root_finding.cpp) | [AC #424388](https://judge.yosupo.jp/submission/424388) |
| [polynomial_taylor_shift](https://judge.yosupo.jp/problem/polynomial_taylor_shift) | [polynomial_taylor_shift.cpp](polynomial_taylor_shift.cpp) | [AC #424166](https://judge.yosupo.jp/submission/424166) |
| [pow_of_formal_power_series_sparse](https://judge.yosupo.jp/problem/pow_of_formal_power_series_sparse) | [pow_of_formal_power_series_sparse.cpp](pow_of_formal_power_series_sparse.cpp) | [AC #424254](https://judge.yosupo.jp/submission/424254) |
| [pow_of_matrix](https://judge.yosupo.jp/problem/pow_of_matrix) | [pow_of_matrix.cpp](pow_of_matrix.cpp) | [AC #424199](https://judge.yosupo.jp/submission/424199) |
| [power_projection_of_set_power_series](https://judge.yosupo.jp/problem/power_projection_of_set_power_series) | [power_projection_of_set_power_series.cpp](power_projection_of_set_power_series.cpp) | [AC #424468](https://judge.yosupo.jp/submission/424468) |
| [predecessor_problem](https://judge.yosupo.jp/problem/predecessor_problem) | [predecessor_problem.cpp](predecessor_problem.cpp) | [AC #424158](https://judge.yosupo.jp/submission/424158) |
| [prefix_substring_lcs](https://judge.yosupo.jp/problem/prefix_substring_lcs) | [prefix_substring_lcs.cpp](prefix_substring_lcs.cpp) | [AC #424444](https://judge.yosupo.jp/submission/424444) |
| [prefix_sum_of_binomial_coefficient](https://judge.yosupo.jp/problem/prefix_sum_of_binomial_coefficient) | [prefix_sum_of_binomial_coefficient.cpp](prefix_sum_of_binomial_coefficient.cpp) | [AC #424406](https://judge.yosupo.jp/submission/424406) |
| [prefix_sum_of_polynomial](https://judge.yosupo.jp/problem/prefix_sum_of_polynomial) | [prefix_sum_of_polynomial.cpp](prefix_sum_of_polynomial.cpp) | [AC #424369](https://judge.yosupo.jp/submission/424369) |
| [primality_test](https://judge.yosupo.jp/problem/primality_test) | [primality_test.cpp](primality_test.cpp) | [AC #424172](https://judge.yosupo.jp/submission/424172) |
| [primitive_root](https://judge.yosupo.jp/problem/primitive_root) | [primitive_root.cpp](primitive_root.cpp) | [AC #424196](https://judge.yosupo.jp/submission/424196) |
| [product_of_polynomial_sequence](https://judge.yosupo.jp/problem/product_of_polynomial_sequence) | [product_of_polynomial_sequence.cpp](product_of_polynomial_sequence.cpp) | [AC #424241](https://judge.yosupo.jp/submission/424241) |
| [q_binomial_coefficient_prime_mod](https://judge.yosupo.jp/problem/q_binomial_coefficient_prime_mod) | [q_binomial_coefficient_prime_mod.cpp](q_binomial_coefficient_prime_mod.cpp) | [AC #424442](https://judge.yosupo.jp/submission/424442) |
| [queue_operate_all_composite](https://judge.yosupo.jp/problem/queue_operate_all_composite) | [queue_operate_all_composite.cpp](queue_operate_all_composite.cpp) | [AC #424146](https://judge.yosupo.jp/submission/424146) |
| [range_add_range_min](https://judge.yosupo.jp/problem/range_add_range_min) | [range_add_range_min.cpp](range_add_range_min.cpp) | [AC #424242](https://judge.yosupo.jp/submission/424242) |
| [range_affine_point_get](https://judge.yosupo.jp/problem/range_affine_point_get) | [range_affine_point_get.cpp](range_affine_point_get.cpp) | [AC #424187](https://judge.yosupo.jp/submission/424187) |
| [range_affine_range_sum](https://judge.yosupo.jp/problem/range_affine_range_sum) | [range_affine_range_sum.cpp](range_affine_range_sum.cpp) | [AC #423928](https://judge.yosupo.jp/submission/423928) |
| [range_affine_range_sum_large_array](https://judge.yosupo.jp/problem/range_affine_range_sum_large_array) | [range_affine_range_sum_large_array.cpp](range_affine_range_sum_large_array.cpp) | [AC #424226](https://judge.yosupo.jp/submission/424226) |
| [range_chmin_chmax_add_range_sum](https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum) | [range_chmin_chmax_add_range_sum.cpp](range_chmin_chmax_add_range_sum.cpp) | [AC #424227](https://judge.yosupo.jp/submission/424227) |
| [range_kth_smallest](https://judge.yosupo.jp/problem/range_kth_smallest) | [range_kth_smallest.cpp](range_kth_smallest.cpp) | [AC #423903](https://judge.yosupo.jp/submission/423903) |
| [range_linear_add_range_min](https://judge.yosupo.jp/problem/range_linear_add_range_min) | [range_linear_add_range_min.cpp](range_linear_add_range_min.cpp) | [AC #424419](https://judge.yosupo.jp/submission/424419) |
| [range_parallel_unionfind](https://judge.yosupo.jp/problem/range_parallel_unionfind) | [range_parallel_unionfind.cpp](range_parallel_unionfind.cpp) | [AC #424262](https://judge.yosupo.jp/submission/424262) |
| [range_reverse_range_sum](https://judge.yosupo.jp/problem/range_reverse_range_sum) | [range_reverse_range_sum.cpp](range_reverse_range_sum.cpp) | [AC #424229](https://judge.yosupo.jp/submission/424229) |
| [range_set_range_composite](https://judge.yosupo.jp/problem/range_set_range_composite) | [range_set_range_composite.cpp](range_set_range_composite.cpp) | [AC #424246](https://judge.yosupo.jp/submission/424246) |
| [rational_approximation](https://judge.yosupo.jp/problem/rational_approximation) | [rational_approximation.cpp](rational_approximation.cpp) | [AC #424215](https://judge.yosupo.jp/submission/424215) |
| [rectangle_add_point_get](https://judge.yosupo.jp/problem/rectangle_add_point_get) | [rectangle_add_point_get.cpp](rectangle_add_point_get.cpp) | [AC #424248](https://judge.yosupo.jp/submission/424248) |
| [rectangle_sum](https://judge.yosupo.jp/problem/rectangle_sum) | [rectangle_sum.cpp](rectangle_sum.cpp) | [AC #424221](https://judge.yosupo.jp/submission/424221) |
| [rooted_tree_isomorphism_classification](https://judge.yosupo.jp/problem/rooted_tree_isomorphism_classification) | [rooted_tree_isomorphism_classification.cpp](rooted_tree_isomorphism_classification.cpp) | [AC #424194](https://judge.yosupo.jp/submission/424194) |
| [rooted_tree_topological_order_with_minimum_inversions](https://judge.yosupo.jp/problem/rooted_tree_topological_order_with_minimum_inversions) | [rooted_tree_topological_order_with_minimum_inversions.cpp](rooted_tree_topological_order_with_minimum_inversions.cpp) | [AC #424409](https://judge.yosupo.jp/submission/424409) |
| [runenumerate](https://judge.yosupo.jp/problem/runenumerate) | [runenumerate.cpp](runenumerate.cpp) | [AC #423906](https://judge.yosupo.jp/submission/423906) |
| [scc](https://judge.yosupo.jp/problem/scc) | [scc.cpp](scc.cpp) | [AC #423922](https://judge.yosupo.jp/submission/423922) |
| [segment_add_get_min](https://judge.yosupo.jp/problem/segment_add_get_min) | [segment_add_get_min.cpp](segment_add_get_min.cpp) | [AC #424206](https://judge.yosupo.jp/submission/424206) |
| [set_xor_min](https://judge.yosupo.jp/problem/set_xor_min) | [set_xor_min.cpp](set_xor_min.cpp) | [AC #424159](https://judge.yosupo.jp/submission/424159) |
| [sharp_p_subset_sum](https://judge.yosupo.jp/problem/sharp_p_subset_sum) | [sharp_p_subset_sum.cpp](sharp_p_subset_sum.cpp) | [AC #424274](https://judge.yosupo.jp/submission/424274) |
| [shift_of_sampling_points_of_polynomial](https://judge.yosupo.jp/problem/shift_of_sampling_points_of_polynomial) | [shift_of_sampling_points_of_polynomial.cpp](shift_of_sampling_points_of_polynomial.cpp) | [AC #424353](https://judge.yosupo.jp/submission/424353) |
| [shortest_path](https://judge.yosupo.jp/problem/shortest_path) | [shortest_path.cpp](shortest_path.cpp) | [AC #423921](https://judge.yosupo.jp/submission/423921) |
| [sort_points_by_argument](https://judge.yosupo.jp/problem/sort_points_by_argument) | [sort_points_by_argument.cpp](sort_points_by_argument.cpp) | [AC #424179](https://judge.yosupo.jp/submission/424179) |
| [sparse_matrix_det](https://judge.yosupo.jp/problem/sparse_matrix_det) | [sparse_matrix_det.cpp](sparse_matrix_det.cpp) | [AC #424358](https://judge.yosupo.jp/submission/424358) |
| [sqrt_mod](https://judge.yosupo.jp/problem/sqrt_mod) | [sqrt_mod.cpp](sqrt_mod.cpp) | [AC #424005](https://judge.yosupo.jp/submission/424005) |
| [sqrt_of_formal_power_series_sparse](https://judge.yosupo.jp/problem/sqrt_of_formal_power_series_sparse) | [sqrt_of_formal_power_series_sparse.cpp](sqrt_of_formal_power_series_sparse.cpp) | [AC #424255](https://judge.yosupo.jp/submission/424255) |
| [st_numbering](https://judge.yosupo.jp/problem/st_numbering) | [st_numbering.cpp](st_numbering.cpp) | [AC #424365](https://judge.yosupo.jp/submission/424365) |
| [static_convex_hull](https://judge.yosupo.jp/problem/static_convex_hull) | [static_convex_hull.cpp](static_convex_hull.cpp) | [AC #424180](https://judge.yosupo.jp/submission/424180) |
| [static_range_count_distinct](https://judge.yosupo.jp/problem/static_range_count_distinct) | [static_range_count_distinct.cpp](static_range_count_distinct.cpp) | [AC #424003](https://judge.yosupo.jp/submission/424003) |
| [static_range_frequency](https://judge.yosupo.jp/problem/static_range_frequency) | [static_range_frequency.cpp](static_range_frequency.cpp) | [AC #424185](https://judge.yosupo.jp/submission/424185) |
| [static_range_inversions_query](https://judge.yosupo.jp/problem/static_range_inversions_query) | [static_range_inversions_query.cpp](static_range_inversions_query.cpp) | [AC #424205](https://judge.yosupo.jp/submission/424205) |
| [static_range_lis_query](https://judge.yosupo.jp/problem/static_range_lis_query) | [static_range_lis_query.cpp](static_range_lis_query.cpp) | [AC #424455](https://judge.yosupo.jp/submission/424455) |
| [static_range_mode_query](https://judge.yosupo.jp/problem/static_range_mode_query) | [static_range_mode_query.cpp](static_range_mode_query.cpp) | [AC #423904](https://judge.yosupo.jp/submission/423904) |
| [static_range_sum](https://judge.yosupo.jp/problem/static_range_sum) | [static_range_sum.cpp](static_range_sum.cpp) | [AC #424160](https://judge.yosupo.jp/submission/424160) |
| [static_range_sum_with_upper_bound](https://judge.yosupo.jp/problem/static_range_sum_with_upper_bound) | [static_range_sum_with_upper_bound.cpp](static_range_sum_with_upper_bound.cpp) | [AC #424243](https://judge.yosupo.jp/submission/424243) |
| [static_rectangle_add_rectangle_sum](https://judge.yosupo.jp/problem/static_rectangle_add_rectangle_sum) | [static_rectangle_add_rectangle_sum.cpp](static_rectangle_add_rectangle_sum.cpp) | [AC #424244](https://judge.yosupo.jp/submission/424244) |
| [staticrmq](https://judge.yosupo.jp/problem/staticrmq) | [staticrmq.cpp](staticrmq.cpp) | [AC #423929](https://judge.yosupo.jp/submission/423929) |
| [stern_brocot_tree](https://judge.yosupo.jp/problem/stern_brocot_tree) | [stern_brocot_tree.cpp](stern_brocot_tree.cpp) | [AC #424250](https://judge.yosupo.jp/submission/424250) |
| [stirling_number_of_the_first_kind](https://judge.yosupo.jp/problem/stirling_number_of_the_first_kind) | [stirling_number_of_the_first_kind.cpp](stirling_number_of_the_first_kind.cpp) | [AC #424271](https://judge.yosupo.jp/submission/424271) |
| [stirling_number_of_the_first_kind_fixed_k](https://judge.yosupo.jp/problem/stirling_number_of_the_first_kind_fixed_k) | [stirling_number_of_the_first_kind_fixed_k.cpp](stirling_number_of_the_first_kind_fixed_k.cpp) | [AC #424272](https://judge.yosupo.jp/submission/424272) |
| [stirling_number_of_the_first_kind_small_p_large_n](https://judge.yosupo.jp/problem/stirling_number_of_the_first_kind_small_p_large_n) | [stirling_number_of_the_first_kind_small_p_large_n.cpp](stirling_number_of_the_first_kind_small_p_large_n.cpp) | [AC #424451](https://judge.yosupo.jp/submission/424451) |
| [stirling_number_of_the_second_kind](https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind) | [stirling_number_of_the_second_kind.cpp](stirling_number_of_the_second_kind.cpp) | [AC #424251](https://judge.yosupo.jp/submission/424251) |
| [stirling_number_of_the_second_kind_fixed_k](https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind_fixed_k) | [stirling_number_of_the_second_kind_fixed_k.cpp](stirling_number_of_the_second_kind_fixed_k.cpp) | [AC #424273](https://judge.yosupo.jp/submission/424273) |
| [stirling_number_of_the_second_kind_small_p_large_n](https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind_small_p_large_n) | [stirling_number_of_the_second_kind_small_p_large_n.cpp](stirling_number_of_the_second_kind_small_p_large_n.cpp) | [AC #424453](https://judge.yosupo.jp/submission/424453) |
| [subset_convolution](https://judge.yosupo.jp/problem/subset_convolution) | [subset_convolution.cpp](subset_convolution.cpp) | [AC #424169](https://judge.yosupo.jp/submission/424169) |
| [suffixarray](https://judge.yosupo.jp/problem/suffixarray) | [suffixarray.cpp](suffixarray.cpp) | [AC #423931](https://judge.yosupo.jp/submission/423931) |
| [sum_of_exponential_times_polynomial](https://judge.yosupo.jp/problem/sum_of_exponential_times_polynomial) | [sum_of_exponential_times_polynomial.cpp](sum_of_exponential_times_polynomial.cpp) | [AC #424372](https://judge.yosupo.jp/submission/424372) |
| [sum_of_exponential_times_polynomial_limit](https://judge.yosupo.jp/problem/sum_of_exponential_times_polynomial_limit) | [sum_of_exponential_times_polynomial_limit.cpp](sum_of_exponential_times_polynomial_limit.cpp) | [AC #424373](https://judge.yosupo.jp/submission/424373) |
| [sum_of_floor_of_linear](https://judge.yosupo.jp/problem/sum_of_floor_of_linear) | [sum_of_floor_of_linear.cpp](sum_of_floor_of_linear.cpp) | [AC #424173](https://judge.yosupo.jp/submission/424173) |
| [sum_of_multiplicative_function](https://judge.yosupo.jp/problem/sum_of_multiplicative_function) | [sum_of_multiplicative_function.cpp](sum_of_multiplicative_function.cpp) | [AC #424435](https://judge.yosupo.jp/submission/424435) |
| [sum_of_multiplicative_function_large](https://judge.yosupo.jp/problem/sum_of_multiplicative_function_large) | [sum_of_multiplicative_function_large.cpp](sum_of_multiplicative_function_large.cpp) | [AC #424457](https://judge.yosupo.jp/submission/424457) |
| [sum_of_totient_function](https://judge.yosupo.jp/problem/sum_of_totient_function) | [sum_of_totient_function.cpp](sum_of_totient_function.cpp) | [AC #424197](https://judge.yosupo.jp/submission/424197) |
| [system_of_linear_equations](https://judge.yosupo.jp/problem/system_of_linear_equations) | [system_of_linear_equations.cpp](system_of_linear_equations.cpp) | [AC #424292](https://judge.yosupo.jp/submission/424292) |
| [system_of_linear_equations_mod_2](https://judge.yosupo.jp/problem/system_of_linear_equations_mod_2) | [system_of_linear_equations_mod_2.cpp](system_of_linear_equations_mod_2.cpp) | [AC #424294](https://judge.yosupo.jp/submission/424294) |
| [tetration_mod](https://judge.yosupo.jp/problem/tetration_mod) | [tetration_mod.cpp](tetration_mod.cpp) | [AC #424355](https://judge.yosupo.jp/submission/424355) |
| [three_edge_connected_components](https://judge.yosupo.jp/problem/three_edge_connected_components) | [three_edge_connected_components.cpp](three_edge_connected_components.cpp) | [AC #424428](https://judge.yosupo.jp/submission/424428) |
| [tree_decomposition_width_2](https://judge.yosupo.jp/problem/tree_decomposition_width_2) | [tree_decomposition_width_2.cpp](tree_decomposition_width_2.cpp) | [AC #424438](https://judge.yosupo.jp/submission/424438) |
| [tree_diameter](https://judge.yosupo.jp/problem/tree_diameter) | [tree_diameter.cpp](tree_diameter.cpp) | [AC #424165](https://judge.yosupo.jp/submission/424165) |
| [tree_path_composite_sum](https://judge.yosupo.jp/problem/tree_path_composite_sum) | [tree_path_composite_sum.cpp](tree_path_composite_sum.cpp) | [AC #424235](https://judge.yosupo.jp/submission/424235) |
| [two_edge_connected_components](https://judge.yosupo.jp/problem/two_edge_connected_components) | [two_edge_connected_components.cpp](two_edge_connected_components.cpp) | [AC #424164](https://judge.yosupo.jp/submission/424164) |
| [two_sat](https://judge.yosupo.jp/problem/two_sat) | [two_sat.cpp](two_sat.cpp) | [AC #424207](https://judge.yosupo.jp/submission/424207) |
| [two_square_sum](https://judge.yosupo.jp/problem/two_square_sum) | [two_square_sum.cpp](two_square_sum.cpp) | [AC #424396](https://judge.yosupo.jp/submission/424396) |
| [unionfind](https://judge.yosupo.jp/problem/unionfind) | [unionfind.cpp](unionfind.cpp) | [AC #423923](https://judge.yosupo.jp/submission/423923) |
| [unionfind_with_potential](https://judge.yosupo.jp/problem/unionfind_with_potential) | [unionfind_with_potential.cpp](unionfind_with_potential.cpp) | [AC #424245](https://judge.yosupo.jp/submission/424245) |
| [unionfind_with_potential_non_commutative_group](https://judge.yosupo.jp/problem/unionfind_with_potential_non_commutative_group) | [unionfind_with_potential_non_commutative_group.cpp](unionfind_with_potential_non_commutative_group.cpp) | [AC #424351](https://judge.yosupo.jp/submission/424351) |
| [vertex_add_path_sum](https://judge.yosupo.jp/problem/vertex_add_path_sum) | [vertex_add_path_sum.cpp](vertex_add_path_sum.cpp) | [AC #424210](https://judge.yosupo.jp/submission/424210) |
| [vertex_add_range_contour_sum_on_tree](https://judge.yosupo.jp/problem/vertex_add_range_contour_sum_on_tree) | [vertex_add_range_contour_sum_on_tree.cpp](vertex_add_range_contour_sum_on_tree.cpp) | [AC #423939](https://judge.yosupo.jp/submission/423939) |
| [vertex_add_subtree_sum](https://judge.yosupo.jp/problem/vertex_add_subtree_sum) | [vertex_add_subtree_sum.cpp](vertex_add_subtree_sum.cpp) | [AC #424213](https://judge.yosupo.jp/submission/424213) |
| [vertex_get_range_contour_add_on_tree](https://judge.yosupo.jp/problem/vertex_get_range_contour_add_on_tree) | [vertex_get_range_contour_add_on_tree.cpp](vertex_get_range_contour_add_on_tree.cpp) | [AC #423940](https://judge.yosupo.jp/submission/423940) |
| [vertex_set_path_composite](https://judge.yosupo.jp/problem/vertex_set_path_composite) | [vertex_set_path_composite.cpp](vertex_set_path_composite.cpp) | [AC #424211](https://judge.yosupo.jp/submission/424211) |
| [wildcard_pattern_matching](https://judge.yosupo.jp/problem/wildcard_pattern_matching) | [wildcard_pattern_matching.cpp](wildcard_pattern_matching.cpp) | [AC #424283](https://judge.yosupo.jp/submission/424283) |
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
