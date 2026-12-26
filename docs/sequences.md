# 列の探索と数え上げ

[トップ](../README.md) · [ヘッダ・機能一覧](library-index.md#section-sequences)

<details>
<summary>このページの使用例</summary>

- [区間ごとの 0-1 ナップサックをまとめて解く](#example-range-knapsack)
- [条件を満たす組を数える・行ごとの境界を使う](#example-monotone-prefix)
- [異なる値が 2 種類以下の最長区間（尺取り法）](#example-two-pointers)
- [非負の列で総和が 7 以上の最短区間を探す](#example-two-pointers-2)
- [非負の列で総和が 10 以下の区間を数える](#example-two-pointers-3)
- [負の値を含む列で総和が指定範囲に入る区間の個数と最短長](#example-zero-sum-ranges)
- [長さに上限のある区間加算の最小回数](#example-bounded-interval-add)
- [一次元累積和で区間和・累積値を求める](#example-prefix-sums)
- [転倒数と最長増加部分列の復元](#example-inversion-num)
- [二つの列の最小隣接交換回数](#example-adjacent-swap-distance)
- [長方形の一括加算と領域の総和](#example-cumulative-sum-2d)
- [任意次元の箱の中の合計を求める](#example-cumulative-sum-nd)
- [絶対誤差の合計を最小にして非減少列に直す（Slope Trick）](#example-slope-trick)
- [各区間に含まれる値の種類数](#example-range-distinct)
- [各区間の転倒数](#example-range-inversions)
- [区間ごとの出現回数からペア数や三つ組数を求める](#example-range-frequency-sum)
- [左右端の出し入れで区間の答えを求める（Mo 法）](#example-mo)
- [平面上の点を帯ごとに蛇行して巡る](#example-mo-order)
- [区間に含まれない最小の非負整数（mex）](#example-range-mex)
- [同じ値が現れる最短間隔を区間ごとに求める](#example-range-min-equal-distance)
- [区間の最頻値とその出現回数を求める](#example-range-mode)
- [点代入を挟む区間の種類数](#example-range-distinct-with-updates)
- [区間内で k 回以上現れる値の種類数を数える](#example-range-count-at-least)
- [区間内の部分集合で XOR の最大値を求める](#example-range-max-subset-xor)
- [長さを指定して増加部分列を数える](#example-count-increasing-subsequences)
- [共通の更新列に対する並列二分探索](#example-parallel-binary-search)
- [部分和をビット並列で判定・復元する](#example-subset-sum-bitset)
- [正整数を出し入れしながら部分和を数える](#example-dynamic-subset-sum)
- [各区間の最長増加部分列の長さ](#example-range-lis)

- [ランレングス圧縮した2列を展開せずに比較する](#example-run-length-zip)

- [座標圧縮で各要素の順位と復元表を作る](#example-coordinate-compress)
- [順列から値の現在位置を求める](#example-inverse-permutation)

- [一定間隔を空けて選ぶ個数ごとの最大和を求める](#example-max-spaced-sum-by-size)

</details>

<a name="example-max-spaced-sum-by-size"></a>

## 一定間隔を空けて選ぶ個数ごとの最大和を求める

`max_spaced_sum_by_size(weights, gap)` は、選ぶどの二つの添字も `gap` 以上離すとき、**ちょうど** `k` 個を選ぶ最大和を `ans[k]` に返します。負の重みも使えます。`gap` は 1 以上で、選択可能な各集合の和の絶対値は `long` に収まる必要があります。何も選ばない場合の値は 0 です。

```cpp
#include "algorithm/max_spaced_sum_by_size.hpp"
#include <cassert>
#include <vector>

int main() {
    // 1 個なら 7、2 個なら添字 0 と 3 の 5 + 6。
    assert((max_spaced_sum_by_size({5, 7, -3, 6}, 3) == std::vector<long>{0, 7, 11}));
}
```

[ABC383 G](../tests/atcoder/abc383_g.cpp) では、長さ K の区間和をバーの重みにし、始点どうしを K 以上離します。

<a name="example-range-knapsack"></a>

## 区間ごとの 0-1 ナップサックをまとめて解く
品物は `{重さ, 価値}`、質問は `{l, r, 容量}` です。各質問で半開区間 `[l, r)` の品物を高々 1 回ずつ選び、容量以下での最大価値を求めます。全部の質問を一度に渡し、答えは元の順番で返ります。何も選ばない場合の価値は 0 です。

```cpp
#include "algorithm/range_knapsack.hpp"
#include <cassert>
#include <vector>

int main() {
    auto ans = range_knapsack({{2, 4}, {1, 3}, {3, 7}}, {{0, 2, 2}, {1, 3, 4}, {1, 1, 5}});
    assert((ans == std::vector<long>{4, 10, 0}));
}
```

区間が分割点をまたぐときだけ左右の DP を合わせます。各分割点で使う表を再利用するため、全分割点の表を保存する必要はありません。 最大容量を K、品物数を N、質問数を Q とすると、時間 O((K+1)(N log(N+1)+Q))、追加空間 O(N(K+1)+Q) です。[ABC426 G](../tests/atcoder/abc426_g.cpp) が使い方の例です。

<a name="example-prefix-sums"></a>

## 一次元累積和で区間和・累積値を求める

`prefix_sums(a)` は、先頭に 0 を含む長さ n+1 の累積和配列を返します。区間 `[l, r)` の和は `p[r] - p[l]` です。空の列なら `{0}` です。既定の累積値の型は `long` で、`prefix_sums<int>(a)` や `prefix_sums<mint>(a)` のように指定もできます。

値を変換してから足したい場合は `prefix_sums<T>(n, value)` を使います。value(i) を i の昇順に 1 回ずつ呼ぶので、変換後の列を別に作る必要はありません。value(i) 内の式も、必要に応じて `long(a[i]) - x` のように演算前に型を広げます。

```cpp
#include "algorithm/prefix_sums.hpp"
#include <cassert>
#include <string>
#include <vector>

int main() {
    auto p = prefix_sums(std::vector{2, -3, 7});
    assert((p == std::vector<long>{0, 2, -1, 6}));
    assert(p[3] - p[1] == 4);  // [1, 3) の和

    std::string s = "ABCA";
    auto diff = prefix_sums<int>(int(s.size()), [&](int i) {
        return (s[i] == 'B') - (s[i] == 'A');
    });
    assert((diff == std::vector{0, -1, 0, 0, -1}));
}
```

長さ n は `INT_MAX` 未満とし、値の変換・累積途中の和・必要な区間和は指定した型に収まるようにします。時間 O(n+1)、結果を除く追加空間 O(1)（各要素の取得と演算が定数時間の場合）。[ABC321 D](../tests/atcoder/abc321_d.cpp) は価格の先頭 k 個の和を求め、[ABC441 E](../tests/atcoder/abc441_e.cpp) は文字の個数差の累積和から転倒数を数えます。

<a name="example-monotone-prefix"></a>

## 条件を満たす組を数える・行ごとの境界を使う

縦に `h` 通り、横に `w` 通りを並べ、組を選ぶ条件を `ok(i, j)` に書きます。使えるのは、各行を左から見て「真のあとに偽」だけで、次の行の真の個数が増えないときです。

- **何組ある？** → `count_monotone_prefix(h, w, ok)` が全行の合計を `long` で返します。
- **行ごとの境目を使う？** → `for_each_monotone_prefix(h, w, ok, report)`。各行で `report(i, k)` が呼ばれ、`[0, k)` が真、`[k, w)` が偽です。全て真なら `k == w` なので `b[k]` は読めません。

例えば、昇順の 2 列から 1 個ずつ選び、和が 5 以下になる組を数えます。横へ進むと和が増えるか同じなので真は先頭に集まり、縦へ進んでも和は減らないので境界は右に動きません。

```cpp
#include "algorithm/monotone_prefix.hpp"
#include <cassert>
#include <vector>

int main() {
    const std::vector<int> a{1, 3, 5}, b{1, 2, 4};
    int h = int(a.size()), w = int(b.size());  // 縦に a、横に b
    auto ok = [&](int i, int j) { return a[i] + b[j] <= 5; };

    long count = count_monotone_prefix(h, w, ok);
    assert(count == 5);  // a が 1 なら 3 組、3 なら 2 組、5 なら 0 組

    std::vector<int> ends(h);
    for_each_monotone_prefix(h, w, ok, [&](int i, int k) { ends[i] = k; });
    assert((ends == std::vector<int>{3, 2, 0}));
}
```

どちらも前の行の境界から左へ進むだけです。判定は高々 h+w 回、追加空間は O(1)。[ABC389 D](../tests/atcoder/abc389_d.cpp) は円に収まる個数を数えるだけなので `count` 版です。[ABC321 D](../tests/atcoder/abc321_d.cpp) は境界の前後で価格を分け、[ABC246 D](../tests/atcoder/abc246_d.cpp) は最初の偽を候補にするので `for_each` 版です。

[ABC461 D](../tests/atcoder/abc461_d.cpp) では二次元累積和で上下端を固定し、左端を逆順、右端を昇順に並べることで和が上限以下となる範囲を単調境界にします。上限が K と K−1 の個数の差を取ります。

<a name="example-two-pointers"></a>

## 異なる値が 2 種類以下の最長区間（尺取り法）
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

<a name="example-two-pointers-2"></a>

## 非負の列で総和が 7 以上の最短区間を探す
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

[ABC258 E](../tests/atcoder/abc258_e.cpp) は円環の重さを何周も足す部分と1周未満の端数に分け、尺取りで各開始位置から端数を満たす最短区間を得ます。その右端が関数グラフの遷移先になります。

<a name="example-two-pointers-3"></a>

## 非負の列で総和が 10 以下の区間を数える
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

<a name="example-zero-sum-ranges"></a>

## 負の値を含む列で総和が指定範囲に入る区間の個数と最短長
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

<a name="example-inversion-num"></a>

## 転倒数と最長増加部分列の復元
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

[ABC457 G](../tests/atcoder/abc457_g.cpp) は、座標を変換してできた列を非減少部分列に分割する最小個数の問題です。`lis_length(v, true, std::greater<>{})` で最長狭義減少部分列の長さを求めます。

[ABC479 F](../tests/atcoder/abc479_f.cpp) は座標圧縮で人の順位を求め、人同士のすれ違いを転倒数、空きマスとのすれ違いを座標と順位の差で数えます。

[ABC380 G](../tests/atcoder/abc380_g.cpp) ではシャッフル窓の外と中をまたぐ転倒数の総和は変わりません。`inversion_number` で全体の転倒数を求め、Fenwick 木で窓をずらして窓内の転倒数を集計し、その増減の期待値を足します。

<a name="example-adjacent-swap-distance"></a>

## 二つの列の最小隣接交換回数
`adjacent_swap_distance(a, b)` は、隣り合う要素の交換だけで `a` を `b` に一致させる最小回数を返します。値が重複していても使えます。長さや値ごとの個数が違うときは `-1`、空列どうしは `0` です。時間 O(n log(n+1))、追加空間 O(n) です。

- 昇順にするための隣接交換回数だけなら `inversion_number(a)`。
- 任意の二点を交換して安定ソートする回数なら `min_swaps_to_sort(a)`。

[ARC120 C の使用例](../tests/atcoder/arc120_c.cpp)では、各項に添字を足すと、交換後に値を増減する操作が普通の隣接交換になります。

<a name="example-cumulative-sum-2d"></a>

## 長方形の一括加算と領域の総和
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

<a name="example-slope-trick"></a>

## 絶対誤差の合計を最小にして非減少列に直す（Slope Trick）
[algorithm/slope_trick.hpp](../algorithm/slope_trick.hpp) の `SlopeTrick` は初期値が全点で 0 の凸関数を管理します。次の例では、末尾を `x` にしたときの最小コストを `f(x)` とします。直前の値は `x` 以下なので、`prefix_min()` でその最小値を取り、今回の変更コスト `|x - a|` を足します。全体で時間 O(n log(n+2))、空間 O(n) です。

```cpp
#include "algorithm/slope_trick.hpp"
#include <cassert>
#include <initializer_list>

int main() {
    SlopeTrick dp;
    for (long a : {5, 1, 2}) {
        dp.prefix_min();
        dp.add_abs(a);
    }
    assert(dp.min() == 4);  // 例: [1, 1, 2] に直す
    auto [l, r] = dp.argmin();
    assert(l == 2 && r == 2);
    assert(dp.get(3) == 5);  // 末尾を 3 に固定した場合
}
```

前後の差の絶対値を 1 以下にするなら `prefix_min()` を `shift(-1, 1)` に置き換えます。`shift(a, b)` は「現在値 − 直前の値」が a 以上 b 以下となる遷移です。`argmin()` は両端を含み、無限に続く側には `long` の下限・上限を返します。折れ点と取得する値は `long` の範囲内にしてください。`min()`・`argmin()` は O(1)、`get(x)` は全折れ点を走査します。

[ABC307 G](../tests/atcoder/abc307_g.cpp) では、各接頭辞の余剰を隣へ移すコストを絶対値として足し、移動の最小費用を求めます。

<a name="example-range-distinct"></a>

## 各区間に含まれる値の種類数
`range_distinct` は、配列を変更しない場合の問い合わせをまとめて処理します。区間は 0 始まりの半開区間で、答えは問い合わせ順に並びます。長さ n、問い合わせ数 q に対して時間 O((n+q) log(n+2))、追加空間 O(n+q) です。

```cpp
#include "algorithm/range_distinct.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{3, 1, 3, 2, 1};
    auto ans = range_distinct(a, {{1, 4}, {0, 3}, {2, 2}});
    assert((ans == std::vector<int>{3, 2, 0}));
}
```

<a name="example-range-frequency-sum"></a>

## 区間ごとの出現回数からペア数や三つ組数を求める

`range_frequency_sum(a, queries, score)` は、各半開区間 `[l, r)` について値ごとの出現回数 c に `score(c)` を適用した和を返します。追加時・削除時の差分は Mo 法で自動更新するので、**c 個あるときの答え**だけを書けば使えます。

```cpp
#include "algorithm/range_frequency_sum.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    std::vector<int> a{1, 2, 1, 1, 2};
    std::vector<std::pair<int, int>> queries{{0, 5}, {1, 4}, {2, 2}};

    // ABC242 G: 同色のペア数（1 個は 1 組にしか使えない）。
    auto pairs = range_frequency_sum(a, queries, [](long c) { return c / 2; });
    assert((pairs == std::vector<long>{2, 1, 0}));

    // ABC293 G: 同値の 3 個を選ぶ組数。
    auto triples = range_frequency_sum(a, queries, [](long c) { return c * (c - 1) * (c - 2) / 6; });
    assert((triples == std::vector<long>{1, 0, 0}));
}
```

- [ABC242 G](../tests/atcoder/abc242_g.cpp) / [ABC293 G](../tests/atcoder/abc293_g.cpp)
- 列の更新はなく、`score(0) = 0`。前計算では 0 から n までの出現回数のスコアを使うため、全スコアと答えは `long` に収まること。負のスコアも可。
- 比較・スコア計算を O(1) として、時間 O(n log(n+1)+n√(q+1)+q log(q+1))、追加空間 O(n+q)。
- 種類数だけなら `range_distinct`、k 回以上出現する種類数（k は全区間で共通）なら `range_count_at_least` が高速です。出現順や値そのものに依存する集計には `mo` を使います。

<a name="example-mo"></a>

## 左右端の出し入れで区間の答えを求める（Mo 法）

[mo.hpp](../algorithm/mo.hpp) は、列に更新がなく、要素を 1 個出し入れするたびに答えを更新できるときに使います。区間を `[l, r)` でまとめて渡し、`report(id)` で元のクエリ番号に答えを書き戻します。転倒数のように順序が関係する場合は、左右それぞれの追加・削除を渡せます。出現回数だけの集計には `range_frequency_sum` も使えます。

[ABC238 G](../tests/atcoder/abc238_g.cpp) は区間積が立方数かを各素数の指数の剰余で判定し、100以下の素数は累積値、残りは Mo 法で追加・削除しながら非零の種類数を保ちます。

<a name="example-mo-order"></a>

## 平面上の点を帯ごとに蛇行して巡る

`auto order = mo_order(points, block_width);` は、符号付き整数座標の点を訪問する順に元の添字（0 始まり）を返します。`mo` と違い、区間やコールバックは不要です。幅は正の整数で、帯番号は負の座標でも `floor(x / block_width)`。帯番号の昇順に進み、偶数帯は y の昇順、奇数帯は降順、同じ帯・同じ y なら元の添字順です。q 点に対して時間 O(q log(q+1))、追加空間 O(q) です。

[ABC448 F](../tests/atcoder/abc448_f.cpp) では幅 W = 80,000 とし、地点 1 が先頭になるよう巡回順を回転します。座標上限 L = 20,000,000 に対し、帰り道を含む移動距離は次のように抑えられます。

- 横方向：x を「帯の左端 + 帯内のずれ」に分けると、左端は単調に進んで最後に戻るので計 2L 以下。ずれの変化は 1 辺で W 未満なので、横移動は 2L + NW 以下です。
- 縦方向：空の帯も含む 251 本を順に、各帯の上下端（0 と L）まで交互にたどる補助経路を考えます。1 本で L、最後に戻るのに高々 L で計 252L 以下。補助点を飛ばしても距離は増えません。

合計は 254L + NW 以下です。最大の N = 60,000 でも 9,880,000,000 で、制限の 10,000,000,000 に収まります。

[ABC384 G](../tests/atcoder/abc384_g.cpp) は2本の接頭辞長を平面の点とみなして蛇行順に並べます。各軸で1要素ずつ増減し、反対側の接頭辞との絶対差の総和を Fenwick 木で更新します。

<a name="example-inversion-window"></a>

## 窓を動かしながら転倒数を求める
`InversionWindow window(a);` で準備し、`window.move_to(l, r)` で窓を `[l, r)` に移して転倒数を返します。初期状態は空の `[0, 0)`。同値の組は数えず、空区間は 0 です。元の列は固定し、あらかじめ順位に変換するので参照は保持しません。

- 固定長の窓：右へ 1 つずつずらす（[ABC380 G](../tests/atcoder/abc380_g.cpp)）。
- 尺取り：転倒数が上限以下になるまで左端を進める（[ABC452 F](../tests/atcoder/abc452_f.cpp)）。

```cpp
#include "algorithm/inversion_window.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{3, 2, 1, 2};
    InversionWindow window(a);
    assert(window.move_to(0, 3) == 3);
    assert(window.move_to(1, 4) == 1);

    // 転倒数が K 以下の空でない区間数（K >= 0）。
    long k = 1, ans = 0;
    int n = int(a.size());
    for (int l = 0, r = 1; r <= n; ++r) {
        while (window.move_to(l, r) > k) ++l;
        ans += r - l;
    }
    assert(ans == 8);
}
```

構築 O(n log(n+1))、追加空間 O(n)。左右端の移動距離の和を d、異なる値の数を σ として各 `move_to` は O(1+d log(σ+1))。**飛び飛びの区間クエリなら `range_inversions`** を使います。

<a name="example-range-inversions"></a>

## 各区間の転倒数
`range_inversions` は Mo 法と Fenwick 木で、各半開区間の転倒数をまとめて求めます。等しい値の組は数えません。長さ n、問い合わせ数 q に対して時間 O((n√(q+1)+q) log(n+2) + q log(q+1))、追加空間 O(n+q) です。配列全体を 1 回だけ調べる場合は `inversion_number` が使えます。

```cpp
#include "algorithm/range_inversions.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{3, 1, 3, 2, 1};
    auto ans = range_inversions(a, {{1, 4}, {0, 5}, {2, 2}});
    assert((ans == std::vector<long>{1, 6, 0}));
}
```

<a name="example-range-mex"></a>

## 区間に含まれない最小の非負整数（mex）
`range_mex` は更新のない整数列について、各区間 `[l, r)` の mex を問い合わせ順に返します。負数は無視し、空区間の答えは 0 です。長さ n、問い合わせ数 q に対して時間 O((n+q) log(n+2))、追加空間 O(n+q) です。

```cpp
#include "algorithm/range_mex.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{0, 2, 1, 1};
    auto ans = range_mex(a, {{0, 3}, {1, 4}, {2, 2}});
    assert((ans == std::vector<int>{3, 0, 0}));
}
```

<a name="example-range-min-equal-distance"></a>

## 同じ値が現れる最短間隔を区間ごとに求める
`range_min_equal_distance` は、各区間 `[l, r)` にある同じ値の組 `i < j` のうち最小の `j - i` を返します。組がないときは -1 です。配列は更新せず、答えは問い合わせ順です。長さ n、問い合わせ数 q に対して時間 O((n+q) log(n+2))、追加空間 O(n+q) です。

```cpp
#include "algorithm/range_min_equal_distance.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{5, 1, 5, 1, 1};
    auto ans = range_min_equal_distance(a, {{0, 4}, {1, 5}, {1, 3}, {3, 3}});
    assert((ans == std::vector<int>{2, 1, -1, -1}));
}
```

<a name="example-range-mode"></a>

## 区間の最頻値とその出現回数を求める
静的な配列への問い合わせを Mo 法でまとめて処理します。同率なら最小の値を選び、その区間内で最初に出る添字を返します。空区間では添字が `-1`、出現回数が `0` です。

```cpp
#include "algorithm/range_mode.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{4, 2, 4, 2, 3};
    auto ans = range_mode(a, {{0, 4}, {2, 5}, {1, 1}});
    assert(ans[0].index == 1 && a[ans[0].index] == 2 && ans[0].frequency == 2);
    assert(ans[1].index == 3 && ans[1].frequency == 1);
    assert(ans[2].index == -1 && ans[2].frequency == 0);
}
```

<a name="example-range-distinct-with-updates"></a>

## 点代入を挟む区間の種類数
`RangeDistinctEvent<T>::set(p, x)` で 1 要素を代入し、`query(l, r)` でその時点の `[l, r)` に何種類の値があるかを調べます。更新付き Mo 法で一括処理し、問い合わせの答えだけを入力順に返します。空区間は 0 です。値は `T{}` で初期化でき、`<` で比較できるものを使います。列長と操作数の和を N として時間 O(N^(5/3))、追加空間 O(N) です。代入がなければ `range_distinct` が高速です。

```cpp
#include "algorithm/range_distinct_with_updates.hpp"
#include <cassert>
#include <vector>

int main() {
    using E = RangeDistinctEvent<int>;
    std::vector<int> a{2, 5, 2};
    auto ans = range_distinct_with_updates(a, {
        E::query(0, 3), E::set(1, 2), E::query(0, 3),
        E::set(2, 9), E::query(1, 3), E::query(2, 2)
    });
    assert((ans == std::vector<int>{2, 1, 2, 0}));
}
```

<a name="example-range-count-at-least"></a>

## 区間内で k 回以上現れる値の種類数を数える
`range_count_at_least(a, queries, k)` は、各半開区間 `[l, r)` で出現回数が `k` 以上の値が何種類あるかを入力順に返します。`k` は全区間共通の正整数です。各値について右から `k` 番目の出現位置を Fenwick 木で管理し、時間 `O((n+q) log(n+2))`、追加空間 `O(n+q)` で一括処理します。

```cpp
#include "algorithm/range_count_at_least.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    std::vector<int> a{3, 1, 3, 1, 3, 2};
    std::vector<std::pair<int, int>> q{{0, 6}, {2, 5}, {1, 1}};
    auto twice = range_count_at_least(a, q, 2);
    auto thrice = range_count_at_least(a, q, 3);
    assert((twice == std::vector<int>{2, 1, 0}));
    assert(twice[0] - thrice[0] == 1);  // 全体でちょうど 2 回現れるのは 1 だけ
}
```

<a name="example-range-max-subset-xor"></a>

## 区間内の部分集合で XOR の最大値を求める
`range_max_subset_xor(a, queries)` は、各 `{l, r, seed}` に対して `[l, r)` から好きな個数の要素を選び、`seed` と合わせた XOR の最大値を入力順に返します。`seed` は省略すると 0 です。空区間では `seed` をそのまま返します。

値と初期値は同じ整数型の非負値で、`std::uint64_t` なら最上位ビットも使えます。位置付きの XOR 基底を更新しながら右端を走査します。符号を除くビット数を B とすると、時間 `O((n+q+1)B)`、追加空間 `O(n+q+B)` です。

```cpp
#include "algorithm/range_max_subset_xor.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{3, 5, 6};
    auto ans = range_max_subset_xor(a, {{0, 2}, {1, 3, 1}, {2, 2, 9}});
    assert((ans == std::vector<int>{6, 7, 9}));  // 3 ^ 5, 1 ^ 6, 9
}
```

<a name="example-count-increasing-subsequences"></a>

## 長さを指定して増加部分列を数える
最長に限らず、長さがちょうど `k` の部分列を数えます。値が同じでも選んだ位置が異なれば別の部分列です。個数が大きいときはテンプレート引数に剰余型を指定できます。

```cpp
#include "algorithm/count_increasing_subsequences.hpp"
#include "math/modint.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{1, 2, 2, 3};
    assert(count_increasing_subsequences(a, 2) == 5);
    assert(count_increasing_subsequences(a, 2, false) == 6);
    assert(count_increasing_subsequences<mint998244353>(a, 3).val() == 2);
}
```

<a name="example-parallel-binary-search"></a>

## 共通の更新列に対する並列二分探索
更新の先頭何個で条件を初めて満たすかを、全質問まとめて求めます。各質問の判定は時刻に対して単調である必要があります。初期状態は時刻 0、最後まで満たさなければ -1 です。

```cpp
#include "algorithm/parallel_binary_search.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> add{2, 3, 1}, target{0, 4, 6, 7};
    int sum = 0;
    auto ans = parallel_binary_search(int(add.size()), int(target.size()),
        [&] { sum = 0; },
        [&](int i) { sum += add[i]; },
        [&](int j) { return sum >= target[j]; });
    assert((ans == std::vector<int>{0, 2, 3, -1}));
}
```

<a name="example-subset-sum-bitset"></a>

## 部分和をビット並列で判定・復元する
非負整数列から各要素を高々 1 回使います。`subset_sum_bitset(a, limit)` は 0 から `limit` までの可否を一括で返し、`subset_sum_restore(a, target)` は和を作る添字を 1 組復元します。

```cpp
#include "algorithm/subset_sum_bitset.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{3, 5, 9};
    auto ok = subset_sum_bitset(a, 12);
    assert(ok[0] && !ok[6] && ok[8] && ok[12]);
    auto [found, ids] = subset_sum_restore(a, 12);
    assert(found && ids == std::vector<int>({0, 2}));
}
```

<a name="example-dynamic-subset-sum"></a>

## 正整数を出し入れしながら部分和を数える
`DynamicSubsetSum<T>(limit)` は多重集合を空から作り、`add(x)`、`erase(x)` で正整数を 1 個ずつ増減します。`count(s)` は和が `s` になる部分集合の個数です。同じ値を持つ要素も区別し、空集合も数えます。和の上限は構築時に指定し、追加・削除は上限に比例、問い合わせは O(1) です。[ABC321 F の使用例](../tests/atcoder/abc321_f.cpp)では `mint` で数えます。

```cpp
#include "algorithm/dynamic_subset_sum.hpp"
#include "math/modint.hpp"
#include <cassert>

int main() {
    DynamicSubsetSum<mint> dp(4);
    dp.add(2);
    dp.add(2);
    assert(dp.count(2) == 2 && dp.count(4) == 1);
    dp.erase(2);
    assert(dp.count(4) == 0);
}
```

[ABC222 E](../tests/atcoder/abc222_e.cpp) は重軽分解で木の辺ごとの通過回数を集計し、赤・青の通過回数の差を部分和に直して数えます。通過しない辺はそれぞれ 2 通りです。

<a name="example-range-lis"></a>

## 各区間の最長増加部分列の長さ

値に重複があっても使えます。既定では等しい値を続けて選べず、第三引数を `false` にすると最長非減少部分列の長さを求めます。
更新のない列で多数の区間を一括処理するときは `range_lis`、列全体の長さだけなら [`lis_length`](../algorithm/lis.hpp) を使います。

```cpp
#include "algorithm/range_lis.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    std::vector<int> a{3, 1, 2, 2, 4};
    std::vector<std::pair<int, int>> queries{{0, 5}, {1, 4}, {2, 2}};
    assert((range_lis(a, queries) == std::vector<int>{3, 2, 0}));
    assert((range_lis(a, queries, false) == std::vector<int>{4, 3, 0}));
}
```

<a name="example-subset-sum-by-size"></a>

## 選ぶ個数ごとに閾値未満の部分集合を数える

[subset_sum_by_size.hpp](../algorithm/subset_sum_by_size.hpp) の `subset_sum_less_by_size(a, limit)` は、和が `limit` **未満**の部分集合の個数 `count` と、各部分集合の和を足した値 `sum` を選ぶ個数ごとに返します。同じ値があっても添字が別なら別の選択肢です。負の値にも対応します。半分全列挙なので、値が大きくても使えますが、要素数は 40 個程度が目安です。集計値の `sum` は `__int128_t` です。

```cpp
#include "algorithm/subset_sum_by_size.hpp"
#include <cassert>

int main() {
    auto stats = subset_sum_less_by_size({1, 2, 2, 5}, 5);
    // 2 要素を選んで和が 5 未満になるのは、和が 3・3・4 の 3 通り。
    assert(stats[2].count == 3);
    assert(stats[2].sum == 10);
}
```

[ABC464 F の使用例](../tests/atcoder/abc464_f.cpp)では、まだ金庫を開け続ける状態をこの API でまとめ、次に得る金額の期待値を足します。整数の上限を含めたい場合は、`__int128_t(limit) + 1` を閾値にします。

<a name="example-bounded-interval-add"></a>

## 長さに上限のある区間加算の最小回数

`min_bounded_interval_add_count(a, max_len)` は、全要素 0 の列から、1 回につき長さ 1 以上 `max_len` 以下の半開区間 `[l, r)` の各要素に 1 を足して、**ちょうど**非負整数列 `a` を作る最小操作回数を `long` で返します。逆向きに `a` を全て 0 にする区間減算でも同じ回数です。

```cpp
#include "algorithm/bounded_interval_add.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{1, 2, 1, 2};
    // [0, 2), [1, 4), [3, 4) の 3 回。
    assert(min_bounded_interval_add_count(a, 3) == 3);
    assert(min_bounded_interval_add_count(a, 1) == 6);
    assert(min_bounded_interval_add_count(std::vector<long>{}, 1) == 0);
}
```

`max_len >= 1` が必要で、列の長さより大きくても構いません。空列・全て 0 の列は 0 です。`vector<int>` / `vector<long>` を渡せます。列の長さは `int`、各要素と答えは `long` に収まることが条件です。入力列は変更しません。時間 O(n)、追加メモリ O(min(n, max_len)) です。

### 差分からの考え方

差分 `a[i] - a[i - 1]`（`a[-1] = 0` とみなす）は、位置 `i` で開始する区間数から終了する区間数を引いたものです。長さ上限による終了を先に処理し、終了した本数を差分に足します。残る差分が正ならその本数を開始し、負なら古い開始位置の区間から終了させます。古い区間より新しい区間のほうが長く継続できるので、新しい区間を残すほうが有利です。

実装では累積開始数 `dp[t]`（先頭 t 要素まで）を管理します。`k = max_len`、`dp[0] = 0` とすると、次の二つの下界の最大値が答えになります。

- `dp[i] + max(0, a[i] - a[i-1])`：差分の増加だけ新規の区間が必要。
- `dp[max(0, i+1-k)] + a[i]`：位置 i の区間は全て直近 k 個の開始位置で始まっている。

各位置で終了する累計本数を `dp[i+1] - a[i]` とすれば、これは非減少で、期限切れの区間を全て含み、既に開始した本数を超えません。古い順に終了することで両下界を同時に達成できます。実装はリングバッファで必要な過去の値だけ保持します。要素の総和は不要です。

左端から最長の区間を毎回選ぶ方法では、上の例で最初に `[0, 3)` を選ぶと残りが `[0, 1, 0, 2]` となって合計 4 回かかります。[ABC490 E](../tests/atcoder/abc490_e.cpp) では、T シャツのまとめ買いを区間減算に読み替えるだけでこの API を使えます。既存の `min_interval_cover_count` のように区間候補から領域を覆う問題ではなく、位置ごとの回数を完全に一致させる問題です。

<a name="example-interval-assignment"></a>

## 区間に別々の整数を割り当てる

[interval_assignment](../algorithm/interval_assignment.hpp) は、半開区間 `[l, r)` ごとに、その範囲内の整数を高々1個ずつ重複なしで割り当てます。できるだけ多く割り当てた件数を `count` に、元の入力順の割当を `assigned` に返します。空区間や割り当てられなかった区間は `{false, 0}` です。区間数 n に対して時間 O(n log(n+1))、追加メモリ O(n) で、区間の幅には依存しません。

```cpp
#include "algorithm/interval_assignment.hpp"
#include <cassert>

int main() {
    auto result = interval_assignment({{1, 3}, {1, 2}, {1, 2}, {8, 9}});
    assert(result.count == 3);
    assert(result.assigned[0].first && result.assigned[0].second == 2);
}
```

[ABC214 E](../tests/atcoder/abc214_e.cpp) は全区間に割り当てられるか、[ABC325 D](../tests/atcoder/abc325_d.cpp) は処理できる時刻を最大で何件割り当てられるかを求めます。入力が閉区間なら、右端を 1 だけ延ばして半開区間にします。延ばした右端も `long` に収まる必要があります。

<a name="example-run-length-zip"></a>

## ランレングス圧縮した2列を展開せずに比較する

`run_length_zip(a, b, f)` は、展開した長さが等しい2列の `(値, 正の長さ)` を受け取ります。どちらかの値が変わる位置で区切って、左から `f(aの値, bの値, 区間長)` を呼びます。展開は不要で、時間は元の区間数の合計に比例します。

```cpp
#include "utility/util.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    std::vector<std::pair<int, long>> a{{1, 3}, {2, 5}}, b{{1, 4}, {2, 4}};
    long equal = 0;
    run_length_zip(a, b, [&](int x, int y, long len) {
        if (x == y) equal += len;
    });
    assert(equal == 7);
}
```

実戦例：[ABC294 E のコード](../tests/atcoder/abc294_e.cpp)。

<a name="example-coordinate-compress"></a>

## 座標圧縮で各要素の順位と復元表を作る

`coordinate_compress(a)` は、入力と同じ順の 0 始まり順位 `rank` と、重複を除いた昇順の値 `values` を返します。同じ値は同じ順位で、`values[rank[i]]` から元の値に戻せます。元の座標間の距離は保たれません。

```cpp
#include "algorithm/coordinate_compress.hpp"
#include <cassert>
#include <vector>

int main() {
    auto [rank, values] = coordinate_compress(std::vector<long>{40, -10, 40, 7});
    assert((rank == std::vector<int>{2, 0, 2, 1}));
    assert(values[rank[1]] == -10);
}
```

実戦例：[ABC213 C のコード](../tests/atcoder/abc213_c.cpp)。

[ABC232 G](../tests/atcoder/abc232_g.cpp) は `(A_i+B_j) mod M` を円周上の有向距離として捉えます。座標圧縮した円周の隣接点と費用0の乗換辺だけを張ると、完全グラフを作らずに `dijkstra` で最短路を求められます。

<a name="example-inverse-permutation"></a>

## 順列から値の現在位置を求める

`inverse_permutation(p)` は位置から値を引く順列 p を、値から位置を引く順列に変えます。p は `0, 1, ..., n-1` の並べ替えに限り、重複は許しません。空列なら空列です。時間 O(n)、結果を除く追加空間 O(1)。

```cpp
#include "algorithm/inverse_permutation.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> p{2, 0, 1};
    auto pos = inverse_permutation(p);
    assert((pos == std::vector{1, 2, 0}));
    assert(pos[2] == 0);  // 値 2 は 0 番目にある
}
```

1 始まりの入力は `read_vec<int>(n, true)` などで 0 始まりにしてから渡します。元の順列も必要なときや、操作後の順列を逆引きしたいときに便利です。

[ABC279 E](../tests/atcoder/abc279_e.cpp) は全交換後の順列から球ごとの最終位置を求めます。[ABC350 C](../tests/atcoder/abc350_c.cpp) は元の順列と各値の位置を両方持ち、交換するたびに両者を更新します。

<a name="example-cumulative-sum-nd"></a>

## 任意次元の箱の中の合計を求める

`CumulativeSumND<D, T>` は次元数 `D` をコンパイル時に指定する累積和です。各軸を 0 始まりとし、`set` または `add` で値を入れてから `build()` を呼びます。以後は `sum(lo, hi)` で、各軸が半開区間 `[lo[d], hi[d])` の箱の合計を求めます。どれかの軸の幅が 0 なら結果は 0 です。

```cpp
#include "algorithm/cumulative_sum_nd.hpp"
#include <cassert>

int main() {
    CumulativeSumND<3> ps({2, 2, 3});
    ps.set({0, 0, 0}, -2);
    ps.add({1, 0, 2}, 7);
    ps.build();
    assert(ps.sum({0, 0, 0}, {2, 2, 3}) == 5);
    assert(ps.sum({1, 0, 0}, {2, 2, 3}) == 7);
}
```

各軸に境界を 1 つ加えた格子の要素数を `P` とすると、構築は O(DP)、メモリは O(P + D)、問い合わせは O(2^D) です。3次元なら最大8個の角だけを使います。次元や軸の長さが大きいと急に重くなるので、密な低次元の格子に向いています。既存の二次元専用版もそのまま使えます。

実戦例：[ABC366 D のコード](../tests/atcoder/abc366_d.cpp)。
