# 平面幾何

[トップ](../README.md) · [ヘッダ・機能一覧](library-index.md#section-geometry)

整数座標は `Point`（`long`）で受けます。向き・交差の判定、面積の 2 倍、距離の二乗は整数のまま計算します（途中の差・積・和は符号付き 128 bit に収まること）。回転や射影で小数の座標が必要なら `RealPoint`（`long double`）を使います。各ヘッダは必要な共通型を読み込みます。

<details>
<summary>このページの使用例</summary>

- [方向をそろえる・90 度回す](#example-point-operations)
- [中心の周りで回す・垂線の足や鏡像を求める](#example-real-geometry)
- [直線・線分の交点座標を求める](#example-line-intersections)
- [点の向きと線分の交差を判定する](#example-geometry)
- [凸包を作り、面積と格子点数を求める](#example-convex-hull)
- [点が多角形のどこにあるか調べる](#example-polygon)
- [2つの座標条件に合う点を数える](#example-rectangle-sum-le-ge)
- [原点の周りで偏角順に並べる](#example-arg-sort)
- [最近点対と最遠点対を求める](#example-closest-pair)
- [点を追加しながらマンハッタン距離の最大値を求める](#example-chebyshev-manhattan-dist)
- [マンハッタン距離の最小全域木](#example-manhattan-mst)
- [長方形の和集合の周長を求める](#example-rectangle-union-perimeter)
- [凸多角形同士を足す（ミンコフスキー和）](#example-minkowski-sum)
- [長方形が何枚以上重なるかごとに面積を求める](#example-rectangle-coverage-areas)
- [交わる水平線分と垂直線分の組数を求める](#example-count-orthogonal-intersections)
- [すべての点を含む最小の円を求める](#example-minimum-enclosing-circle)
- [直線で切った凸多角形の面積を求める](#example-convex-cut-area)
- [凸多角形で内積が最大になる頂点を探す](#example-convex-support)
- [円と円・円と直線の交点](#example-circle-intersections)
- [円と多角形が重なる面積を求める](#example-circle-polygon-intersection)
- [マンハッタン距離が指定値以下の点対数](#example-count-manhattan-pairs)
- [凸包を外側から順に剥がす](#example-convex-layers)
- [三角形の内部の点を繰り返し数える](#example-triangle-point-counter)
- [凸多角形の各頂点から最も遠い頂点を探す](#example-all-furthest-neighbors)
- [ユークリッド距離の最小全域木](#example-euclidean-mst)

</details>

<a name="example-point-operations"></a>

## 方向をそろえる・90 度回す

2 点 `a, b` の差 `b - a` は、`a` から `b` へ向かうベクトルです。**動く向き**を数えるなら逆向きは別、**平行な方向**を数えるなら逆向きも同じものとして扱います。

```cpp
#include "geometry/point_operations.hpp"
#include <cassert>

int main() {
    Point a{0, 0}, b{-6, 9};
    assert(primitive_direction(b - a) == Point(-2, 3));   // 向きを保って最大公約数で割る
    assert(primitive_direction(a - b) == Point(2, -3));   // 逆向きは別
    assert(undirected_direction(b - a) == undirected_direction(a - b));
    assert(undirected_direction(b - a) == Point(2, -3));  // 最初の非零成分を正にそろえる
    assert(rotate90_ccw({2, 1}) == Point(-1, 2));         // 反時計回り
    assert(rotate90_cw({2, 1}) == Point(1, -2));          // 時計回り
}
```

零ベクトルはどの関数でも `{0, 0}` のままです。正規化は時間 O(log(M+2))（M は成分の最大絶対値）、90 度回転は O(1)。`primitive_direction` は `long` 全域のベクトルに対応します。差 `b - a` を先に作る場合の差、符号をそろえた結果、回転後の各成分は `long` に収まる必要があります。

別の位置にある平行線まで区別して「同じ直線」をまとめたい場合は、方向だけでなく `Line(a, b)` をキーにします（`a != b`）。[ABC226 D](../tests/atcoder/abc226_d.cpp) は移動方向の重複を消す例、[ABC275 C](../tests/atcoder/abc275_c.cpp) は一辺のベクトルを 90 度回して正方形を作る例です。

[ABC168 E](../tests/atcoder/abc168_e.cpp) では、同時に選べない条件が「内積が 0」です。零ベクトルを別にし、残りを `key = undirected_direction(v)` でまとめると、相性の悪い方向は `undirected_direction(rotate90_ccw(key))` の 1 種類だけ。直交する 2 グループごとに選び方を数え、その組数を法 10⁹+7 で掛け合わせます。

<a name="example-real-geometry"></a>

## 中心の周りで回す・垂線の足や鏡像を求める

任意角の回転は `rotate_point(回す点, ラジアン, 中心)`。正の角は反時計回り、中心を省略すると原点です。ちょうど 90 度で整数の答えが欲しいときは、上の `rotate90_ccw` / `rotate90_cw` を使うと丸め誤差がありません。

```cpp
#include "geometry/real_geometry.hpp"
#include <cassert>
#include <cmath>
#include <numbers>

int main() {
    // (1,1) を中心に (3,1) を 60 度だけ反時計回りに回す
    auto [x, y] = rotate_point({3, 1}, std::numbers::pi_v<long double> / 3, {1, 1});
    assert(std::abs(x - 2) < 1e-12L && std::abs(y - 1 - std::sqrt(3.0L)) < 1e-12L);

    Point p{3, 2}, a{0, 0}, b{1, 0};  // 直線 ab は x 軸
    auto foot = project_onto_line(p, a, b);       // 垂線の足 (3,0)。線分 ab の外でもよい
    auto image = reflect_across_line(p, a, b);    // x 軸を鏡にした点 (3,-2)
    auto dist = point_line_distance(p, a, b);     // 直線までの距離 2
    assert(std::abs(foot.x - 3) < 1e-12L && std::abs(foot.y) < 1e-12L);
    assert(std::abs(image.x - 3) < 1e-12L && std::abs(image.y + 2) < 1e-12L);
    assert(std::abs(dist - 2) < 1e-12L);
}
```

射影・反射・距離の引数の順は「対象の点 `p`、直線上の異なる 2 点 `a, b`」です。入力・座標差・途中の計算結果は有限であることが前提です。4 関数とも O(1)。点を返す 3 関数の戻り値は `RealPoint`、距離は `long double` で、いずれも近似値です。

引数には `Point` も `RealPoint` もそのまま渡せます。逆に `RealPoint` から整数の `Point` には自動変換しません。線分までの距離なら [`point_segment_distance`](#example-segment-distance) を選びます。[ABC197 D](../tests/atcoder/abc197_d.cpp) は対頂点の中点を回転中心にして正多角形の次の頂点を求める例です。

<a name="example-line-intersections"></a>

## 直線・線分の交点座標を求める

同じ 4 点でも、`line_intersection(a, b, c, d)` は **両側へ延びる直線**、`segment_intersection(a, b, c, d)` は **両端を含む線分** として `ab` と `cd` を調べます。共通点の個数は整数で判定し、座標だけを `long double` の近似値で返します。線分が交わるかだけでよければ、以前どおり `intersect(a, b, c, d)` で十分です。

| `hit.count` | 意味 | 読んでよい値 |
|---|---|---|
| `0` | 共通点なし | 座標は読まない |
| `1` | 1 点で交わる（端点での接触も含む） | `hit.points[0]` |
| `-1` | 共通点が無数にある | 線分なら重なる区間の両端が `points[0], points[1]`（辞書順）。直線なら一致なので座標は読まない |

```cpp
#include "geometry/line_intersections.hpp"
#include <cassert>
#include <cmath>

int main() {
    Point a{0, 0}, b{1, 0}, c{2, -1}, d{3, 1};
    auto hit = line_intersection(a, b, c, d);  // 直線は (2.5,0) で交わる
    assert(hit.count == 1);
    auto [x, y] = hit.points[0];
    assert(std::abs(x - 2.5L) < 1e-12L && std::abs(y) < 1e-12L);
    assert(segment_intersection(a, b, c, d).count == 0);  // 線分には届かない

    auto overlap = segment_intersection({0, 0}, {4, 0}, {3, 0}, {1, 0});
    assert(overlap.count == -1);  // 重なりは (1,0) から (3,0) まで
    assert(overlap.points[0].x == 1 && overlap.points[1].x == 3);
}
```

直線は同じ点 2 つでは定まらないので `a != b`, `c != d` が必要です。線分は長さ 0 でも使えます。方程式から作った 2 本の `Line` も `line_intersection(l1, l2)` に直接渡せます。4 点を渡す版は各座標の絶対値が 10⁹ 以下なら使えます。それを超える場合、差・積・和などの途中値が符号付き 128 bit に収まる必要があります。いずれも時間・追加空間 O(1) です。

[ABC183 B](../tests/atcoder/abc183_b.cpp) はゴールを整数座標のまま x 軸対称に移し、始点と結んだ直線が x 軸を横切る位置を求めます。

<a name="example-geometry"></a>

## 点の向きと線分の交差を判定する
`orientation(a, b, c)` は左折・右折・一直線に対してそれぞれ `1`, `-1`, `0` を返します。`ccw` は一直線上の前後関係も区別します。`dot`, `cross`, `Line::eval` の結果が `long` を超える場合は `dot_wide`, `cross_wide`, `eval_wide` を使います。

```cpp
#include "geometry/geometry.hpp"
#include <cassert>

int main() {
    Point a{0, 0}, b{4, 4}, c{0, 4}, d{4, 0};
    assert(orientation(a, b, c) == 1);
    assert(intersect(a, b, c, d));
    assert(on_segment(a, b, {2, 2}));
    assert(!intersect(a, a, b, b));  // 異なる 2 点
    assert(Line(a, b) == Line(1, -1, 0));
    assert(Line(a, b).is_orthogonal(Line(c, d)));
}
```

<a name="example-convex-hull"></a>

## 凸包を作り、面積と格子点数を求める
凸包は辞書順最小の点から反時計回りに並び、末尾に始点を重ねません。辺の途中の点も欲しい場合は第 2 引数に `true` を渡します。同じ座標の点は最初の 1 点だけが残ります。

```cpp
#include "geometry/convex_hull.hpp"
#include "geometry/lattice_points.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<Point> p{{0, 0}, {2, 0}, {4, 0}, {4, 3}, {0, 3}, {1, 2}, {0, 0}};
    auto hull = convex_hull(p);
    assert(hull.size() == 4 && convex_hull(p, true).size() == 5);
    assert((convex_hull_indices(p) == std::vector{0, 2, 3, 4}));
    assert(polygon_area2(hull) == 24);
    assert(boundary_lattice_points(hull) == 14);
    assert(interior_lattice_points(hull) == 6);
    assert(segment_lattice_points({0, 0}, {6, 9}) == 4);  // 両端を含む
}
```

[典型90 041](../tests/atcoder/typical90_041.cpp) は凸包を求め、内部と境界の格子点数の合計から既設の杭の本数を引くと、新たに設置する杭の本数になります。

<a name="example-polygon"></a>

## 点が多角形のどこにあるか調べる
外部は 0、境界は 1、内部は 2 です。単純多角形には O(n) の `point_in_polygon` を使います。辺の途中の点を除いた凸多角形なら、O(log n) の `point_in_convex_polygon` が使えます。

```cpp
#include "geometry/polygon.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<Point> p{{0, 0}, {4, 0}, {4, 3}, {0, 3}};
    assert(is_convex(p, true));
    assert(point_in_polygon(p, {5, 1}) == 0);
    assert(point_in_convex_polygon(p, {0, 1}) == 1);
    assert(point_in_convex_polygon(p, {1, 1}) == 2);
}
```

[ABC211 F](../tests/atcoder/abc211_f.cpp) は直交多角形から符号付きの矩形を作り、`RectangleAddPointGet` で各半整数座標を含む多角形の個数を一括で求めます。

<a name="example-rectangle-sum-le-ge"></a>

## 2つの座標条件に合う点を数える
`RectangleSum<T>` には点を `(x, y, weight)` で登録します。`add_query_le_ge(X, Y)` は `x <= X` かつ `y >= Y` の点の重みの和を求めるクエリです。`le` は以下、`ge` は以上で、両方の等号を含みます。座標は `long` 全域で、人工的な下限・上限や `+1` は不要です。

```cpp
#include "algorithm/plane_sweap.hpp"
#include <cassert>

int main() {
    RectangleSum<long> rs;
    rs.add_point(-2, 3, 5);
    rs.add_point(4, 7, 8);
    rs.add_point(4, 1, 2);
    int a = rs.add_query_le_ge(4, 3);  // x <= 4, y >= 3
    int b = rs.add_query(-2, 4, 3, 8);  // 半開矩形：x=4 は含まない
    auto ans = rs.solve();
    assert(ans[a] == 13 && ans[b] == 5);
}
```

重みを省略すると 1 になり、同じ座標の点も登録した数だけ数えます。半開矩形の `add_query` と混在しても、`solve()` の答えはクエリ登録順です。クエリ登録は償却 O(1)、一括計算は点数 N・クエリ数 Q に対して時間 O((N+Q) log(N+Q+1))、空間 O(N+Q) です。

[ABC231 F](../tests/atcoder/abc231_f.cpp) は2つの評価値の大小関係を、[ABC489 E](../tests/atcoder/abc489_e.cpp) は円環の残り区間を含む相手の始点・終点条件を、このクエリで数えています。

<a name="example-arg-sort"></a>

## 原点の周りで偏角順に並べる
原点を先頭に置き、正の x 軸から反時計回りに並べます。同じ向きの点は原点に近い順です。

```cpp
#include "geometry/arg_sort.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<Point> p{{0, -1}, {0, 0}, {2, 0}, {-1, 0}, {0, 1}, {1, 0}};
    auto order = arg_sort_indices(p);
    assert((order == std::vector{1, 5, 2, 4, 3, 0}));
    auto sorted = arg_sort(p);
    assert(sorted[1] == Point(1, 0));
}
```

[ABC207 D](../tests/atcoder/abc207_d.cpp) は整数座標のまま重心を原点に移し、偏角順の隣接ベクトルを長さ・内積・外積の列にします。回転で一致するかは巡回シフトの一致なので KMP で判定できます。

<a name="example-closest-pair"></a>

## 最近点対と最遠点対を求める
どちらも O(n log n) で元の添字 `{i, j}`（`i < j`）を返します。2 点未満なら `{-1, -1}`、同距離なら辞書順最小の組です。凸包が計算済みなら `convex_diameter(hull)` で凸包上の添字を O(h) で取得できます。

```cpp
#include "geometry/closest_pair.hpp"
#include "geometry/farthest_pair.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<Point> p{{0, 0}, {3, 4}, {1, 0}, {1, 0}};
    auto [a, b] = closest_pair(p);
    auto [c, d] = farthest_pair(p);
    assert(a == 2 && b == 3);
    assert(c == 0 && d == 1);
    assert(squared_distance(p[c], p[d]) == 25);
}
```

`squared_distance`, `signed_area2`, `polygon_area2` は `__int128_t` を返します。出力時に `long` に収まる場合は `std::cout << long(ans)`、それを超える場合は GCC 15.2.0 で `<print>` の `std::println("{}", ans)` が使えます。

<a name="example-chebyshev-manhattan-dist"></a>

## 点を追加しながらマンハッタン距離の最大値を求める
```cpp
#include "geometry/chebyshev_manhattan_dist.hpp"
#include <cassert>

int main() {
    ManhattanFarthest points;
    points.add(0, 0);
    points.add(3, 4);
    assert(points.diameter() == 7);
    assert(points.max_dist(-1, 0) == 8);
}
```

[ABC457 G](../tests/atcoder/abc457_g.cpp) では `manhattan_to_chebyshev(t, x)` を使って移動可能条件を `t+x` と `t-x` がともに非減少である条件に変換します。辞書順に整列して、`t-x` の最長狭義減少部分列の長さを求めます。

[ABC233 Ex](../tests/atcoder/abc233_h.cpp) はマンハッタン距離のひし形を座標変換で軸平行矩形にし、横座標で整列した点の縦座標を `WaveletMatrix` の区間頻度で数えることで、k 番目の距離を二分探索します。

<a name="example-manhattan-mst"></a>

## マンハッタン距離の最小全域木
`manhattan_mst` はすべての点対を列挙せず、時間 O(n log(n+1))、追加空間 O(n) で最小全域木を求めます。辺の両端は入力の添字です。座標が同じ点も別の頂点として結びます。空または 1 点なら辺はなく、総距離は 0 です。

```cpp
#include "geometry/manhattan_mst.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<Point> p{{0, 0}, {3, 0}, {2, 1}, {2, 1}};
    auto tree = manhattan_mst(p);
    assert(tree.cost == 5);  // 総距離は __int128_t
    assert(tree.edges.size() == 3);
    for (auto [i, j] : tree.edges) assert(i < j);
}
```

[ABC283 F](../tests/atcoder/abc283_f.cpp) は順列の添字と値を平面の点と考えます。各点の最近点までの距離は、マンハッタン最小全域木でその頂点に接する最短辺の長さと等しいため、全点対の距離を作る必要がありません。

<a name="example-rectangle-union-perimeter"></a>

## 長方形の和集合の周長を求める
`rectangle_union_perimeter` には各長方形を `{xl, xr, yl, yr}` の順で渡します。重なる部分や共有辺は数えず、穴があればその境界も含めます。幅または高さが 0 の長方形は無視します。時間 O(n log(n+1))、追加空間 O(n) です。

```cpp
#include "geometry/rectangle_union_perimeter.hpp"
#include <array>
#include <cassert>
#include <vector>

int main() {
    // 3 × 3 の正方形から中央の 1 × 1 をくり抜いた図形
    std::vector<std::array<long, 4>> boxes{
        {0, 3, 0, 1}, {0, 3, 2, 3}, {0, 1, 1, 2}, {2, 3, 1, 2}
    };
    auto length = rectangle_union_perimeter(boxes);  // __int128_t
    assert(length == 12 + 4);
}
```

<a name="example-minkowski-sum"></a>

## 凸多角形同士を足す（ミンコフスキー和）
`minkowski_sum(a, b)` は、各多角形から 1 点ずつ取ったベクトル和の領域を返します。入力は周上の順に並べます。時計回り、辺上の点、点や線分も扱えます。出力の各座標は `long` に収まる必要があります。頂点数を n, m として時間・追加空間 O(n+m) です。

```cpp
#include "geometry/minkowski_sum.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<Point> a{{0, 0}, {2, 0}, {0, 2}};
    std::vector<Point> b{{0, 0}, {1, 0}};
    auto c = minkowski_sum(a, b);
    assert((c == std::vector<Point>{{0, 0}, {3, 0}, {1, 2}, {0, 2}}));
}
```

<a name="example-rectangle-coverage-areas"></a>

## 長方形が何枚以上重なるかごとに面積を求める
`rectangle_coverage_areas(rects, k)` の `i` 番目（0 始まり）は、`i+1` 枚以上に覆われる面積です。矩形の順は `{xl, xr, yl, yr}` です。座標は `long`、面積は `__uint128_t` で扱います。矩形数 n、d = min(n, k) として時間 O(k + nd log(n+1))、追加空間 O(k + nd) なので、小さい k に向きます。

```cpp
#include "geometry/rectangle_coverage_areas.hpp"
#include <array>
#include <cassert>
#include <vector>

int main() {
    std::vector<std::array<long, 4>> rects{{0, 3, 0, 2}, {1, 4, 1, 3}};
    auto area = rectangle_coverage_areas(rects, 3);
    assert(area[0] == 10 && area[1] == 2 && area[2] == 0);
    assert(area[0] - area[1] == 8);  // ちょうど 1 枚で覆われる面積
}
```

[ABC346 G](../tests/atcoder/abc346_g.cpp) では、ある値が区間内にちょうど1回だけ出る左右端の組を長方形にし、和集合の面積を数えます。

<a name="example-count-orthogonal-intersections"></a>

## 交わる水平線分と垂直線分の組数を求める
`count_orthogonal_intersections(horizontal, vertical)` に水平線分を `{xl, xr, y}`、垂直線分を `{x, yl, yr}` の順で渡します。両端を含み、長さ 0 の線分も入力した向きで扱います。交点が同じでも組ごとに数え、同方向の線分同士は数えません。座標は `long` 全域で、合計 n 本に対して時間 O(n log(n+1))、追加空間 O(n) です。

```cpp
#include "geometry/count_orthogonal_intersections.hpp"
#include <array>
#include <cassert>
#include <vector>

int main() {
    std::vector<std::array<long, 3>> h{{0, 2, 1}, {2, 4, 1}};
    std::vector<std::array<long, 3>> v{{2, 0, 1}, {3, 1, 1}};
    // (2, 1) で 2 組、(3, 1) で 1 組
    assert(count_orthogonal_intersections(h, v) == 3);
}
```

[AWC0228 E](../tests/atcoder/awc0228_e.cpp) では、同じ行・列の重複を `merge_intervals` で先に併合します。各閉区間のマス数 `r-l+1` の合計から、水平線分と垂直線分の交差数を引くと、黒マスの総数になります。

<a name="example-minimum-enclosing-circle"></a>

## すべての点を含む最小の円を求める
`minimum_enclosing_circle(points)` は中心と半径を `long double` で返します。各座標の絶対値は 10⁹ 以下とし、円の内外は整数で厳密に判定します。重複点や一直線上の点も扱えます。空なら中心は原点、半径は 0 です。ランダムな挿入順で期待時間 O(n)、最悪 O(n³)、追加空間 O(n) です。第 2 引数に乱数のシードを渡すと挿入順を再現できます。

円周上の点も必要なら `minimum_enclosing_circle_with_boundary(points)` を使います。円は一度だけ求め、入力順に各点が円周上かどうかを整数で厳密に判定します。重複点も個別に判定し、空なら判定列も空です。

```cpp
#include "geometry/minimum_enclosing_circle.hpp"
#include <cassert>
#include <cmath>
#include <vector>

int main() {
    auto [circle, boundary] = minimum_enclosing_circle_with_boundary({{0, 0}, {4, 0}, {2, 4}, {1, 1}});
    assert((boundary == std::vector<bool>{true, true, true, false}));
    auto [x, y, r] = circle;
    assert(std::abs(x - 2) < 1e-12L && std::abs(y - 1.5L) < 1e-12L);
    assert(std::abs(r - 2.5L) < 1e-12L);
}
```

<a name="example-convex-cut-area"></a>

## 直線で切った凸多角形の面積を求める
`convex_cut_area(poly, a, b)` は、有向直線 `a → b` の左側に残る面積を `long double` で返します。端点を入れ替えると反対側が求まります。`a != b` で、外積と途中の積が符号付き 128 bit に収まることが必要です。時間は `O(n)`、追加空間は `O(1)` です。

```cpp
#include "geometry/convex_cut_area.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<Point> poly{{0, 0}, {4, 0}, {4, 2}, {0, 2}};
    assert(convex_cut_area(poly, {1, 0}, {1, 2}) == 2);  // x <= 1
    assert(convex_cut_area(poly, {1, 2}, {1, 0}) == 6);  // x >= 1
}
```

<a name="example-convex-support"></a>

## 凸多角形で内積が最大になる頂点を探す
`convex_support(poly, dir)` は、方向 `dir` との内積が最大になる頂点の最小添字を返します。空なら `-1`。辺上の余分な点や重複のない凸包を渡します。時計回り・反時計回りのどちらでも、1 回の問い合わせは時間 `O(log(n+2))`、追加空間 `O(1)` です。

```cpp
#include "geometry/convex_support.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<Point> poly{{0, 0}, {4, 0}, {4, 2}, {0, 2}};
    assert(convex_support(poly, {2, 1}) == 2);
    assert(convex_support(poly, {1, 0}) == 1);  // 右辺の両端のうち添字が小さい方
}
```

<a name="example-circle-intersections"></a>

## 円と円・円と直線の交点
座標は絶対値が 10^9 以下の整数、半径は 0 以上 10^9 以下の整数です。交点数は誤差なしで判定し、座標は近似値で返します。正の半径の円が一致するときは `count == -1` です。

共通点があるかだけを調べるなら `circumferences_intersect(a, r, b, s)` を使えます。円**周**の判定なので、内外接や一致では真、円板の内部にもう一方の円周が完全に入る場合は偽です。半径 0 は 1 点とみなし、平方根や実数座標を計算しません。

```cpp
#include "geometry/circle_intersections.hpp"
#include <cassert>
#include <cmath>

int main() {
    assert(circumferences_intersect({0, 0}, 5, {10, 0}, 5));  // 外接
    assert(circumferences_intersect({0, 0}, 5, {0, 0}, 5));  // 一致
    assert(!circumferences_intersect({0, 0}, 5, {0, 0}, 1));  // 包含、共通点なし
    auto a = circle_intersections({0, 0}, 5, {6, 0}, 5);
    assert(a.count == 2);
    auto [x, y] = a.points[0];  // 2 点なら中心を結ぶ有向直線の左側が先
    assert(std::abs(x - 3) < 1e-12L && std::abs(y - 4) < 1e-12L);
    auto b = circle_line_intersections({0, 0}, 5, {0, 5}, {1, 5});
    assert(b.count == 1);  // 直線 y = 5 に接する
}
```

<a name="example-count-manhattan-pairs"></a>

## マンハッタン距離が指定値以下の点対数
`count_manhattan_pairs(points, d)` は順序を区別せず、異なる添字の組を数えます。座標は `long` 全域に対応し、距離の上限には 128 bit 整数も渡せます。

```cpp
#include "geometry/count_manhattan_pairs.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<Point> p{{0, 0}, {2, 0}, {0, 0}, {1, 2}};
    assert(count_manhattan_pairs(p, 0) == 1);
    assert(count_manhattan_pairs(p, 2) == 3);
    assert(count_manhattan_pairs(p, 3) == 6);
}
```

<a name="example-convex-layers"></a>

## 凸包を外側から順に剥がす
`convex_layers(points)` は、各点が何回目に消えるかを入力順に返します。最外層は 1 で、頂点だけでなく辺上の点もまとめて取り除きます。同じ座標の点は同じ層です。整数座標の絶対値は 10^9 以下、時間 O(n log²(n+1))、追加空間 O(n) です。

```cpp
#include "geometry/convex_layers.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<Point> p{{0, 0}, {4, 0}, {4, 4}, {0, 4}, {2, 0}, {2, 2}, {2, 2}};
    auto layer = convex_layers(p);
    assert((layer == std::vector<int>{1, 1, 1, 1, 1, 2, 2}));
}
```

<a name="example-triangle-point-counter"></a>

## 三角形の内部の点を繰り返し数える
頂点候補と数えたい点を固定し、`count(a, b, c)` に頂点番号を 0 始まりで渡します。順番は任意で、辺上と頂点上は除きます。同じ座標の対象点は別々に数えます。候補が n 個、対象点が m 個なら、前計算 O(m log(m+1) + n²(m+1))、1 回の問い合わせ O(1) です。

```cpp
#include "geometry/triangle_point_counter.hpp"
#include <cassert>

int main() {
    TrianglePointCounter counter({{0, 0}, {4, 0}, {0, 4}, {2, 0}}, {{1, 1}, {1, 1}, {2, 2}});
    assert(counter.count(0, 1, 2) == 2);  // (2,2) は辺上
    assert(counter.count(2, 1, 0) == 2);  // 逆順でも同じ
    assert(counter.count(0, 1, 3) == 0);  // 3 頂点が一直線上
}
```

<a name="example-all-furthest-neighbors"></a>

## 凸多角形の各頂点から最も遠い頂点を探す
`all_furthest_neighbors(hull)` は狭義凸多角形の周順（時計回り・反時計回りどちらでも可）で頂点を受け取り、各頂点の最遠点を入力の添字で返します。同距離ならその頂点から入力順にたどって最初のものを選びます。

```cpp
#include "geometry/all_furthest_neighbors.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<Point> hull{{0, 0}, {10, 0}, {7, 7}, {0, 12}};
    auto far = all_furthest_neighbors(hull);
    assert((far == std::vector{3, 3, 0, 1}));
}
```

<a name="example-euclidean-mst"></a>

## ユークリッド距離の最小全域木
`euclidean_mst(points)` は平面上の点を直線距離の総和が最小になるように結びます。各座標の絶対値は 10⁹ 以下で、6n は `int` に収まることが条件です。同じ座標でも別の頂点とし、空または 1 点なら辺はなく総距離は 0 です。

```cpp
#include "geometry/euclidean_mst.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<Point> p{{0, 0}, {3, 0}, {3, 4}, {3, 4}};
    auto [cost, edges] = euclidean_mst(p);
    assert(cost == 7 && edges.size() == 3);  // 長さ 0, 3, 4 の辺
    for (auto [i, j] : edges) assert(i < j);
}
```

ドロネー三角形分割の辺だけを候補にして Kruskal 法を使います。辺は元の添字で返り、同率ならいずれかの最小全域木になります。辺の選択には整数の距離の二乗を使い、総距離だけを `long double` で近似します。時間 O(n log(n+1))、追加空間 O(n) です。

<a name="example-circle-polygon-intersection"></a>

## 円と多角形が重なる面積を求める

[circle_polygon_intersection_area](../geometry/circle_polygon_intersection_area.hpp) は、周に沿って並べた整数座標の頂点と、円の中心・半径から共通部分の面積を求めます。多角形は凹でもよく、時計回り・反時計回りのどちらも使えます。時間は頂点数に対して O(n)。座標の絶対値と半径は 10⁹ 以下で、返り値は `long double` の近似値です。[AOJ CGL_7_H](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_7_H&lang=en) のような、重なった領域の面積を直接求める問題に使えます。

```cpp
#include "geometry/circle_polygon_intersection_area.hpp"
#include <cassert>
#include <cmath>
#include <numbers>
#include <vector>

int main() {
    std::vector<Point> right_half{{0, -3}, {3, -3}, {3, 3}, {0, 3}};
    long double area = circle_polygon_intersection_area(right_half, {0, 0}, 2);
    assert(std::abs(area - 2 * std::numbers::pi_v<long double>) < 1e-12L);
}
```

<a name="example-enumerate-close-pairs"></a>

## 距離が K 以下の点対だけを列挙する

[enumerate_close_pairs](../geometry/enumerate_close_pairs.hpp) は、ユークリッド距離が `k` 以下の点対を `(i, j)`（`0 <= i < j < n`）として辞書順に返します。同じ位置の点も添字が別なら別の点です。`k == 0` は同座標のみ、負の `k` なら空を返します。距離の二乗を整数で比較するので、閾値ぴったりの判定に丸め誤差はありません。

```cpp
#include "geometry/enumerate_close_pairs.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    std::vector<Point> points{{-3, -4}, {0, 0}, {5, 0}, {0, 0}};
    auto pairs = enumerate_close_pairs(points, 5);
    std::vector<std::pair<int, int>> expected{{0, 1}, {0, 3}, {1, 2}, {1, 3}, {2, 3}};
    assert(pairs == expected);
}
```

格子の近傍だけを調べるため、答えの個数を P とすると、時間 O(n log(n+1) + P)、追加メモリ O(n + P) です。[ABC234 Ex の使用例](../tests/atcoder/abc234_h.cpp)では、距離条件を満たすすべての点対を出力します。

[ABC413 G](../tests/atcoder/abc413_g.cpp) は壁の座標を2倍し、距離3以下の点対を列挙すると斜めを含む8近傍だけが得られることを使います。Union-Find で壁が経路を遮断しているか判定します。

<a name="example-segment-distance"></a>

## 点や線分までの最短距離を求める

[segment_distance.hpp](../geometry/segment_distance.hpp) の `point_segment_distance(p, a, b)` は点 p から線分 ab まで、`segment_distance(a, b, c, d)` は線分 ab と cd の間の最短距離を返します。線分が交わる場合は 0、両端が同じ場合は点として扱います。どちらも時間・追加メモリ O(1) で、戻り値は `long double` です。各軸での入力座標の最大値と最小値の差が `LONG_MAX` 以下であることが前提です。

```cpp
#include "geometry/segment_distance.hpp"
#include <cassert>

int main() {
    assert(point_segment_distance({2, 3}, {0, 0}, {4, 0}) == 3);
    assert(segment_distance({0, 0}, {4, 0}, {2, -1}, {2, 1}) == 0);
}
```

[ARC042 B の使用例](../tests/atcoder/arc042_b.cpp)のように、点から多角形の境界への距離は各辺への距離の最小値です。
