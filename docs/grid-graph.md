# 格子グラフ

[トップ](../README.md) · [ヘッダ・機能一覧](library-index.md#section-grid-graph)

[機能一覧](library-index.md#section-grid-graph)にある個別ヘッダを 1 つ読み込むと、必要な型も一緒に使えます。まとめて使う場合は従来どおり [grid_graph/grid.hpp](../grid_graph/grid.hpp) を読み込みます。

入力が `std::vector<std::string> rows` なら `Grid g(rows);`、[utility/input.hpp](../utility/input.hpp) で H 行読むなら `Grid g(read_vec<std::string>(H));` と書けます。

矩形内の文字数を調べるなら [`PrefixSum2D`](../grid_graph/prefix_sum_2d.hpp) に `PrefixSum2D black(rows, 'B');` と渡すと、すぐに `black.sum(r1, c1, r2, c2)` を使えます。[ABC331 D](../tests/atcoder/abc331_d.cpp) のような周期盤面にも対応します。`Grid<T>` でも `PrefixSum2D walls(g, '#');` のように一致する値を指定できます。

各マスを計算してから集計するときは `PrefixSum2D sum(h, w, [&](int r, int c) { return a[r][c] > 0; });` と書けます。関数は行優先で各マスにつき 1 回だけ呼びます。[ABC434 D](../tests/atcoder/abc434_d.cpp) では、雲が 1 枚だけ重なるマスを数えます。

座標 `GridPos` は 0 始まりの `std::pair<int, int>`（行、列）です。`g[p]`、`g(r, c)`、`g[r][c]` で同じマスを参照・更新できます。既定は上下左右の 4 近傍で、`<8>` を付けると斜めにも移動できます。斜め移動の際に両脇の壁は調べません。

<details>
<summary>このページの使用例</summary>

- [迷路の最短経路を移動文字列にする](#example-bfs)
- [複数の始点からの距離と連結成分](#example-bfs-2)
- [指定歩数以内に到達できるマスを調べる](#example-bfs-within)
- [1 手で最大 K マス直進する](#example-grid-stride-bfs)
- [周囲に接している連結成分を調べる](#example-adjacent-ids)
- [壁を壊す回数や移動費用を最小化する](#example-bfs-3)
- [隣接リストに変換してワープ辺を足す](#example-to-graph)

- [壁だけを与えて広いグリッドの連結成分を数える](#example-sparse-grid-components)

</details>

<a name="example-bfs"></a>

## 迷路の最短経路を移動文字列にする
文字盤面では `#` が壁です。別の文字を壁にするには `grid_bfs(g, s, 'X')` と書きます。`find` は行優先で最初の座標を返し、見つからなければ `{-1, -1}` を返します。探索の始点と終点には盤内の座標を渡してください。

```cpp
#include "grid_graph/bfs.hpp"
#include <cassert>

int main() {
    Grid g{"S#G", "..."};
    auto s = g.find('S'), t = g.find('G');
    auto dist = grid_bfs(g, s);
    assert(dist[t] == 4 && dist(0, 1) == -1);
    auto path = grid_bfs_path(g, s, t);
    assert(grid_path_string(path) == "DRRU");
    assert(grid_bfs<8>(g, s)[t] == 2);
}
```

距離だけなら親配列を確保しません。`_path` は始点と終点を含む最短経路を 1 本返します。未到達なら距離は `-1`、経路は空です。始点と終点が同じ通行可能マスなら経路は 1 要素です。`grid_path_string` は 4 近傍専用です。

<a name="example-bfs-2"></a>

## 複数の始点からの距離と連結成分
距離を返す関数は `std::vector<GridPos>` も受け取ります。各マスの距離は最も近い始点から測り、始点がなければすべて `-1` になります。文字盤面の BFS で壁にある始点は無視します。判定関数を渡した場合は始点を距離 0 とし、移動先だけを判定します。

```cpp
#include "grid_graph/bfs.hpp"
#include "grid_graph/connected_components.hpp"
#include <cassert>

int main() {
    Grid g{"S.#S", "..#.", "##.#"};
    auto dist = grid_bfs(g, g.find_all('S'));
    assert(dist(1, 3) == 1 && dist(2, 2) == -1);

    auto cc = grid_components(g);
    assert(cc.count() == 3 && cc.size({0, 0}) == 4);
    assert(!cc.same({0, 0}, {0, 3}));
    assert(cc.id(0, 2) == -1);  // 壁
    assert(cc.groups()[2].size() == 1);
    assert(grid_components<8>(g).count() == 1);

    // '#' だけを島として数える
    auto islands = grid_components(g, [&](int r, int c) { return g(r, c) == '#'; });
    assert(islands.count() == 3);
}
```

<a name="example-bfs-within"></a>

## 指定歩数以内に到達できるマスを調べる
`grid_bfs_within(g, starts, d)` は最短距離が `d` 以下のマスだけ距離を返します。距離が `d` を超えるマスや壁・未到達のマスは `-1` になります。始点は 1 マスでも複数でもよく、`d = 0` なら始点だけが距離 0 です。

```cpp
#include "grid_graph/bfs.hpp"
#include <cassert>

int main() {
    Grid g{"H...", ".#H.", "...."};
    auto dist = grid_bfs_within(g, g.find_all('H'), 1);
    assert(dist(0, 0) == 0);   // 始点自身
    assert(dist(1, 3) == 1);   // ちょうど 1 歩も含む
    assert(dist(2, 0) == -1);  // 2 歩必要
    assert(dist(1, 1) == -1);  // 壁

    int count = 0;
    for (int r = 0; r < g.h(); ++r)
        for (int c = 0; c < g.w(); ++c)
            if (dist(r, c) != -1) ++count;
    assert(count == 7);
}
```

始点が空なら全マス `-1` です。既定は 4 近傍、`grid_bfs_within<8>(...)` なら 8 近傍です。`d` は非負を渡し、壁の文字や通過判定は `grid_bfs` と同様に末尾の引数に指定できます（文字盤面の壁始点は無視、通過判定関数の場合は移動先だけを判定します）。上限を超える探索は省きますが、距離盤面の初期化・返却は必要なので時間 O(HW+始点数)、空間 O(HW) です。

<a name="example-grid-stride-bfs"></a>

## 1 手で最大 K マス直進する

`grid_stride_bfs(g, s, k)` は、上下左右の同じ方向に 1〜k マス進む移動を 1 手とし、各マスへの最短手数を返します。壁を飛び越すことはできません。経路全体の歩数上限を指定する `grid_bfs_within` とは異なります。

```cpp
#include "grid_graph/stride_bfs.hpp"
#include <cassert>

int main() {
    Grid g{"S.#", "..G"};
    auto s = g.find('S'), t = g.find('G');
    auto dist = grid_stride_bfs(g, s, 2);
    assert(dist[t] == 2);  // 下に1マス、右に2マス

    Grid b{"S..", "...", "..G"};
    auto diag = grid_stride_bfs(b, b.find('S'), b.h(), '#', GridStrideDirections::diagonal);
    assert(diag[b.find('G')] == 1);
}
```

始点は1マスまたは複数。壁文字の既定は `'#'`、斜めのみは `GridStrideDirections::diagonal`、全8方向は `eight` を指定します。判定関数 `passable(r,c)` も使用可能で、通常の callback 版 BFS と異なり通行不可の始点も無視します。k>=1、未到達は -1。O(HW+始点数) 時間、O(HW) 空間（方向数固定）。

[ABC007 C](../tests/atcoder/abc007_c.cpp) の通常BFSを [ABC170 F](../tests/atcoder/abc170_f.cpp) では直進BFSに、[ABC246 E](../tests/atcoder/abc246_e.cpp) では斜め直進に拡張できます。

<a name="example-adjacent-ids"></a>

## 周囲に接している連結成分を調べる
`cc.adjacent_ids(p)` は盤内のマス `p` に隣接する成分番号を、壁の `-1` と重複を除いて返します。`p` 自身の番号は直接加えませんが、同じ成分の隣接マスがあれば含みます。返り値はヒープ確保のない小さな値で、`.size()`、`.empty()`、範囲 for を使えます。順序は未規定です。

```cpp
#include "grid_graph/connected_components.hpp"
#include <cassert>

int main() {
    Grid g{"###", "#.#", "#.."};
    auto cc = grid_components(g, '.');  // '#' の成分に番号を振る
    GridPos p{1, 1};
    auto ids = cc.adjacent_ids(p);
    assert(ids.size() == 1);  // 3 方向から接していても 1 成分
    int after = cc.count() + 1 - ids.size();  // p を '#' に変えた後の成分数
    assert(after == 1);

    int total = 0;
    for (int id : ids) total += cc.sizes[id];  // 接している成分のマス数の合計
    assert(total == 6);
}
```

既定は上下左右、`cc.adjacent_ids<8>(p)` なら斜めも含めます。成分の構築時に指定した近傍とは独立です。1 回の列挙は時間・追加空間 O(1) です。

<a name="example-sparse-grid-components"></a>

## 壁だけを与えて広いグリッドの連結成分を数える
`sparse_grid_components(h, w, walls)` は、盤面を作らず、壁でない各連結成分の面積と、盤面の端に接するかどうかを返します。壁は 0 始まりの行・列の組です。既定は上下左右の 4 近傍で、`<8>` は斜めもつなぎます。面積は `__int128_t` です。壁の入力が B 個のとき、時間 O((B+1) log(B+2))、追加空間 O(B+1) です。

```cpp
#include "grid_graph/sparse_grid_components.hpp"
#include <cassert>

int main() {
    auto components = sparse_grid_components(3, 3, {{1, 0}, {0, 1}, {1, 2}, {2, 1}});
    assert(components.size() == 5);
    assert(components[2].area == 1 && !components[2].touches_boundary);
}
```

[ABC361 G](../tests/atcoder/abc361_g.cpp) では石を囲う長方形に1マスの余白を取り、端に接しない成分だけの面積を合計します。

<a name="example-bfs-3"></a>

## 壁を壊す回数や移動費用を最小化する
`cost(r, c, nr, nc)` に移動元と移動先が渡ります。負の値は移動不可です。重み付き探索では壁の扱いもこの関数で決めます。盤面を持たない場合は `grid_dijkstra(h, w, start, cost)` のように寸法だけでも距離を求められます。

```cpp
#include "grid_graph/bfs.hpp"
#include "grid_graph/dijkstra.hpp"
#include <cassert>

int main() {
    Grid g{"S#G", ".#."};
    auto s = g.find('S'), t = g.find('G');
    auto breaks = [&](int, int, int r, int c) { return int(g(r, c) == '#'); };
    assert(grid_01bfs(g, s, breaks)[t] == 1);

    Grid fee{"S9G", "111"};
    auto cost = [&](int, int, int r, int c) -> long {
        char x = fee(r, c);
        if (x == '#') return -1;
        return '0' <= x && x <= '9' ? x - '0' : 0;
    };
    assert(grid_dijkstra(fee, s, cost)[t] == 3);
    assert(grid_path_string(grid_dijkstra_path(fee, s, t, cost)) == "DRRU");
}
```

<a name="example-to-graph"></a>

## 隣接リストに変換してワープ辺を足す
通常の探索は盤面上で直接動きます。[graph/](../graph/) の関数を使うときは `g.id(r, c) = r * g.w() + c` の番号で変換できます。壁の分も頂点番号は残ります。`grid_to_graph(g, can_move)` なら移動元と移動先の 4 引数で有向辺を選べます。`grid_to_weighted_graph(g, cost)` は重み付きの `{行き先, 重み}` を返します。

```cpp
#include "grid_graph/to_graph.hpp"
#include "graph/bfs.hpp"
#include <cassert>

int main() {
    Grid g{"SA#AG"};
    auto graph = grid_to_graph(g);
    auto a = g.find_all('A');
    graph[g.id(a[0])].push_back(g.id(a[1]));
    auto path = bfs_path(graph, g.id(g.find('S')), g.id(g.find('G')));
    assert(path.size() == 4 && g.pos(path[2]) == a[1]);
}
```
