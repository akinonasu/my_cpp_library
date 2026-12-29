# グラフと木

[トップ](../README.md) · [ヘッダ・機能一覧](library-index.md#section-graphs)

頂点番号は `int`、辺の重みは `long`。隣接リストには行き先（重み付きなら `{行き先, 重み}`）を入れ、無向辺は両方向に記録します。[utility/input.hpp](../utility/input.hpp) の `read_graph` / `read_weighted_graph` は 1 始まりの入力用です（有向なら第 3 引数を `true`）。先読みが別なので、`read` 系と `std::cin` は混ぜません（例：`read(n, m); auto g = read_graph(n, m);`）。

入力に初期辺があるときは、次のように隣接リストを直接渡せます。木の例では `g = read_graph(n, n - 1)`、`a` は頂点番号順の初期値です。

| 用途 | 構築例 |
|---|---|
| 有向辺を追加する | `DirectedGraph graph(read_graph(n, m, true));` |
| 到達可能な頂点を管理する | `IncrementalReachability reach(read_graph(n, m, true));` の後に `reach.add_source(s);` |
| 閉路を探す（有向） | `CycleDetector cycle(read_graph(n, m, true));` |
| 閉路を探す（無向） | `CycleDetector cycle(read_graph(n, m), false);` |
| 重み付き有向グラフに区間辺を追加する | `RangeEdgeGraph graph(read_weighted_graph(n, m, true));` |
| 木を根付ける・重軽分解する | `Tree tree(g, root);`、`HeavyLightDecomposition hld(g, root);` |
| 辺を張り替える | `LinkCutTree<S, op, e> tree(g, a);`、`LazyLinkCutTree<S, op, e, F, mapping, composition, id> tree(g, a);`、`EulerTourTree tree(g, a);` |

[CycleDetector](../graph/cycle_detection.hpp) の辺 ID は頂点番号順に各行を読んで 0 から振ります。無向辺は小さい端点側だけ、無向の自己ループは同じ行の 2 回の記録につき 1 本と数えます。**入力順の辺 ID が必要な場合**は、1 始まりの無向辺なら `CycleDetector cycle(n, read_vec_pair<int, int>(m, true), false);` と書けます。

問題の条件から有向辺を自分で作るときは、`topological_sort.hpp` だけで `DirectedGraph g(n);`、`g.add_edge(u, v);`、`topological_sort(g.adj());` と書けます。`add_edge` は 0 始まりの頂点間に有向辺を 1 本追加し、`adj()` はコピーしない読み取り専用参照です。[ABC216 D の使用例](../tests/atcoder/abc216_d.cpp)。

<details>
<summary>このページの使用例</summary>

- [最も近い始点からの距離と経路の復元](#example-bfs)
- [補グラフを作らずに最短路を求める](#example-complement-graph-bfs)
- [短いウォークの長さを列挙する](#example-k-shortest-walk)
- [負閉路の影響と到達不能を区別する](#example-bellman-ford)
- [全点対最短路を辺の追加後に更新する](#example-warshall-floyd)
- [橋と関節点を求める](#example-connected-components)
- [閉路を強連結成分にまとめて処理順を求める](#example-scc)
- [有向グラフで複数の到達判定をまとめる](#example-batch-reachability)
- [最小全域木のコストと採用した辺を求める](#example-minimum-spanning-tree)
- [指定頂点にあと1点を加える費用を全頂点分求める](#example-steiner-tree-costs)
- [指定頂点だけを最小コストで結ぶ](#example-minimum-steiner-tree)
- [最大流を求めて最小カットを復元する](#example-max-flow)
- [左右間の容量が積で決まる最大流を求める](#example-rank-one-bipartite-flow)
- [依存関係のある項目を選んで利益を最大化する](#example-maximum-weight-closure)
- [全点対の最小カットを一つの木にまとめる](#example-gomory-hu-tree)
- [二部グラフから重複のない組を最大限選ぶ](#example-bipartite-matching)
- [二部グラフの最大独立集合と最小頂点被覆を復元する](#example-bipartite-independent-set)
- [グラフの同型判定と頂点の対応](#example-graph-isomorphism)
- [根付き木・根なし木・森の同型判定と部分木の分類](#example-tree-isomorphism)
- [同じ木で二部彩色・直径・部分木サイズを求める](#example-bipartite-coloring)
- [重み付き木の最短距離と直径](#example-dijkstra)
- [すべての頂点から最遠点までの距離を求める（全方位木 DP）](#example-tree-dp)
- [頂点値を更新しながら木 DP を求める（Static Top Tree）](#example-static-top-tree)
- [大きな回数だけ遷移する（ダブリング）](#example-doubling)
- [予算内で何歩進めるか（重み付きダブリング）](#example-doubling-2)
- [辺の追加・削除を挟む連結性の問い合わせ](#example-offline-dynamic-connectivity)
- [指定量を最小費用で流す](#example-min-cost-flow)
- [木を重心で分割する](#example-centroid-decomposition)
- [木の頂点対を距離ごとに数える](#example-frequency-table-of-tree-distance)
- [指定した頂点を結ぶ補助木を作る](#example-virtual-tree)
- [根から各頂点までの値をまとめて足す](#example-root-path-sums)
- [関節点で分かれるブロックと森を求める](#example-block-cut-forest)
- [全辺を 1 回ずつ通るオイラー路を復元する](#example-eulerian-trail)
- [奇閉路のあるグラフで最大マッチングを求める](#example-general-matching)
- [2-SAT で条件をすべて満たす割り当てを求める](#example-two-sat)
- [区間の最小要素で再帰的に分割する（Cartesian 木）](#example-cartesian-tree)
- [三角形の列挙と辺ごとの 4 閉路数](#example-small-cycles)
- [トポロジカル順序の個数を数える](#example-count-topological-orders)
- [始点から必ず通る頂点を調べる（支配木）](#example-dominator-tree)
- [辺の追加・削除を挟んで二部グラフかを調べる](#example-offline-dynamic-bipartiteness)
- [互いに隣接しない頂点を最多でいくつ選べるか調べる](#example-maximum-independent-set)
- [根から全頂点へ届く有向木のコストを最小化する](#example-minimum-arborescence)
- [有向最小全域木の親と採用辺を復元する](#example-directed-mst)
- [費用が最小の割り当てを復元する](#example-hungarian)
- [双方の希望順から安定な組み合わせを求める](#example-stable-matching)
- [最小全域森に必ず使う辺と選択できる辺を区別する](#example-classify-msf-edges)
- [DAG の最長路と復元](#example-dag-longest-paths)
- [DAG を最少本数のパスに分ける](#example-dag-path-cover)
- [辺の追加・削除と頂点加算を含む連結成分の総和](#example-offline-dynamic-component-sum)
- [辺をつなぎ替えながらパス上の頂点の積を求める（Link-Cut Tree）](#example-link-cut-tree)
- [辺をつなぎ替えながらパス全体を更新する](#example-lazy-link-cut-tree)
- [木の距離区間の集計と加算](#example-tree-distance-range)
- [辺の重みを更新して木の経路和を求める](#example-hld-edge-path-sum)
- [始点と終点を指定して無向グラフを DAG にする](#example-st-numbering)
- [空でないクリークの列挙](#example-enumerate-cliques)
- [弦グラフを判定し、完全消去順序または誘導閉路を得る](#example-chordal-graph-recognition)
- [固定根への関数合成の総和を更新する](#example-root-path-affine-sum)
- [二部グラフの辺を最小限の色で塗り分ける](#example-bipartite-edge-coloring)
- [根付き木の重み付き転倒数を最小化する](#example-tree-minimum-inversions)
- [隣り合う頂点を異なる色で塗る最小色数を求める](#example-chromatic-number)
- [2 辺まで消しても離れない頂点をまとめる（三辺連結成分）](#example-three-edge-connected-components)
- [辺の追加で強連結成分が合流する時刻を求める](#example-incremental-scc)
- [最小直径全域木の直径と採用辺を求める](#example-minimum-diameter-spanning-tree)
- [色数を変えたときの塗り分け方を数える（彩色多項式）](#example-chromatic-polynomial)
- [木幅が 2 以下か判定して木分解を求める](#example-tree-decomposition-width-2)
- [上下限と需給を指定して総費用を最小化する（最小費用 b フロー）](#example-min-cost-b-flow)
- [順列から強区間の包含木を作る](#example-common-interval-decomposition-tree)
- [辺をつなぎ替えながら部分木に加算し、総和を求める（Euler Tour Tree）](#example-euler-tour-tree)
- [根を毎回選んでパス上の関数合成の総和を求める](#example-tree-path-affine-sum)
- [辺数ではなく重みの総和を最大にする](#example-general-weighted-matching)
- [中心から伸びる辺の重みを変更して全域最小カットを求める](#example-dynamic-star-min-cut)

- [自分と異なる分類の始点からの距離](#example-different-color-dijkstra)

- [各部分木の最頻色を求める（DSU on Tree）](#example-dsu-on-tree)

- [DAG で互いに到達できない頂点を選ぶ](#example-maximum-weight-antichain)

- [有向グラフの各頂点から戻れる長さの周期を求める](#example-directed-cycle-periods)

- [関数グラフを行き先配列から構築する・しっぽの先端を探す](#example-functional-graph-sources)
- [関数グラフの各到着先で各時刻の量を合計する](#example-functional-graph-push-sum)

- [順序付きラベルを最小費用で割り当てる](#example-ordered-label-cut)

- [始点・終点を指定して有向オイラー路の個数を数える](#example-count-directed-euler-trails)

</details>

<a name="example-bfs"></a>

## 最も近い始点からの距離と経路の復元
`bfs`, `zero_one_bfs`, `dijkstra` は単一・複数始点に対応し、到達不能なら距離は `-1`、経路は空です。距離だけなら `dijkstra(g, s)` は辺をコピーせず追加空間 O(n)、経路も復元するなら `Dijkstra` を使います。クラス版の未到達値は `d.get_dist(v)` が既定で `-1`、`d[v]` は `inf`。到達判定は `d.reachable(v)` を使います。整数版は型の最大値を既定の `inf` とし、有限距離はそれ未満にします。旧 `DIJKSTRA_INF` の代わりは `Dijkstra<>::default_inf()` です。

```cpp
#include "graph/bfs.hpp"
#include "graph/dijkstra.hpp"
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

[ABC232 G](../tests/atcoder/abc232_g.cpp) は `(A_i+B_j) mod M` を円周上の有向距離として捉えます。座標圧縮した円周の隣接点と費用0の乗換辺だけを張ると、完全グラフを作らずに `dijkstra` で最短路を求められます。

<a name="example-complement-graph-bfs"></a>

## 補グラフを作らずに最短路を求める

[complement_graph_bfs.hpp](../graph/complement_graph_bfs.hpp) に渡すのは「進めない辺」の隣接リストです。補グラフに辺が多くても明示的には生成せず、単一始点なら O(n + m) で距離と復元用の親を得られます。[ABC319 G のコード](../tests/atcoder/abc319_g.cpp)では、距離順に走査して、直前の層の経路数の合計から削除された辺の分を引きます。

<a name="example-k-shortest-walk"></a>

## 短いウォークの長さを列挙する
`k_shortest_walk(g, s, t, k)` は非負重みの有向グラフで、短い順に最大 `k` 本の長さを返します。頂点や辺の再訪を許し、同じ長さでも別のウォークならそれぞれ数えます。始点と終点が同じなら空のウォークを含み、本数が足りなくても `-1` は補いません。[Eppstein の方法](https://ics.uci.edu/~eppstein/pubs/p-kpath.html)に基づき、最短路を外れる辺を永続ヒープで管理します。

```cpp
#include "graph/k_shortest_walk.hpp"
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

<a name="example-bellman-ford"></a>

## 負閉路の影響と到達不能を区別する
```cpp
#include "graph/bellman_ford.hpp"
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

<a name="example-warshall-floyd"></a>

## 全点対最短路を辺の追加後に更新する
```cpp
#include "graph/warshall_floyd.hpp"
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

<a name="example-connected-components"></a>

## 橋と関節点を求める
```cpp
#include "graph/connected_components.hpp"
#include "graph/lowlink.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1, 1}, {0, 0, 2}, {1}, {}};
    assert(connected_components(g).size() == 2);
    auto a = lowlink(g);
    assert(a.bridges.size() == 1);  // 1 と 2 の間だけが橋
    assert(a.articulation_points == std::vector{1});
    assert(a.component[0] == a.component[1] && a.component[1] != a.component[2]);
    auto forest = a.bridge_forest();
    assert(forest[a.component[1]] == std::vector{a.component[2]});
    assert(forest[a.component[3]].empty());  // 孤立成分も 1 頂点
}
```

`bridge_forest()` は `component[v]` をそのまま頂点番号に使う無向隣接リストを返します。空グラフなら空です。[CF 1000E](../tests/codeforces/cf1000e.cpp) では縮約木の直径を求めます。[CF 555E（問題）](https://codeforces.com/problemset/problem/555/E) では、異なる木にまたがる到達要求は実現できず、同じ木では経路上の橋に必要な向きが矛盾しないかを調べます。

[ABC266 F](../tests/atcoder/abc266_f.cpp) は橋だけを Union-Find で併合し、2頂点間の単純パスが一意かを判定します。橋を除いた二重辺連結成分とは目的が逆です。

<a name="example-scc"></a>

## 閉路を強連結成分にまとめて処理順を求める
```cpp
#include "graph/scc.hpp"
#include "graph/topological_sort.hpp"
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

[ABC478 E のコード](../tests/atcoder/abc478_e.cpp)では、不等式を小さい側から大きい側への辺にします。同じ強連結成分の中に厳密な `<` があれば矛盾です。矛盾しない場合は、トポロジカル順の成分 ID に 1 を足すだけで条件を満たす値を作れます。

<a name="example-directed-cycle-periods"></a>

## 有向グラフの各頂点から戻れる長さの周期を求める
`directed_cycle_periods(g)` は各頂点について、そこから出発して戻る正の長さの歩道の長さの最大公約数を返します。戻れない頂点は 0、自己ループがある頂点は 1 です。同じ強連結成分の頂点は同じ値になります。

```cpp
#include "graph/directed_cycle_periods.hpp"
#include <cassert>
#include <vector>

int main() {
    assert((directed_cycle_periods({{1}, {0}, {}}) == std::vector<int>{2, 2, 0}));
}
```

[ABC306 G](../tests/atcoder/abc306_g.cpp) では、頂点 0 の周期で 10 の累乗が割り切れるかを調べます。

<a name="example-functional-graph-sources"></a>

## 関数グラフを行き先配列から構築する・しっぽの先端を探す

[FunctionalGraph](../graph/functional_graph.hpp) は、各頂点の行き先を並べた配列からそのまま構築できます。頂点番号は 0 始まりで、配列で構築した場合はさらに `add_edge()` や `build()` を呼ばず、そのまま問い合わせます。

```cpp
// 入力が 1-indexed の行き先配列の場合（utility/input.hpp も include）
FunctionalGraph fg(read_vec<int>(n, true));
int v = fg.jump(0, k);  // 頂点 0 から k 回進む
```

既に配列 `std::vector<int> to` があれば `FunctionalGraph fg(to);` と書けます。直接 `{0}` のように渡すと頂点数の指定になるため、配列として渡してください。

行き先を順に決める場合は従来どおり `FunctionalGraph fg(n);` で用意し、各頂点の辺を `add_edge(u, v)` で1回ずつ登録してから `build()` を1回呼びます。

`fg.sources()` は、しっぽの先端（入次数が 0 の頂点）を頂点番号順に返します。一本道のしっぽがある ρ 型なら 1 個、分岐すれば複数、閉路だけ（自己ループも含む）なら 0 個です。`root[v]` は先端ではなく、`v` からたどって最初に入る閉路上の頂点です。

構築後なら、各成分の先端を 1 回の走査でまとめられます。

```cpp
std::vector<std::vector<int>> starts(fg.cycles.size());
for (int v : fg.sources()) starts[fg.cycle_id[v]].push_back(v);
```

`sources()` は O(N) で、全辺の登録後なら `build()` 前でも使えます。成分分けに使う `cycle_id` や、ほかの分解結果・問い合わせは構築後に利用できます。`-DLOCAL` では、構築が必要な問い合わせを先に呼ぶと `build()` を案内する assert で止まります。

<a name="example-functional-graph-push-sum"></a>

## 関数グラフの各到着先で各時刻の量を合計する
`functional_graph_push_sum(to, initial, k)` は、毎回すべての頂点 v の量を `to[v]` に送るとき、時刻 `[0, k)` の各頂点の量の合計を返します。同じ頂点に届いた量は足します。`k=0` ならすべて 0 です。加算の途中の値も要素型に収まる必要があります。

```cpp
#include "graph/functional_graph_push_sum.hpp"
#include <cassert>
#include <vector>

int main() {
    auto sum = functional_graph_push_sum<long>({1, 1, 0}, {5, 1, 2}, 3);
    assert((sum == std::vector<long>{7, 15, 2}));
}
```

時間 O(n log(k+2))、追加空間 O(n)。[ABC310 G](../tests/atcoder/abc310_g.cpp) は、初期値を一度送ってから呼び出すことで時刻 1 から k までの平均を求めます。

<a name="example-batch-reachability"></a>

## 有向グラフで複数の到達判定をまとめる

`batch_reachability(g, queries)` は、有向グラフの各組 `(u, v)` に対して、`u` から `v` に行けるかどうかを入力順に返します。閉路は強連結成分にまとめ、異なる始点の数と異なる終点の数を比べ、少ない側を 64 個ずつ処理します。全頂点対の表は作りません。自分自身には 0 辺で到達できるとします。問い合わせはまとめて渡し、辺は途中で変更しません。

```cpp
#include "graph/batch_reachability.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1}, {0, 2}, {}, {}};
    std::vector<std::pair<int, int>> queries{{0, 2}, {2, 0}, {1, 0}, {3, 3}};
    assert((batch_reachability(g, queries) == std::vector<bool>{true, false, true, true}));
}
```

縮約後の頂点数・辺数を `k, e`、未確定の問い合わせの始点・終点の成分数の小さい方を `d` とすると、ビットの伝播部分は O((k + e) ⌈d/64⌉) です。

実戦例：[典型90 059 のコード](../tests/atcoder/typical90_059.cpp)。この問題は DAG ですが、ライブラリは閉路を含む有向グラフにも対応します。

<a name="example-minimum-spanning-tree"></a>

## 最小全域木のコストと採用した辺を求める
```cpp
#include "graph/minimum_spanning_tree.hpp"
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

[典型90 049](../tests/atcoder/typical90_049.cpp) では区間反転を両端の境界2点の XOR 反転に変換します。任意の境界対を反転できることはグラフの連結性と同値なので、必要な操作の最小費用が最小全域木になります。

<a name="example-steiner-tree-costs"></a>

## 指定頂点にあと1点を加える費用を全頂点分求める
`steiner_tree_costs(g, terminals)[v]` は、固定した指定頂点すべてと `v` を結ぶ最小費用です。グラフは重みが非負の無向グラフで、隣接リストの要素は `{行き先, 重み}` です。未到達は -1、指定頂点が空ならすべて 0 です。

```cpp
#include "graph/steiner_tree_costs.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    std::vector<std::vector<std::pair<int, long>>> g{{{1, 2}}, {{0, 2}, {2, 3}}, {{1, 3}}, {}};
    auto costs = steiner_tree_costs(g, {0, 1});
    assert((costs == std::vector<long>{2, 2, 5, -1}));
}
```

[ABC364 G](../tests/atcoder/abc364_g.cpp) は 1 回の呼び出しで全候補の答えが出ます。[ABC395 G](../tests/atcoder/abc395_g.cpp) では片側の頂点を固定して、もう片側の候補を一括処理します。

<a name="example-minimum-steiner-tree"></a>

## 指定頂点だけを最小コストで結ぶ
`minimum_steiner_tree(n, edges, terminals)` は、非負重みの無向グラフで指定頂点をすべて連結する部分木を求めます。指定されていない頂点も使えます。辺は `{u, v, cost}` を 1 回ずつ渡します。戻り値の `cost` は最小コスト、`edge_ids` は入力順の 0 始まりの辺番号です。指定頂点を結べないときは `{-1, {}}`、異なる指定頂点が 0〜1 個なら `{0, {}}` を返します。端子集合の部分集合 DP なので、指定頂点が少ない場合に向きます。

```cpp
#include "graph/minimum_steiner_tree.hpp"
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

<a name="example-max-flow"></a>

## 最大流を求めて最小カットを復元する
`flow(s, t, limit)` はその呼び出しで追加した流量を返します。最大流まで流した後、`min_cut(s)` が真の頂点が最小カットの始点側です。

```cpp
#include "graph/max_flow.hpp"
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

<a name="example-rank-one-bipartite-flow"></a>

## 左右間の容量が積で決まる最大流を求める

`rank_one_bipartite_flow(a, b, u, v)` は、始点から左への容量を `a[i]`、右から終点への容量を `b[j]`、左 i から右 j への容量を `u[i] * v[j]` として最大流量を返します。容量・係数は非負で、係数が 0 の頂点は流れに寄与しません。辺を並べずに4列を渡し、答えは `__int128_t` で受け取れます。

```cpp
#include "graph/rank_one_bipartite_flow.hpp"
#include <cassert>

int main() {
    assert(rank_one_bipartite_flow({8, 10}, {4, 3, 8}, {1, 2}, {1, 2, 3}) == 14);
}
```

左 n 頂点・右 m 頂点で時間 O((n+m) log(n+2))、追加空間 O(n+1) です。[ABC332 G](../tests/atcoder/abc332_g.cpp) では色と箱の番号の積が中間の容量になります。

<a name="example-maximum-weight-closure"></a>

## 依存関係のある項目を選んで利益を最大化する

`maximum_weight_closure(g, weight)` は、辺 u → v を「u を選ぶなら v も選ぶ」とみなし、最大利益と選んだ頂点番号の昇順列を返します。利益を正、費用を負で渡します。循環や多重辺があっても使えます。正の重みの総和は `long` に収めてください。同点なら、最適解すべてに含まれる頂点だけを返します。

```cpp
#include "graph/maximum_weight_closure.hpp"
#include <cassert>
#include <vector>

int main() {
    // 項目 0, 1 はどちらも項目 2 が必要。費用 10 は一度だけ払う。
    auto [profit, chosen] = maximum_weight_closure({{2}, {2}, {}}, {6, 7, -10});
    assert(profit == 3);
    assert((chosen == std::vector<int>{0, 1, 2}));
}
```

[ABC326 G](../tests/atcoder/abc326_g.cpp) では報酬を受け取る実績から、それに必要なスキルレベルへ依存関係を張ります。最大流1回で解き、n 頂点 m 辺で時間 O(n²(n+m))、追加空間 O(n+m) です。

<a name="example-ordered-label-cut"></a>

## 順序付きラベルを最小費用で割り当てる
`OrderedLabelCut(n, k)` は各頂点に 0 以上 k 未満のラベルを付けます。`add_unary` で頂点の費用、`add_pair` で二頂点の費用表、`fix` で固定ラベルを登録し、`solve()` は最小費用とラベル列を返します。二項費用表では、隣接するどの 2×2 でも左上と右下の和が右上と左下の和以下である必要があります（Monge 条件）。各表の最大値と最小値の差を R とすると、単項の R の総和と二項の R の総和の 2 倍を足して `LONG_MAX` 未満なら、容量の範囲に収まります。最小費用は `__int128_t` で返ります。

```cpp
#include "graph/ordered_label_cut.hpp"
#include <cassert>
#include <vector>

int main() {
    OrderedLabelCut cut(2, 2);
    cut.add_unary(0, {0, 3});
    cut.add_unary(1, {4, 0});
    cut.add_pair(0, 1, {{0, 5}, {5, 0}});
    auto [cost, labels] = cut.solve();
    assert(cost == 3 && (labels == std::vector<int>{1, 1}));
}
```

[ABC347 G](../tests/atcoder/abc347_g.cpp) では、隣接マスの値の差の二乗を二項費用にし、盤面の割り当ても復元します。

[ABC193 F](../tests/atcoder/abc193_f.cpp) では格子の市松模様の片側を反転し、異色隣接辺数の最大化を不一致の二項費用 `{{0,1},{1,0}}` の最小化に変えます。既知色を固定して `OrderedLabelCut` を使います。

<a name="example-gomory-hu-tree"></a>

## 全点対の最小カットを一つの木にまとめる

[gomory_hu_tree](../graph/gomory_hu_tree.hpp) に非負容量の無向グラフを渡すと、任意の異なる二頂点の最小カット値を、木のパス上の最小辺重みとして取得できます。パス上の最小重みの辺を1本除くと、元のグラフでの最小カットの分割も復元できます。隣接リストには各無向辺を両方向に加えます。構築に最大流を N−1 回使うため、点対が少なければ直接 `MaxFlow` を使う方が手軽です。問い合わせが多いときは木上のパス最小値をダブリングなどで求めます。

```cpp
#include "graph/gomory_hu_tree.hpp"
#include <algorithm>
#include <cassert>
#include <limits>
#include <utility>
#include <vector>

int main() {
    std::vector<std::vector<std::pair<int, long>>> g{
        {{1, 2}, {2, 1}}, {{0, 2}, {2, 4}}, {{0, 1}, {1, 4}}
    };
    auto tree = gomory_hu_tree(g);
    std::vector<long> cut(3, -1);
    std::vector<int> order{2};
    cut[2] = std::numeric_limits<long>::max();
    for (int i = 0; i < int(order.size()); ++i) {
        int v = order[i];
        for (auto [u, w] : tree[v]) {
            if (cut[u] != -1) continue;
            cut[u] = std::min(cut[v], w);
            order.push_back(u);
        }
    }
    assert(cut[0] == 3 && cut[1] == 5);
}
```

<a name="example-bipartite-matching"></a>

## 二部グラフから重複のない組を最大限選ぶ
左側・右側の頂点はそれぞれ 0 から番号を付けます。左側から右側への隣接リストと右側の頂点数を渡すと、`{左, 右}` の組が左の昇順で返ります。

```cpp
#include "graph/bipartite_matching.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{0, 1}, {0}, {1, 2}};
    auto pairs = bipartite_matching(g, 3);
    assert(pairs.size() == 3 && pairs[0].second == 1);
}
```

<a name="example-bipartite-independent-set"></a>

## 二部グラフの最大独立集合と最小頂点被覆を復元する
`bipartite_independent_set(g, right_size)` で、互いに辺で結ばれていない頂点をできるだけ多く選びます。`bipartite_vertex_cover(g, right_size)` では、各辺の少なくとも一方の端点を含む最小の集合を選びます。どちらも最大マッチングを求めてから復元し、左・右の頂点番号の列をそれぞれ昇順で返します。左右の頂点番号は別々に 0 から始まります。

```cpp
#include "graph/bipartite_independent_set.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{0, 1, 2}};
    auto [l, r] = bipartite_independent_set(g, 3);
    assert(l.empty() && r.size() == 3);
    auto [cl, cr] = bipartite_vertex_cover(g, 3);
    assert(cl.size() == 1 && cl[0] == 0 && cr.empty());
}
```

[ABC445 G](../tests/atcoder/abc445_g.cpp) では、同時に選べないマスを辺で結んで二部グラフにし、最大独立集合を盤面の配置に戻します。

[ABC274 G](../tests/atcoder/abc274_g.cpp) は盤面を横・縦の空き区間に分け、マスを辺とみなすことで、カメラの最小台数を二部グラフの最小頂点被覆に帰着します。

<a name="example-graph-isomorphism"></a>

## グラフの同型判定と頂点の対応
小規模なグラフ向けで、最悪計算時間は O(n! × n² + m) です。有向辺は始点に 1 回、無向辺は両端に 1 回ずつ記録します。自己ループや多重辺の本数も区別します。

```cpp
#include "graph/graph_isomorphism.hpp"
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

<a name="example-tree-isomorphism"></a>

## 根付き木・根なし木・森の同型判定と部分木の分類
重みなし無向木・森を時間 O(n log(n+1))、追加空間 O(n) で比較します。同型なら `p[v]` が `g` の頂点 `v` に対応する `h` の頂点です。

```cpp
#include "graph/tree_isomorphism.hpp"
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

<a name="example-bipartite-coloring"></a>

## 同じ木で二部彩色・直径・部分木サイズを求める
```cpp
#include "graph/bipartite_coloring.hpp"
#include "graph/tree_diameter.hpp"
#include "graph/tree_dp.hpp"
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

[ABC401 F](../tests/atcoder/abc401_f.cpp) は `tree_eccentricities` で両方の木の各頂点から最遠頂点までの距離を求め、`2*max(a,b)=a+b+|a-b|` と重み付き絶対距離和を使って直径の総和を線形時間で求めます。

<a name="example-dijkstra"></a>

## 重み付き木の最短距離と直径
```cpp
#include "graph/dijkstra.hpp"
#include "graph/tree_diameter.hpp"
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

<a name="example-tree-dp"></a>

## すべての頂点から最遠点までの距離を求める（全方位木 DP）
```cpp
#include "graph/tree_dp.hpp"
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

<a name="example-static-top-tree"></a>

## 頂点値を更新しながら木 DP を求める（Static Top Tree）

木の辺と根が固定され、頂点値だけを更新する場合は [static_top_tree.hpp](../graph/static_top_tree.hpp) を使えます。子の寄与のまとめ方と、重い子から親への遷移の合成を定義します。それぞれが O(1) なら、更新と任意の部分木の DP 値の取得は O(log n)、木全体の答えは O(1) です。[ABC351 G のコード](../tests/atcoder/abc351_g.cpp)では、軽い子の積を係数にし、重い子から親への遷移を一次関数にします。根の付け替えや辺の追加・削除には対応しません。

[ARC201 C](../tests/atcoder/arc201_c.cpp) は全単語を Trie にして固定木を作り、部分集合がすべての接頭辞領域を覆う確率の DP を一次式として合成します。単語が有効になるたび、その終端の頂点だけを更新します。

<a name="example-doubling"></a>

## 大きな回数だけ遷移する（ダブリング）
```cpp
#include "algorithm/doubling.hpp"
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

<a name="example-doubling-2"></a>

## 予算内で何歩進めるか（重み付きダブリング）
```cpp
#include "algorithm/doubling.hpp"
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

<a name="example-offline-dynamic-connectivity"></a>

## 辺の追加・削除を挟む連結性の問い合わせ
`query_same`（連結なら 1、非連結なら 0）・`query_size`（成分の頂点数）・`query_count`（成分数）は答えの添字を返します。最後に `solve()` で登録順にまとめて答えを取得します。多重辺と自己ループも使え、`remove_edge` は 1 本だけ削除します。存在しない場合は何もせず `false` を返します。

```cpp
#include "graph/offline_dynamic_connectivity.hpp"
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

<a name="example-min-cost-flow"></a>

## 指定量を最小費用で流す
`add_edge(始点, 終点, 容量, 単価)` で有向辺を登録します。単価が負でも使えますが、容量が正の辺だけでできる負閉路は禁止です。辺の追加は最初の `flow` より前に済ませます。頂点数と辺数の 2 倍は `int`、各容量・単価と返す費用は `long`、費用の積・累積は `__int128_t` に収まることが必要です。

`flow(s, t, limit)` は上限まで**追加で流せた量**とその最小追加費用を返します。指定量が必須なら、流量が `limit` と一致したか確認してください。同じ始点・終点で続けて呼べます。

```cpp
#include "graph/min_cost_flow.hpp"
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

<a name="example-centroid-decomposition"></a>

## 木を重心で分割する
`centroid_decomposition(g)` は無向森の各木を重心分解します。元の頂点番号をそのまま使い、`parent[v]` は重心木での親（根は `-1`）、`depth[v]` はその深さ、`component_size[v]` は分割時の成分の大きさです。各分割で残る成分は半分以下になるため、重心木で祖先をたどる回数は O(log(n+1)) です。構築は非再帰で、時間 O(n log(n+1))、追加空間 O(n) です。

```cpp
#include "graph/centroid_decomposition.hpp"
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

<a name="example-frequency-table-of-tree-distance"></a>

## 木の頂点対を距離ごとに数える
`frequency_table_of_tree_distance(g)` は重みなし無向森の各距離 `d` について、距離が `d` の頂点対 `u < v` の個数を `std::vector<long>` で返します。長さは頂点数 `n` で、別の連結成分に属する対は数えません。重心分解と畳み込みを使い、`n <= 2^23` で時間 O(n log²(n+1))、追加空間 O(n) です。

```cpp
#include "graph/frequency_table_of_tree_distance.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1}, {0, 2, 3}, {1}, {1}};
    auto count = frequency_table_of_tree_distance(g);
    assert((count == std::vector<long>{0, 3, 3, 0}));
}
```

<a name="example-virtual-tree"></a>

## 指定した頂点を結ぶ補助木を作る
`virtual_tree(g, vertices, root)` は無向木の指定頂点とその分岐点だけを残し、経路を圧縮します。`vertex[i]` は元の頂点番号、`parent[i]` は補助木での親の**添字**、`length[i]` は親までの元の辺数です。根では親が `-1`、長さは 0 です。`marked[i]` で指定頂点かどうかが分かります。重複指定は 1 回だけ扱い、空なら空を返します。

```cpp
#include "graph/virtual_tree.hpp"
#include "graph/parent_tree.hpp"
#include <cassert>
#include <numeric>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1, 2}, {0, 3}, {0}, {1}};
    auto a = virtual_tree(g, {2, 3, 3});  // 根は既定で 0
    assert(a.vertex.size() == 3 && a.vertex[0] == 0 && !a.marked[0]);
    // 指定頂点を全て結ぶために必要な元の辺数
    assert(std::accumulate(a.length.begin(), a.length.end(), 0) == 3);

    auto tree = Tree::from_graph(g);
    auto b = virtual_tree(tree, {1, 3});
    assert(b.vertex[0] == 1 && b.parent[1] == 0 && b.length[1] == 1);
}
```

空でない連結な重みなし木の隣接リスト（各辺を両向きに 1 回ずつ登録）なら、`Tree tree(g, root);` または `Tree::from_graph(g, root)` で親配列を用意せずに構築できます。根を省略すると 0 です。親配列や森には従来どおり `Tree(parent)` を使います。[ABC479 E](../tests/atcoder/abc479_e.cpp) のように、辺を切ってできる部分木の根は `tree.edge_to_child(u, v)` で取得できます。

補助木を隣接リストから 1 回だけ作る場合は n 頂点・k 個の指定に対して時間 O(n+k)、追加空間 O(n) です。何度も作る場合は既存の `Tree` を再利用すると、各回の時間は O(k log(k+1) + k log(n+1))、追加空間は O(k) です。`Tree` に森を渡した場合は木ごとに処理されます。

[ABC340 G](../tests/atcoder/abc340_g.cpp) では色ごとに、印を付けた元の頂点と補助頂点を区別しながら部分木を数えます。

[ABC133 F](../tests/atcoder/abc133_f.cpp) では各色の辺を子の部分木区間と色の矩形に変え、`RectangleAddPointGet` で根から各頂点までの同色辺の本数と長さを得ます。LCA との差分で経路の値を集計できます。

<a name="example-root-path-sums"></a>

## 根から各頂点までの値をまとめて足す

`tree.root_path_sums(values)` は、頂点値の配列から根〜各頂点（両端を含む）の和を元の頂点番号順で求めます。親の番号が子より大きくても正しく集計し、森なら木ごとに独立して計算します。長さは頂点数と等しく、加算は結合的・可換で途中の和が要素型に収まる必要があります。時間 O(n)、受け取った配列以外の追加空間 O(1) です。元の配列が不要なら `std::move(values)` で渡せます。

```cpp
#include "graph/parent_tree.hpp"
#include <cassert>
#include <vector>

int main() {
    Tree tree({2, 2, -1, 1});  // 根は頂点 2
    std::vector<long> a{3, -5, 10, 7};
    auto sum = tree.root_path_sums(a);
    assert((sum == std::vector<long>{13, 5, 10, 12}));
}
```

[ABC133 F](../tests/atcoder/abc133_f.cpp) のように、辺の重みをその子に、根に 0 を置けば根からの距離が求まります。[ABC479 E](../tests/atcoder/abc479_e.cpp) では、部分木への加算分をその根に置いておき、最後に根からの和を一度求めることで差分を全頂点に反映します。

<a name="example-block-cut-forest"></a>

## 関節点で分かれるブロックと森を求める
`lowlink` が返す二重辺連結成分と違い、関節点は複数のブロックに属します。`forest` では元の頂点をすべて残し、各ブロックを表す頂点と、そのブロックに属する頂点を辺で結びます。橋も 1 つのブロックです。時間 O(n+m)、追加空間 O(n) です。

```cpp
#include "graph/block_cut_forest.hpp"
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

<a name="example-eulerian-trail"></a>

## 全辺を 1 回ずつ通るオイラー路を復元する
`eulerian_trail(n, edges, directed, start)` は頂点列と入力順の辺 ID 列を返します。既定は無向で始点は自動選択です。隣接リストも渡せますが、入力時の辺 ID が必要な場合は辺の列を使います。時間・追加空間は O(n+m) です。

```cpp
#include "graph/eulerian_trail.hpp"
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

[ABC286 G](../tests/atcoder/abc286_g.cpp) では自由に通れる辺を縮約し、指定された辺だけのオイラー路を判定します。

<a name="example-count-directed-euler-trails"></a>

## 始点・終点を指定して有向オイラー路の個数を数える
`count_directed_euler_trails(g, start, goal)` は、各辺をちょうど1度通る有向路を数えます。平行辺も辺ごとに区別し、閉路の回転も同一視しません。辺が空なら、始点と終点が同じ場合だけ 1 です。既定の法は 998244353 です。

```cpp
#include "graph/count_directed_euler_trails.hpp"
#include <cassert>

int main() {
    // 自己ループ2本の順番は自由。終点への辺は最後に通る。
    assert(count_directed_euler_trails({{0, 0, 1}, {}}, 0, 1) == 2);
}
```

[ABC336 G](../tests/atcoder/abc336_g.cpp) は同じ種類の辺を区別しないので、種類ごとの本数の階乗で割ります。

<a name="example-general-matching"></a>

## 奇閉路のあるグラフで最大マッチングを求める
二部グラフでなくても使えます。無向辺を両端に登録すると、端点を共有しない辺を最大本数だけ返します。単純グラフでの時間は O(n³)、追加空間は O(n) です。左右に分かれている場合は `bipartite_matching` の方が高速です。

```cpp
#include "graph/general_matching.hpp"
#include <cassert>
#include <vector>

int main() {
    // 三角形 0-1-2 に、辺 0-3 を追加。
    std::vector<std::vector<int>> g{{1, 2, 3}, {0, 2}, {0, 1}, {0}};
    auto pairs = general_matching(g);
    assert(pairs.size() == 2);  // (0, 3) と (1, 2)
}
```

<a name="example-two-sat"></a>

## 2-SAT で条件をすべて満たす割り当てを求める
`add_clause(i, f, j, g)` は「`x[i] == f` または `x[j] == g`」を追加します。`answer()` は `satisfiable()` が真を返した後に使います。節を追加したら再判定してください。

複数の条件のうち真になるものが高々 1 個でよければ、`add_at_most_one(conditions)` を使います。`conditions` は `(i, f)` の配列で、各要素は `x[i] == f` を表します。全て偽でも構いません。重複する条件も別々に数えるので、同じ条件を 2 回入れるとその条件は偽に固定されます。空・1 個の配列は何も追加せず、判定結果も無効にしません。

```cpp
#include "graph/two_sat.hpp"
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

```cpp
#include "graph/two_sat.hpp"
#include <cassert>

int main() {
    TwoSat sat(3);
    // x[0] が真、x[1] が偽、x[2] が真という条件のうち高々 1 個。
    sat.add_at_most_one({{0, true}, {1, false}, {2, true}});
    sat.add_clause(0, true, 0, true);  // x[0] を真に固定
    assert(sat.satisfiable());
    assert(sat.answer()[1] && !sat.answer()[2]);
}
```

k 個の条件を追加する時間・追加空間は償却 O(k) です。補助変数を含む変数総数 N、節総数 M に対する判定と復元は O(N+M) です。両 API に渡す添字は `TwoSat(n)` の `[0, n)`、`answer()` の長さも n のままです。

[ABC210 F](../tests/atcoder/abc210_f.cpp) ではカードの各面を素因数分解し、素数ごとに `add_at_most_one` を呼ぶだけで、同じ素数を含む面を同時に選ばないという制約を追加できます。

<a name="example-cartesian-tree"></a>

## 区間の最小要素で再帰的に分割する（Cartesian 木）
各区間で最小値を取る最も左の添字を根とし、その左右を部分木にします。構築時間と空間は O(n) です。空の木の根、存在しない親や子は `-1` です。

```cpp
#include "graph/cartesian_tree.hpp"
#include <cassert>
#include <vector>

int main() {
    auto t = cartesian_tree(std::vector<int>{4, 1, 3, 1, 2});
    assert(t.root == 1);
    assert(t.left[1] == 0 && t.right[1] == 3);
    assert((t.parent == std::vector<int>{1, -1, 3, 1, 3}));
}
```

[ABC213 F](../tests/atcoder/abc213_f.cpp) は接尾辞配列の隣接 LCP の最小値で接尾辞を左右に分け、反復処理で各接尾辞との LCP の和を求めます。

[ABC311 G](../tests/atcoder/abc311_g.cpp) は長方形の上下端を固定し、各列の最小値で Cartesian 木を作ります。部分木の横幅まで広げ、二次元累積和で総和を得ると最小値と総和の積を最大化できます。

<a name="example-small-cycles"></a>

## 三角形の列挙と辺ごとの 4 閉路数
`enumerate_triangles(g, f)` は単純無向グラフの各三角形について、3 頂点を（次数、頂点番号）の昇順で `f` に渡します。`count_four_cycles_per_edge(n, edges)` は各辺を含む 4 頂点の閉路数を入力順に返します。多重辺は別々に数え、自己ループは無視します。どちらもコールバックを除き時間 O(n + m√m)、追加空間 O(n + m) です。

```cpp
#include "graph/small_cycles.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    // 正方形に対角線を 1 本追加。対角線は両方の三角形に入り、4 閉路には入らない。
    std::vector<std::pair<int, int>> edges{{0, 1}, {1, 2}, {2, 3}, {3, 0}, {0, 2}};
    std::vector<std::vector<int>> g(4);
    for (auto [u, v] : edges) {
        g[u].push_back(v);
        g[v].push_back(u);
    }
    int triangles = 0;
    enumerate_triangles(g, [&](int, int, int) { ++triangles; });
    assert(triangles == 2);
    assert((count_four_cycles_per_edge(4, edges) == std::vector<long>{1, 1, 1, 1, 0}));
}
```

<a name="example-count-topological-orders"></a>

## トポロジカル順序の個数を数える
順序を 1 つ得るだけなら `topological_sort`、全通りを数えるなら `count_topological_orders` を使います。頂点数は 20 以下で、個数を `long` で正確に返します。閉路があれば 0、空グラフなら 1 です。

```cpp
#include "graph/count_topological_orders.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{2}, {2}, {3}, {}};
    assert(count_topological_orders(g) == 2);  // 0 と 1 の順序のみ自由
    g[3].push_back(0);
    assert(count_topological_orders(g) == 0);
}
```

<a name="example-dominator-tree"></a>

## 始点から必ず通る頂点を調べる（支配木）
`dominator_tree(g, s)` は有向グラフの支配木の親配列を返します。始点の親は始点自身、到達不能なら `-1` です。到達できる頂点から始点へ親をたどると、全ての経路に共通する頂点が分かります。

```cpp
#include "graph/dominator_tree.hpp"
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

<a name="example-offline-dynamic-bipartiteness"></a>

## 辺の追加・削除を挟んで二部グラフかを調べる
`query_all()` はグラフ全体、`query_component(v)` は頂点 `v` を含む連結成分を対象にします。戻り値は回答の添字です。最後に `solve()` を呼ぶと、二部なら 1、そうでなければ 0 が登録順に並びます。自己ループがある成分は二部ではありません。多重辺は 1 本ずつ削除します。

```cpp
#include "graph/offline_dynamic_bipartiteness.hpp"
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

<a name="example-maximum-independent-set"></a>

## 互いに隣接しない頂点を最多でいくつ選べるか調べる
`maximum_independent_set(g)` は 44 頂点以下の無向グラフから、最大独立集合を 1 つ昇順で返します。辺は片方向だけ記録しても構いません。自己ループがある頂点は選べません。半分全列挙を使い、44 頂点のときの DP 表は 16 MiB です。

```cpp
#include "graph/maximum_independent_set.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1}, {2}, {3}, {4}, {}};
    auto vertices = maximum_independent_set(g);
    assert((vertices == std::vector<int>{0, 2, 4}));
    assert(vertices.size() == 3);
}
```

<a name="example-minimum-arborescence"></a>

## 根から全頂点へ届く有向木のコストを最小化する
`minimum_arborescence(g, root)` は各辺を `{行き先, 重み}` として受け取り、成否と最小コスト（`__int128_t`）を返します。根以外の各頂点に入る辺を 1 本ずつ選びます。負辺や負閉路があっても使え、空グラフや根から届かない頂点がある場合は `{false, 0}` です。

```cpp
#include "graph/minimum_arborescence.hpp"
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

<a name="example-directed-mst"></a>

## 有向最小全域木の親と採用辺を復元する
`directed_mst(g, root)` は、上と同じ入力から最小費用と各頂点の親・辺番号を返します。多重辺も `g[parent[v]][edge_index[v]]` で区別できます。根の親は根自身、根の辺番号は `-1` です。全域木が存在しなければ親配列は空です。時間 O((n+m) log(n+m+2))、追加空間 O(n+m) で、閉路の縮約を繰り返す入力にも向きます。

```cpp
#include "graph/directed_mst.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    std::vector<std::vector<std::pair<int, long>>> g{
        {{1, 9}, {1, 5}, {2, 8}}, {{2, -2}}, {{1, 1}}
    };
    auto [cost, parent, edge_index] = directed_mst(g, 0);
    assert(cost == 3);
    assert((parent == std::vector<int>{0, 0, 1}));
    assert((edge_index == std::vector<int>{-1, 1, 0}));
    assert(directed_mst(g, 1).parent.empty());
}
```

<a name="example-hungarian"></a>

## 費用が最小の割り当てを復元する
`hungarian(cost)` は行と列が重ならないように短い側の全員を対応させ、最小費用（`__int128_t`）と各行に割り当てた列の番号を返します。行の方が多い場合、余った行の番号には `-1` が入ります。費用は負でも構いません。短い側を n、長い側を m とすると、空でない表での時間は O(n²m)、追加空間は O(n+m) です。

```cpp
#include "graph/hungarian.hpp"
#include <cassert>
#include <vector>

int main() {
    auto [cost, col] = hungarian({{4, -2, 1}, {2, 0, 5}});
    assert(cost == 0);
    assert((col == std::vector<int>{1, 0}));
}
```

<a name="example-stable-matching"></a>

## 双方の希望順から安定な組み合わせを求める
`stable_matching(left, right)` は、今の相手より互いを好むペアが残らない組み合わせのうち、左側の各人にとって最も良いものを返します。各行には相手全員の番号を希望順に並べます。同順位はなく、誰と組んでも未成立より良いものとします。左右の人数 n, m が異なっても使え、時間・追加空間は O(nm+n+m) です。

```cpp
#include "graph/stable_matching.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> left{{0, 1}, {0, 1}, {1, 0}};
    std::vector<std::vector<int>> right{{1, 0, 2}, {0, 2, 1}};
    // 左の 2 番は相手がいないので -1。
    assert((stable_matching(left, right) == std::vector<int>{1, 0, -1}));
}
```

<a name="example-classify-msf-edges"></a>

## 最小全域森に必ず使う辺と選択できる辺を区別する
`classify_msf_edges(n, edges)` は無向辺 `{u, v, cost}` を入力順に分類します。`MsfEdge::All` はすべての最小全域森、`Some` は一部の最小全域森に含まれ、`None` はどれにも含まれません。非連結・負の重み・多重辺・自己ループも扱えます。時間 O(n+m log(m+2))、追加空間 O(n+m) です。

```cpp
#include "graph/classify_msf_edges.hpp"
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

<a name="example-dag-longest-paths"></a>

## DAG の最長路と復元
重み付き DAG で始点から全頂点への最長路を求めます。負の重みにも対応し、総距離は符号付き 128 bit です。到達可能な頂点から `parent` をたどれます。始点から届かない閉路も検出します。

```cpp
#include "graph/dag_longest_paths.hpp"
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

[ABC335 E](../tests/atcoder/abc335_e.cpp) では隣接する同値頂点だけ Union-Find で併合し、成分間の辺を値が増える向きに張ります。DAG の最長路の辺数に1を足せば異なる値の種類数になります。

<a name="example-dag-path-cover"></a>

## DAG を最少本数のパスに分ける
`dag_path_cover(g)` は、全頂点がちょうど 1 回ずつ現れる有向パスの組を復元します。孤立点も 1 本のパスです。隣り合う頂点には元のグラフの辺が必要です。閉路があれば失敗し、空グラフなら 0 本で成功します。時間 O((n+m)√n)、追加空間 O(n) です。

```cpp
#include "graph/dag_path_cover.hpp"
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

[ABC374 G](../tests/atcoder/abc374_g.cpp) では元の頂点を複数の経路で使えます。強連結成分を縮約した後、間の成分を飛ばしても元のグラフで移動できるよう、到達可能な組を辺にしてから最小パス被覆を求めます。

<a name="example-maximum-weight-antichain"></a>

## DAG で互いに到達できない頂点を選ぶ
`maximum_weight_antichain(g, weight)` は、選んだどの異なる2頂点間にも有向パスがないように選び、最大の重み和と頂点番号の昇順リストを返します。重みは非負で総和は `long` に収まる必要があります。推移閉包は不要です。

```cpp
#include "graph/maximum_weight_antichain.hpp"
#include <cassert>
#include <vector>

int main() {
    // 0 → 1 → 2。0 と 2 は直接の辺がなくても同時に選べない。
    std::vector<std::vector<int>> g{{1}, {2}, {}, {}};
    auto [value, vertices] = maximum_weight_antichain(g, {5, 2, 4, 3});
    assert(value == 8);
    assert((vertices == std::vector<int>{0, 3}));
}
```

[ABC354 G](../tests/atcoder/abc354_g.cpp) では、部分文字列の関係を辺にして、両立する文字列の重みの総和を最大化します。

[ABC237 Ex](../tests/atcoder/abc237_h.cpp) は回文木の各回文からその内側と最長の真の回文接尾辞に辺を張ります。この DAG の到達関係が回文の包含関係を表し、`maximum_weight_antichain` で互いに含まない最大集合を求められます。

<a name="example-offline-dynamic-component-sum"></a>

## 辺の追加・削除と頂点加算を含む連結成分の総和
`OfflineDynamicComponentSum` に操作を順に登録し、最後に `solve()` でまとめて答えを得ます。初期値と加算値は `long`、総和は `__int128_t` です。同じ辺を複数本追加したとき、`remove_edge` は 1 本だけ削除します。存在しなければ何もせず `false` を返します。

```cpp
#include "graph/offline_dynamic_component_sum.hpp"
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

<a name="example-link-cut-tree"></a>

## 辺をつなぎ替えながらパス上の頂点の積を求める（Link-Cut Tree）
`LinkCutTree<S, op, e>` は、頂点の初期値の配列（またはすべて `e()` で初期化する頂点数）から、辺のない森を作ります。`link(u, v)` は既に連結なら、`cut(u, v)` はその辺がなければ、森を変更せず `false` を返します。`same(u, v)` が真のとき、`prod(u, v)` は **u から v へ** 両端を含む順で `op` を適用するので、一次関数の合成など非可換な演算にも使えます。辺なしの構築は O(n)、無向森の隣接リストと頂点値からの構築は O(n log(n+2))、空間は O(n) です。`get` は O(1)、`set` と辺の操作・連結判定・パス積は償却 O(log n) です。

```cpp
#include "graph/link_cut_tree.hpp"
#include <cassert>
#include <vector>

long op(long x, long y) { return x + y; }
long e() { return 0; }

int main() {
    std::vector<std::vector<int>> g{{1}, {0, 2}, {1}};
    LinkCutTree<long, op, e> tree(g, {2, 3, 5});
    assert(tree.prod(0, 2) == 10);
    tree.cut(1, 2);
    assert(!tree.same(0, 2));
    tree.link(0, 2);
    tree.set(2, tree.get(2) + 1);
    assert(tree.prod(0, 2) == 8);
}
```

<a name="example-lazy-link-cut-tree"></a>

## 辺をつなぎ替えながらパス全体を更新する

[LazyLinkCutTree](../graph/lazy_link_cut_tree.hpp) は、動的な森で `link`・`cut` に加え、`apply(u, v, f)` で両端を含むパスの各頂点に同じ写像を適用できます。`prod(u, v)` は u から v への順で集約します。写像の引数順は遅延セグ木と同じで、`composition(f, g)` は「g を先、f を後」です。無向森の隣接リストと頂点値からの構築は O(n log(n+2))、パス操作・辺の操作は償却 O(log n) です。木の形が変わらないなら、重軽分解と遅延セグ木でも扱えます。

```cpp
#include "graph/lazy_link_cut_tree.hpp"
#include <cassert>
#include <vector>

struct Sum {
    long value;
    int len;
};
struct Affine {
    long a, b;
};
Sum op(Sum x, Sum y) { return {x.value + y.value, x.len + y.len}; }
Sum e() { return {0, 0}; }
Sum map(Affine f, Sum x) { return {f.a * x.value + f.b * x.len, x.len}; }
Affine compose(Affine f, Affine g) { return {f.a * g.a, f.a * g.b + f.b}; }
Affine id() { return {1, 0}; }

int main() {
    std::vector<std::vector<int>> g{{1}, {0, 2}, {1}};
    LazyLinkCutTree<Sum, op, e, Affine, map, compose, id> tree(g, {{2, 1}, {3, 1}, {5, 1}});
    tree.apply(0, 2, {2, 1}); // 5, 7, 11
    tree.apply(2, 1, {1, 3}); // 5, 10, 14
    assert(tree.prod(0, 2).value == 29);
    tree.cut(1, 2);
    tree.link(0, 2);
    assert(tree.prod(0, 2).value == 19);
}
```

<a name="example-tree-distance-range"></a>

## 木の距離区間の集計と加算
辺の重みがすべて 1 の森で、頂点 `v` からの距離が `[l, r)` の頂点を扱います。別の連結成分は対象外です。点加算と距離区間和なら `TreeDistanceRangeSum`、距離区間加算と点取得なら `TreeDistanceRangeAdd` を使います。どちらも重心分解を使い、構築と空間が O(n log n)、更新と問い合わせが O(log² n) です。

```cpp
#include "graph/tree_distance_range.hpp"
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

<a name="example-hld-edge-path-sum"></a>

## 辺の重みを更新して木の経路和を求める

無向木の隣接リストがあれば、`HeavyLightDecomposition hld(g);` または `auto hld = HeavyLightDecomposition::from_graph(g);` で構築直後から問い合わせできます。根は既定で 0、第 2 引数で指定できます。入力が 1-indexed なら、`utility/input.hpp` の `read_graph(n, n - 1)` と組み合わせられます。

```cpp
HeavyLightDecomposition hld(read_graph(n, n - 1));
```

既存の `HeavyLightDecomposition hld(n);` に `add_edge(u, v)` で辺を加えて `build(root)` する方法も使えます。隣接リストは非空の無向連結木で、両向きの辺を 1 回ずつ含む 0-indexed の表とします。どちらの構築方法でも根を変えて `build(root)` し直せますが、区間・頂点の位置も変わるので、連携するセグメント木などは並べ直してください。

頂点番号順の配列 `a` を部分木の区間和に使うなら、`FenwickTree<long> ft(hld.reorder(a));` で重軽分解の順に並べて構築できます。[部分木和の例](../tests/library_checker/vertex_add_subtree_sum.cpp)では、この並べ替えが O(n) です。並び順だけなら [ABC337 G](../tests/atcoder/abc337_g.cpp) のように `hld.order()` を参照できます。`hld.order()[hld.index(v)] == v` が成り立ちます。

辺の重みは子側の頂点の位置 `hld.index(hld.edge_to_child(u, v))` に置きます。その位置を一点更新し、`path_query(u, v, true, ...)` が渡す半開区間の和を足します。`true` は共通祖先に入る辺を除く指定です。同じ頂点間の経路和は 0 です。[ABC294 G の全体コード](../tests/atcoder/abc294_g.cpp)も参照してください。

HLD は再帰を使わずに構築します。20 万頂点の一本道でも、スタック容量を増やさずに動くことを回帰テストで確認しています。

```cpp
#include "data_structure/segtree/segtree.hpp"
#include "graph/heavy_light_decomposition.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1, 2}, {0}, {0}};
    auto hld = HeavyLightDecomposition::from_graph(g);

    const int a = hld.index(hld.edge_to_child(0, 1));
    const int b = hld.index(hld.edge_to_child(0, 2));
    auto weights = std::vector<long>(3);
    weights[a] = 4;
    weights[b] = 7;
    RangeSum<long> seg(weights);
    auto path_sum = [&](int u, int v) {
        long sum = 0;
        hld.path_query(u, v, true, [&](int l, int r) { sum += seg.prod(l, r); });
        return sum;
    };
    assert(path_sum(1, 2) == 11);
    assert(path_sum(1, 1) == 0);
    seg.set(b, 2);
    assert(path_sum(1, 2) == 6);
}
```

<a name="example-st-numbering"></a>

## 始点と終点を指定して無向グラフを DAG にする
`st_numbering(g, s, t)` は頂点列ではなく、頂点 `v` ごとの順位 `p[v]` を返します。各辺を順位の小さい側から大きい側に向けると、どの頂点も何らかの `s` から `t` へのパス上にあります。直接の辺 `s–t` は不要です。時間 O(n+m)、追加空間 O(n)。

```cpp
#include "graph/st_numbering.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1, 2}, {0, 3}, {0, 3}, {1, 2}};
    auto [ok, p] = st_numbering(g, 0, 3);
    assert(ok && p[0] == 0 && p[3] == 3);
    // 0→1→3 と 0→2→3 の 2 経路に分かれる。1 と 2 の前後は問わない。
    std::vector<std::vector<int>> path{{1}, {0, 2}, {1}};
    assert(!st_numbering(path, 0, 1).first);  // 末端 2 を通って 1 に着くことはできない
}
```

<a name="example-enumerate-cliques"></a>

## 空でないクリークの列挙
`enumerate_cliques(g, f)` は単純無向グラフの空でないクリークを、極大でないものや孤立点 1 個も含めて 1 回ずつ列挙します。各クリーク内の頂点は（次数、頂点番号）の昇順です。後で使う場合は `f` の中でコピーしてください。非空クリーク数を K として、`f` を除き時間 O(n + m + K√m)、追加空間 O(n + m) です。完全グラフでは K が指数的に増えます。

```cpp
#include "graph/enumerate_cliques.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1, 2}, {0, 2}, {0, 1}, {}};
    std::vector<int> count(5);
    enumerate_cliques(g, [&](const std::vector<int>& clique) {
        ++count[clique.size()];
    });
    // 三角形と孤立点。1 頂点が 4 個、辺が 3 本、三角形が 1 個。
    assert((count == std::vector<int>{0, 4, 3, 1, 0}));
}
```

<a name="example-chordal-graph-recognition"></a>

## 弦グラフを判定し、完全消去順序または誘導閉路を得る
`chordal_graph_recognition(g)` は単純無向グラフ（非連結可）を最大濃度探索（MCS）で判定します。弦グラフなら各頂点の後方の隣接頂点がクリークになる順序を、そうでなければ長さ 4 以上の弦のない閉路を返します。どちらも頂点番号の列で、閉路の始点は末尾に重ねません。時間・追加空間 O(n+m)。

```cpp
#include "graph/chordal_graph_recognition.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1, 3}, {0, 2}, {1, 3}, {2, 0}};
    auto [ok, cycle] = chordal_graph_recognition(g);
    assert(!ok && cycle.size() == 4);  // 四角形には弦がない
    g[0].push_back(2);
    g[2].push_back(0);
    auto [chordal, order] = chordal_graph_recognition(g);
    assert(chordal && order.size() == 4);
    assert(order[0] == 1 || order[0] == 3);  // 最初に消せるのは、隣の 2 頂点が結ばれた頂点
}
```

<a name="example-root-path-affine-sum"></a>

## 固定根への関数合成の総和を更新する
`RootPathAffineSum<T>(values, edges, root = 0)` は、各頂点の値に **その頂点から根へ進む順** で辺の関数を適用し、根自身の値も含めて全頂点分を足します。
無向辺 `{u, v, b, c}` は `x ↦ b*x+c` を表し、端点の順序は問いません。傾き `b` は更新後も逆元が必要です（素数法なら 0 以外）。
構築時間・空間は O(n)、頂点・辺の更新は O(log(n+1))（辺は別途除算 1 回）、総和は O(1) です。

```cpp
#include "graph/root_path_affine_sum.hpp"
#include "math/modint.hpp"
#include <cassert>

int main() {
    RootPathAffineSum<mint> tree({1, 2, 4}, {{1, 0, 2, 1}, {1, 2, 3, 5}});
    assert(tree.sum() == 41);  // 1 + (2*2+1) + (2*(3*4+5)+1)
    tree.set_edge(0, 4, 0);    // 辺配列の 0 番を x ↦ 4*x に変更
    tree.set_vertex(2, 0);
    assert(tree.sum() == 29);  // 1 + 4*2 + 4*(3*0+5)
}
```

<a name="example-bipartite-edge-coloring"></a>

## 二部グラフの辺を最小限の色で塗り分ける
左の選手と右の選手の対戦を、誰も同時に 2 試合に出ないように時間帯に分けます。必要な時間帯数は最多出場選手の試合数（最大次数）と一致します。同じ組の再戦も別の辺として渡せます。

```cpp
#include "graph/bipartite_edge_coloring.hpp"
#include <cassert>

int main() {
    auto [k, c] = bipartite_edge_coloring(2, 2, {{0, 0}, {0, 1}, {1, 1}, {0, 0}});
    assert(k == 3);
    assert(c[0] != c[1] && c[0] != c[3] && c[1] != c[3]);  // 左の選手 0
    assert(c[1] != c[2]);                                  // 右の選手 1
}
```

左右の頂点はそれぞれ 0 始まりで、色は入力順に `[0, k)` で返ります。左から右への隣接リストなら `bipartite_edge_coloring(g, right_size)` と呼び、左の頂点番号順・各行の記録順に色を受け取ります。

[ABC317 G](../tests/atcoder/abc317_g.cpp) では行番号と値を結ぶ辺として各マスを表し、割り当てられた色を移動先の列に使います。

<a name="example-tree-minimum-inversions"></a>

## 根付き木の重み付き転倒数を最小化する
親を子より先に並べる制約のもと、先に置く頂点 `u` と後に置く頂点 `v` の全組で `d[u] * c[v]` の総和を最小化します。`parent` は根だけを `-1` とし、`c, d` は非負です。各総和と最小値が `long` に収まる範囲で使えます。時間 O(n log(n+1))、追加空間 O(n) です。

```cpp
#include "graph/tree_minimum_inversions.hpp"
#include <cassert>
#include <vector>

int main() {
    auto [cost, order] = tree_minimum_inversions({-1, 0, 0, 1}, {0, 0, 1, 10}, {0, 2, 1, 0});
    assert(cost == 22);  // 頂点 3 の寄与が 20、頂点 2 の寄与が 2
    assert((order == std::vector{0, 1, 3, 2}));
}
```

<a name="example-chromatic-number"></a>

## 隣り合う頂点を異なる色で塗る最小色数を求める
`chromatic_number(g)` は 20 頂点以下の無向グラフの彩色数を厳密に求めます。片方向の記録や多重辺も使えます。頂点がなければ 0、自己ループがあれば -1 です。独立集合の数と包除原理を使い、時間 O(m + n 2ⁿ)、追加空間 O(2ⁿ) です。

```cpp
#include "graph/chromatic_number.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1}, {2}, {3}, {4}, {0}};
    assert(chromatic_number(g) == 3);  // 奇数長の閉路
    g[4].clear();
    assert(chromatic_number(g) == 2);  // パス
}
```

<a name="example-three-edge-connected-components"></a>

## 2 辺まで消しても離れない頂点をまとめる（三辺連結成分）
```cpp
#include "graph/three_edge_connected_components.hpp"
#include <algorithm>
#include <cassert>
#include <vector>

int main() {
    // 0 と 1 の間には、直接・2 経由・3 経由の辺を共有しない 3 本のパスがある。
    std::vector<std::vector<int>> g{{1, 2, 3}, {0, 2, 3}, {0, 1}, {0, 1}};
    auto groups = three_edge_connected_components(g);
    std::sort(groups.begin(), groups.end());  // 成分の順序は不定
    assert((groups == std::vector<std::vector<int>>{{0, 1}, {2}, {3}}));
}
```

<a name="example-incremental-scc"></a>

## 辺の追加で強連結成分が合流する時刻を求める
辺を追加する順序が決まっているときに使います。返り値の `time[i]` は、辺 `i` が存在し、両端が同じ強連結成分になる最初の時刻です。辺を追加する前から両端が同じ成分なら `i`、最後まで別なら `-1` です。

```cpp
#include "graph/incremental_scc.hpp"
#include "data_structure/unionfind/unionfind.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    std::vector<std::pair<int, int>> edges{{0, 1}, {1, 2}, {1, 0}, {2, 0}, {0, 2}, {2, 3}};
    auto time = incremental_scc(4, edges);
    assert((time == std::vector{2, 3, 2, 3, 4, -1}));
    int m = int(edges.size());
    std::vector<std::vector<int>> at(m);
    for (int i = 0; i < m; ++i)
        if (time[i] != -1) at[time[i]].push_back(i);

    UnionFind uf(4);
    std::vector<int> count;
    for (int t = 0; t < m; ++t) {
        for (int i : at[t]) uf.merge(edges[i].first, edges[i].second);
        count.push_back(uf.count());  // 辺 t を追加した直後の強連結成分数
    }
    assert((count == std::vector{4, 4, 3, 2, 2, 2}));
}
```

<a name="example-minimum-diameter-spanning-tree"></a>

## 最小直径全域木の直径と採用辺を求める
`minimum_diameter_spanning_tree(n, edges)` は辺の総和ではなく、木の中で最も遠い 2 頂点の距離を最小化します。非負重みの無向辺 `{u, v, cost}` を 1 本ずつ渡すと、最小直径 `diameter` と採用した入力辺の 0 始まりの番号 `edge_ids` が得られます。多重辺・自己ループも扱えます。非連結なら `{-1, {}}`、0〜1 頂点なら `{0, {}}` です。

全点対の最短距離を使い、頂点だけでなく辺の途中も中心の候補にします。最小直径は `long` に収まることが前提です。時間 O(n(n+m) log(n+m+2))、追加空間 O(n²+m) です。

```cpp
#include "graph/minimum_diameter_spanning_tree.hpp"
#include <algorithm>
#include <cassert>
#include <tuple>
#include <vector>

int main() {
    // 重み 2 の 3 辺だけを採ると総和は最小だが、直径は 6。
    std::vector<std::tuple<int, int, long>> edges{
        {0, 1, 2}, {1, 2, 2}, {2, 3, 2}, {1, 3, 3}
    };
    auto [diameter, ids] = minimum_diameter_spanning_tree(4, edges);
    assert(diameter == 5);
    std::sort(ids.begin(), ids.end());
    assert((ids == std::vector<int>{0, 1, 3}));
}
```

<a name="example-chromatic-polynomial"></a>

## 色数を変えたときの塗り分け方を数える（彩色多項式）

`chromatic_polynomial<T>(g)` は、隣り合う頂点が異なる色になるように x 色から選んで塗る方法の数を、定数項から n 次までの係数で返します。全色を使う必要はありません。必要な色数の最小値だけを求めるなら [彩色数](#example-chromatic-number) を使えます。

頂点数は 0〜20、係数型には 1 から n までの逆元を持つ `mint` などを使います。辺は片方向の記録でもよく、多重辺は 1 本と同じです。自己ループがあれば全係数が 0、頂点がなければ定数 1 です。

```cpp
#include "graph/chromatic_polynomial.hpp"
#include "math/modint.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1}, {2}, {0}};
    auto p = chromatic_polynomial<mint>(g);
    assert((p == std::vector<mint>{0, 2, -3, 1}));  // 三角形では x(x-1)(x-2)
    mint ways = 0;
    for (int i = 3; i >= 0; --i) ways = ways * 4 + p[i];
    assert(ways == 24);  // 4 色から選ぶ場合
}
```

<a name="example-tree-decomposition-width-2"></a>

## 木幅が 2 以下か判定して木分解を求める
`tree_decomposition_width_2(g)` は無向グラフの各辺を両端に記録して使います。自己辺や重複辺は無視します。木幅が 2 以下なら、最小幅と、最大 3 頂点ずつの集合（バッグ）をつないだ木を返します。各辺の両端はどこかのバッグに同居し、ある頂点を含むバッグは連結です。木幅が 3 以上なら幅は `-1`、空グラフなら `0` で、どちらも配列は空です。

バッグは 1 頂点につき 1 つで、`bags[i][0]` がその時点で消去する頂点です。根の親は `-1`、それ以外は `parent[i] > i` なので、木 DP では添字の昇順が子から親への処理順になります。非連結でも 1 本の木を返します。時間 O((n+m) log(n+2))、追加空間 O(n+m)。

```cpp
#include "graph/tree_decomposition_width_2.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1, 3}, {0, 2}, {1, 3}, {0, 2}};  // 4 頂点の閉路
    auto [width, bags, parent] = tree_decomposition_width_2(g);
    assert(width == 2 && bags.size() == 4 && parent.back() == -1);
    std::vector<int> size(4, 1);
    for (int i = 0; i < 3; ++i) size[parent[i]] += size[i];
    assert(size.back() == 4);
    // 対角線を 2 本とも加えると K4 になり、幅 2 では分解できない。
    for (int i = 0; i < 4; ++i) g[i].push_back((i + 2) % 4);
    assert(tree_decomposition_width_2(g).width == -1);
}
```

<a name="example-min-cost-b-flow"></a>

## 上下限と需給を指定して総費用を最小化する（最小費用 b フロー）
`min_cost_b_flow(b, edges)` は各頂点の「流出量 − 流入量」を `b[v]` にします。正なら供給、負なら需要です。辺は `{始点, 終点, 下限, 上限, 単価}` で、負の下限や負閉路も扱えます。条件を満たせなければ `ok == false`、満たせれば最小費用 `cost`（`__int128_t`）、入力順の流量 `flow`、頂点ごとの双対変数 `potential` を返します。

```cpp
#include "graph/min_cost_b_flow.hpp"
#include <cassert>
#include <vector>

int main() {
    // 0 から 1 へ正味 2 単位。さらに 1 単位を往復させると費用が 1 減る。
    std::vector<MinCostBFlowEdge> edges{{0, 1, 1, 3, 4}, {1, 0, 0, 2, -5}};
    auto [ok, ans] = min_cost_b_flow({2, -2}, edges);
    assert(ok && ans.cost == 7);
    assert((ans.flow == std::vector<long>{3, 1}));
    assert(ans.potential[1] - ans.potential[0] == 5);
    assert(!min_cost_b_flow({4, -4}, edges).first);
}
```

負閉路がなく、単一の始点と終点の間で下限なしに流すなら [MinCostFlow](#example-min-cost-flow) が使えます。

<a name="example-common-interval-decomposition-tree"></a>

## 順列から強区間の包含木を作る
順列の位置区間 `[l, r)` の値を並べ替えて連続整数にできるとき、これを共通区間と呼びます。ほかのどの共通区間に対しても、交わらないか一方が他方を含むものを強区間と呼びます。`common_interval_decomposition_tree(p)` は `[0, n)` の順列から強区間の包含木を作り、親を先に、子を左から順に訪ねる行きがけ順で返します。空なら空配列です。

`linear` が真なら、連続する子をいくつまとめても共通区間になります。葉も真で、偽の頂点は prime です。再帰を使わず、時間 O(n log(n+1))、空間 O(n) で構築します。

```cpp
#include "graph/common_interval_decomposition_tree.hpp"
#include <cassert>

int main() {
    auto tree = common_interval_decomposition_tree({1, 3, 0, 2, 4});
    // 根の子は [0, 4) と [4, 5)。左の子では先頭 2 要素 {1, 3} が連続しない。
    assert(tree.size() == 7);
    assert(tree[0].parent == -1 && tree[0].linear);
    assert(tree[1].parent == 0 && tree[1].l == 0 && tree[1].r == 4 && !tree[1].linear);
    assert(tree[6].parent == 0 && tree[6].l == 4 && tree[6].r == 5);
}
```

<a name="example-euler-tour-tree"></a>

## 辺をつなぎ替えながら部分木に加算し、総和を求める（Euler Tour Tree）
`EulerTourTree` は頂点の初期値から辺のない森を作ります。`subtree_add(v, p, delta)` と `subtree_sum(v, p)` は、現在の辺 `{v, p}` を外したときの **v 側**（v 自身を含む）を対象にします。根は固定せず、引数を逆にすれば反対側を扱えます。

初期値と加算値は `long` で負でもよく、`get(v)` と部分木和は `__int128_t` を返します。`same(u, v)` は連結判定です。`link(u, v)` は既に連結なら、`cut(u, v)` は辺がなければ、変更せず `false` を返します。辺なしの構築は O(n)、無向森の隣接リストと頂点値からの構築は O(n log(n+2))、空間は O(n)、各操作は償却 O(log(n+2)) です。

```cpp
#include "graph/euler_tour_tree.hpp"
#include <cassert>

int main() {
    EulerTourTree tree({{1}, {0, 2, 3}, {1}, {1}}, {2, 3, 5, 7});
    tree.subtree_add(1, 0, -1); // 頂点 1, 2, 3 に加算
    assert(tree.subtree_sum(1, 0) == 12);
    assert(tree.subtree_sum(0, 1) == 2);
    tree.cut(1, 3);
    tree.link(0, 3);
    assert(tree.subtree_sum(0, 1) == 8);
}
```

<a name="example-tree-path-affine-sum"></a>

## 根を毎回選んでパス上の関数合成の総和を求める
`TreePathAffineSum<T>::sum(r)` は、各頂点の値に **その頂点から r へ進む順** で辺の関数を適用して足します。頂点 `r` 自身の値も含みます。
無向辺の `{u, v, b, c}` はどちら向きにも `x ↦ b*x+c` を適用します。木の形は固定で、傾き `b` が 0 でも使えます。

```cpp
#include "graph/tree_path_affine_sum.hpp"
#include <cassert>

int main() {
    TreePathAffineSum<long> tree({1, 2, 4}, {{1, 0, 2, 1}, {1, 2, 3, 5}});
    assert(tree.sum(0) == 41);  // 1 + (2*2+1) + (2*(3*4+5)+1)
    assert(tree.sum(2) == 29);  // (3*(2*1+1)+5) + (3*2+5) + 4
    tree.set_edge(1, 0, 7);     // 辺配列の 1 番を定数関数に変更
    tree.set_vertex(0, 10);
    assert(tree.sum(0) == 30 && tree.sum(2) == 18);
}
```

構築 O(n log(n+1))、頂点・辺の更新と総和の取得は各 O(log(n+1))、空間 O(n) です。
根が固定で全ての傾きに逆元があるなら、[固定根版](#example-root-path-affine-sum) は総和を O(1) で取得できます。

<a name="example-general-weighted-matching"></a>

## 辺数ではなく重みの総和を最大にする
`general_weighted_matching(g)` は二部グラフでなくても使えます。戻り値は最大の重み和（`__int128_t`）と、採用した辺の端点 `(u, v)`（`u < v`、`u` の昇順）です。片方向の登録でもよく、多重辺は最も重いものを使います。自己ループと重み 0 以下の辺は選びません。時間 O(n³+m)、追加空間 O(n²) です。

```cpp
#include "graph/general_weighted_matching.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    std::vector<std::vector<std::pair<int, long>>> g(4);
    g[0] = {{1, 12}, {2, 5}};
    g[1] = {{2, 4}, {3, 6}};
    auto [weight, pairs] = general_weighted_matching(g);
    // (0, 2) と (1, 3) の計 11 より、(0, 1) だけで 12 の方が大きい。
    assert(weight == 12 && pairs.size() == 1);
    assert((pairs[0] == std::pair{0, 1}));
}
```

<a name="example-dynamic-star-min-cut"></a>

## 中心から伸びる辺の重みを変更して全域最小カットを求める
`DynamicStarMinCut(g, a)` は無向グラフ `g` に新しい中心を 1 頂点加え、元の各頂点 `v` と中心の間に重み `a[v]` の辺を張ります。`set(v, w)` でこの辺の重みを `w` に変更できます。固定辺は両方向に登録します。すべての重みは非負、総和は `long` の最大値の 1/4 未満にしてください。

```cpp
#include "graph/dynamic_star_min_cut.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    std::vector<std::vector<std::pair<int, long>>> g{
        {{1, 5}}, {{0, 5}, {2, 1}}, {{1, 1}}
    };
    DynamicStarMinCut cut(g, {0, 0, 100});
    assert(cut.min_cut() == 1);  // 頂点 0, 1 をまとめて切り離す
    cut.set(0, 8);
    assert(cut.get(0) == 8);
    assert(cut.min_cut() == 6);  // 今度は頂点 1 だけを切り離す
}
```

中心を含まない側を X とすると、カットの重みは固定辺のカットと X に属する頂点の中心辺の和です。[最小次数順の最後の 2 頂点](https://www.amp.i.kyoto-u.ac.jp/tecrep/ps_file/2007/2007-006.pdf) を分ける X は、X 内のいずれかの単点カット以上の重みになるので、この 2 頂点を縮約できます。両端の次数の半分以上を占める辺や、次数の大きい順で 2 番目の値以上の重みを持つ辺は、優先して縮約します。縮約木の各頂点を候補にすれば十分なので、更新は葉から根へのパス加算に帰着します。構築 O(n(n+m) log(n+1))、更新 O(log²(n+1))、最小値の取得 O(1)、追加空間 O(n) です。

<a name="example-range-edge-graph"></a>

## 区間どうしに辺を張って最短路を求める

[RangeEdgeGraph](../graph/range_edge_graph.hpp) は、頂点の半開区間 `[l, r)` を指定して、点から区間・区間から点・区間から区間への有向辺をまとめて登録します。元の頂点番号は `[0, n)` のまま。非負のコストは元の一辺と同じく一度だけかかり、補助頂点を含む隣接リストは既存の Dijkstra にそのまま渡せます。

```cpp
#include "graph/dijkstra.hpp"
#include "graph/range_edge_graph.hpp"
#include <cassert>

int main() {
    RangeEdgeGraph g(7);
    g.add_point_to_range(0, 1, 3, 4);     // 0 → 1 または 2
    g.add_range_to_range(1, 3, 3, 5, 2); // 1・2 → 3・4
    g.add_range_to_point(3, 5, 6, 1);    // 3 または 4 → 6
    auto dist = dijkstra(g.graph(), 0);
    assert(dist[6] == 7 && dist[5] == -1);
}
```

各追加は O(log(n+2)) で、直接の一点間の辺は償却 O(1) です。最短路の経路を復元する場合は補助頂点が含まれるので、元の頂点だけが必要なら `[0, n)` 以外を除きます。[日経2019-2 予選 D の使用例](../tests/atcoder/nikkei2019_2_qual_d.cpp)は、同じ区間から同じ区間に辺を張って、その区間内の全点対を結びます。

<a name="example-time-dependent-dijkstra"></a>

## 待機込みで最も早く着く時刻を求める

[time_dependent_dijkstra](../graph/time_dependent_dijkstra.hpp) は、頂点に着いた時刻と辺の情報を受け、待機も含めてその辺を渡った先に着ける最早時刻を計算する関数を渡します。各辺で現在より前には着かず、出発元の時刻が遅くなるほど最早到着時刻が早まらないことが前提です。辺が通れないときは `-1` を返し、無限大として扱います。結果は経過時間ではなく絶対時刻で、到達不能や `long` の上限を超える到着は `-1` です。

```cpp
#include "graph/time_dependent_dijkstra.hpp"
#include <cassert>
#include <cstdint>
#include <utility>
#include <vector>

int main() {
    // 0 → 1 の列車は3刻みで出発し、乗車時間は2。頂点2は到達不能。
    std::vector<std::vector<std::pair<int, int>>> g(3);
    g[0].emplace_back(1, 3);
    auto dist = time_dependent_dijkstra(g, 0, [](long t, int period) -> __int128_t {
        long wait = (period - t % period) % period;
        return __int128_t(t) + wait + 2;
    }, 5);
    assert(dist[0] == 5 && dist[1] == 8 && dist[2] == -1);
}
```

[ABC192 E](../tests/atcoder/abc192_e.cpp) では次の出発時刻まで待ちます。[ABC204 E](../tests/atcoder/abc204_e.cpp) ではすぐ出るのが最善とは限らないため、辺ごとに待機を含めた最早到着を計算して渡します。加算で `long` を超え得るコールバックは、演算前に `__int128_t` に広げます。

<a name="example-tree-path-mo"></a>

## 木のパスを Mo 法でまとめて処理する

[tree_mo](../graph/tree_mo.hpp) は、無向木の静的なパス質問を、両端を含む頂点集合の追加・削除だけで処理します。最初は空の状態にし、`add(v)` と `remove(v)` で現在の集計を更新します。`report(i)` の i は元の質問番号なので、答えはその添字に保存します。頂点を訪ねる順番はパス順とは限らず、順番に依存しない集計に使います。頂点数 n、質問数 q、各コールバック O(1) なら、時間 O(n√q + q log(n+q+1))、追加空間 O(n+q) です。終了時に集計は空へ戻しません。

```cpp
#include "graph/tree_mo.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    std::vector<std::vector<int>> g{{1}, {0, 2}, {1}};
    std::vector<std::pair<int, int>> queries{{0, 2}, {1, 1}};
    std::vector<int> ans(queries.size());
    int sum = 0;
    tree_mo(g, queries, [&](int v) { sum += v + 1; },
            [&](int v) { sum -= v + 1; }, [&](int i) { ans[i] = sum; });
    assert(ans[0] == 6 && ans[1] == 2);
}
```

[ABC477 G の使用例](../tests/atcoder/abc477_g.cpp)では、各値の出現回数を更新しながら、出現回数が指定範囲に入る値の個数を答えます。

<a name="example-different-color-dijkstra"></a>

## 自分と異なる分類の始点からの距離

`different_color_dijkstra(g, starts, color)` は、各頂点 `v` に対し `color[v]` と異なる色の始点から `v` への最短距離を返します。有向辺では始点から到着頂点への向きです。到達不能、または最短距離が `long` に収まらない場合は `-1` です。

```cpp
#include "graph/different_color_dijkstra.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    std::vector<std::vector<std::pair<int, long>>> g{
        {{2, 2}}, {{2, 5}}, {{3, 1}}, {}
    };
    auto d = different_color_dijkstra(g, {0, 1}, {0, 1, 0, 1});
    assert(d[0] == -1 && d[1] == -1);
    assert(d[2] == 5 && d[3] == 3);
}
```

実戦例：[ABC245 G のコード](../tests/atcoder/abc245_g.cpp)。

<a name="example-dsu-on-tree"></a>

## 各部分木の最頻色を求める（DSU on Tree）

`dsu_on_tree(g, add, remove, report, root)` は、根を指定した木の**各頂点の部分木**を集計します。空の状態から `add(v)` と `remove(v)` で頂点を出し入れし、`report(v)` の時点には頂点 `v` の部分木だけが入っています。集計は追加順に依存しないものとします。削除は空になるまでまとまって行われるので、削除中の集計結果は求め直さなくて構いません。実行後の状態も空に戻ります。

各操作が O(1) なら時間 O(n log(n + 1))、追加空間 O(n) です。頂点の出し入れは再帰を使いません。任意の **パス** を集計したい場合は [木上 Mo](#example-tree-path-mo) のほうが向いています。

実戦例：[Codeforces 600E](https://codeforces.com/problemset/problem/600/E)。部分木ごとに最多回現れる色をすべて足します。

```cpp
#include "graph/dsu_on_tree.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> color(n);
    for (int& c : color) std::cin >> c;
    std::vector<std::vector<int>> g(n);
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        --u;
        --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    std::vector<int> count(n + 1);
    std::vector<long> ans(n);
    int best = 0;
    long sum = 0;
    auto add = [&](int v) {
        int c = color[v];
        if (++count[c] > best) {
            best = count[c];
            sum = 0;
        }
        if (count[c] == best) sum += c;
    };
    auto remove = [&](int v) {
        // 削除が始まると必ず空になる。途中の最頻色は求め直さなくてよい。
        --count[color[v]];
        best = 0;
        sum = 0;
    };
    dsu_on_tree(g, add, remove, [&](int v) { ans[v] = sum; });
    for (int v = 0; v < n; ++v) std::cout << ans[v] << (v + 1 == n ? '\n' : ' ');
}
```
