# 競技プログラミング用 C++23 ライブラリ

各例を `main.cpp` にコピーし、リポジトリのルートで `g++ -std=c++23 -O2 -I. main.cpp -o main` でビルドできます。入力は不要です。添字は 0 始まり、区間は半開区間 `[l, r)` です。

## 配列と集合

### 一点加算と区間和（Fenwick 木）

```cpp
#include "data_structure/fenwick_tree.hpp"
#include <cassert>
#include <vector>

int main() {
    FenwickTree bit(std::vector<long>{2, 3, 5});
    bit.add(1, 4);  // [2, 7, 5]
    assert(bit.sum(2) == 9);
    assert(bit.sum(1, 3) == 12);
    assert(bit.get(1) == 7);
    bit.dump();  // -DLOCAL で [2 7 5] を標準エラーに出力
}
```

### 一点更新と区間最小値（セグメント木）

```cpp
#include "data_structure/segtree.hpp"
#include <cassert>
#include <vector>

int main() {
    RangeMin<> seg(std::vector<long>{4, 1, 3});
    seg.set(1, 6);
    assert(seg.prod(0, 2) == 4);
    assert(seg.all_prod() == 3);
}
```

### 区間加算と区間和（遅延セグメント木）

```cpp
#include "data_structure/lazy_segtree.hpp"
#include <cassert>
#include <vector>

int main() {
    RangeAddSum<> seg(std::vector<long>{1, 2, 3});
    seg.apply(0, 2, 5);  // [6, 7, 3]
    assert(seg.prod(1, 3).sum == 10);
}
```

### 連結判定（Union-Find）

```cpp
#include "data_structure/unionfind.hpp"
#include <cassert>

int main() {
    UnionFind uf(4);
    uf.merge(0, 2);
    uf.merge(2, 3);
    assert(uf.same(0, 3));
    assert(uf.size(0) == 3);
    assert(uf.count() == 2);
}
```

## グラフと木

頂点番号は `int`、重みと木の距離は `long` です。1 始まりの辺を入力する場合は [utility/input.hpp](utility/input.hpp) の `read_graph(n, m)` と `read_weighted_graph(n, m)` が以下の形式に変換します。

### 同じ木で二部彩色・直径・部分木サイズを求める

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

### 重み付き木の最短距離と直径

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

### すべての頂点から最遠点までの距離を求める（全方位木 DP）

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

### 大きな回数だけ遷移する（ダブリング）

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

### 予算内で何歩進めるか（重み付きダブリング）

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

## 列の探索と数え上げ

### 異なる値が 2 種類以下の最長区間（尺取り法）

```cpp
#include "algorithm/two_pointers.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{1, 2, 1, 3, 3};
    std::vector<int> freq(4);
    int kinds = 0;
    auto can_add = [&](int r) { return kinds < 2 || freq[a[r]] > 0; };
    auto add = [&](int r) { if (++freq[a[r]] == 1) ++kinds; };
    auto remove = [&](int l) { if (--freq[a[l]] == 0) --kinds; };
    assert(max_subarray_length(int(a.size()), can_add, add, remove) == 3);
}
```

### 非負の列で総和が 7 以上の最短区間を探す

```cpp
#include "algorithm/two_pointers.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{2, 3, 1, 2, 4, 3};
    long sum = 0;
    auto add = [&](int r) { sum += a[r]; };
    auto remove = [&](int l) { sum -= a[l]; };
    int len = min_subarray_length(int(a.size()), [&] { return sum >= 7; }, add, remove);
    assert(len == 2);  // 末尾の 4, 3
}
```

### 非負の列で総和が 10 以下の区間を数える

```cpp
#include "algorithm/two_pointers.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{10, 5, 2, 6};
    long sum = 0;
    auto can_add = [&](int r) { return sum + a[r] <= 10; };
    auto add = [&](int r) { sum += a[r]; };
    auto remove = [&](int l) { sum -= a[l]; };
    assert(count_subarrays_max(int(a.size()), can_add, add, remove) == 6);
}
```

### 負の値を含む列で総和が指定範囲に入る区間の個数と最短長

```cpp
#include "algorithm/zero_sum_ranges.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{2, -2, 1};
    assert(count_subarray_sum_in_range(a, 0, 1) == 3);
    assert(min_len_subarray_sum_in_range(a, 0, 0) == 2);
}
```

### 転倒数と最長増加部分列の復元

```cpp
#include "algorithm/inversion_num.hpp"
#include "algorithm/lis.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{3, 1, 2, 4};
    assert(inversion_number(a) == 2);
    auto indices = lis_restore(a);
    assert((indices == std::vector<int>{1, 2, 3}));  // 値は 1, 2, 4
}
```

### 長方形の一括加算と領域の総和

```cpp
#include "algorithm/cumulative_sum_2D.hpp"
#include <cassert>

int main() {
    Imos2D<> grid(2, 3);
    grid.add(0, 1, 2, 3, 5);  // 行 [0, 2)、列 [1, 3) に 5 を加算
    grid.build();
    auto sums = grid.to_cumulative_sum();
    assert(sums.sum(0, 0, 2, 3) == 20);
}
```

### 組合せを 998244353 で割った余り

```cpp
#include "math/combination.hpp"
#include <cassert>

int main() {
    Combination<mint998244353> comb;
    assert(comb.C(5, 2).val() == 10);
}
```

### 各位置から先頭と何文字一致するか（Z アルゴリズム）

```cpp
#include "string/z_algorithm.hpp"
#include <cassert>
#include <string>

int main() {
    auto z = z_algorithm(std::string("ababa"));
    assert(z[0] == 5 && z[2] == 3 && z[4] == 1);
}
```
