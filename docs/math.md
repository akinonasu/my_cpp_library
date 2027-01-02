# 数学

[トップ](../README.md) · [ヘッダ・機能一覧](library-index.md#section-math)

<details>
<summary>このページの使用例</summary>

- [2 個を選ぶ組数](#example-choose2)
- [法と組合せの選び方](#example-combination)
- [巨大盤面で少数の壁を避ける経路数](#example-monotone-paths-avoiding)
- [合同式を解く](#example-ext-gcd)
- [床関数の和・添字を掛けた和・二乗和](#example-floor-sum-moments)
- [切り捨ての和と商が一定の区間](#example-floor-sum)
- [分母も一次式の床関数の種類数](#example-floor-linear-fraction)
- [境界時刻を正確な分数として比較する](#example-rational)
- [分母の上限を指定して平方根を近似する](#example-stern-brocot-tree)
- [有理数や実数に近い分数を求める](#example-stern-brocot-tree-2)
- [独自の比較関数で分数を探索する](#example-stern-brocot-tree-3)
- [Stern–Brocot 木をたどる](#example-stern-brocot-tree-4)
- [素因数分解・約数・数論関数](#example-prime)
- [階乗に含まれる素数の指数](#example-factorial-prime-exponent)
- [上限を超えない最小公倍数](#example-lcm-at-most)
- [行列累乗・逆行列と連立一次方程式](#example-matrix)
- [線形漸化式の第 n 項を求める](#example-linear-recurrence)
- [ボスタン–モリ法で遠い項を求める](#example-bostan-mori)
- [各重みを何回でも選んで目標の和を作る](#example-count-unbounded-sum)
- [冪ごとに同じ次数の係数を一括で求める](#example-fps-power-projection)
- [多項式とビット演算の畳み込み](#example-convolution)
- [多項式列の総積を求める](#example-polynomial-product)
- [部分集合畳み込み](#example-subset-convolution)
- [離散対数の最小非負解を求める](#example-discrete-log)
- [連続する整数での値から多項式を補間する](#example-interpolate-consecutive)
- [素数を法とする平方根を求める](#example-mod-sqrt)
- [XOR の連立方程式を解く](#example-solve-gf2)
- [最大公約数・最小公倍数ごとに積を集計する](#example-divisor-convolution)
- [約数・倍数ごとの最大値・最小値などを集計する](#example-divisor-fold)
- [多項式の変数を平行移動する](#example-taylor-shift)
- [等差数列の剰余が指定範囲に入る個数を数える](#example-count-mod-less)
- [合同式の乗法位数を求める](#example-multiplicative-order)
- [巨大な周期の連立合同式（拡張 Garner 法）](#example-crt-mod)
- [オイラー関数の総和](#example-summatory-totient)
- [n が大きく法が合成数のときの組合せ](#example-composite-binomial)
- [長方形内の一次不定方程式の解の個数](#example-count-diophantine)
- [形式的冪級数（FPS）](#example-formal-power-series)
- [任意の法での畳み込み](#example-convolution-mod)
- [2⁶⁴ を法とする畳み込み](#example-convolution-mod-2-64)
- [凸列・凹列の min-plus 畳み込み](#example-min-plus-convolution)
- [任意の点での多点評価と多項式補間](#example-multipoint-evaluation)
- [多項式の商と余り](#example-polynomial-division)
- [連続する整数での値から別の区間の値を求める](#example-shift-of-sampling-points)
- [テトレーションの余りを求める](#example-tetration-mod)
- [ガウス整数の最大公約数を求める](#example-gaussian-gcd)
- [疎行列の行列式](#example-sparse-matrix-det)
- [合成数を含む任意の法での行列式](#example-matrix-det-arbitrary-mod)
- [撹乱順列（モンモール数）を数える](#example-montmort)
- [線形漸化式の遠くの連続項を求める](#example-linear-recurrence-range)
- [行列の特性多項式を求める](#example-characteristic-polynomial)
- [多項式の累積和を求める](#example-prefix-sum-of-polynomial)
- [等比数列にべき乗を掛けた和を求める](#example-exponential-power-sum)
- [余因子行列を求める](#example-adjugate-matrix)
- [素数を法とする k 乗根を求める](#example-kth-root-mod)
- [有限体上で多項式の根を列挙する](#example-polynomial-root-finding)
- [集合冪級数の対数](#example-set-power-series-log)
- [二平方和の表し方を列挙する](#example-two-square-sum)
- [形式的冪級数を合成する](#example-fps-composition)
- [ディリクレ畳み込みの累積和を求める](#example-dirichlet-convolution)
- [素数と原始根を固定して離散対数を求める](#example-fixed-discrete-log)
- [交代行列のパフィアンを求める](#example-pfaffian)
- [形式的冪級数の合成逆元を求める](#example-fps-compositional-inverse)
- [単項式基底から Newton 基底に変換する](#example-newton-basis)
- [二項係数の累積和をまとめて求める](#example-binomial-prefix-sum)
- [二変数の形式的冪級数の逆元を求める](#example-fps-inv-2d)
- [64 ビット整数の Nim 積を求める](#example-nim-product)
- [各変数の次数を制限して多項式を掛ける](#example-multivariate-convolution)
- [生成元から置換群の位数を求める](#example-permutation-group-order)
- [大きな n の階乗を 998244353 で割った余り](#example-large-factorial)
- [ディリクレ積の逆元の累積和を求める](#example-dirichlet-inverse)
- [多項式を法とする逆元](#example-polynomial-inverse)
- [乗法的関数の総和（Min_25 篩）](#example-sum-of-multiplicative-function)
- [完全マッチングの重みの総和を求める（ハフニアン）](#example-hafnian)
- [素数を法として q 二項係数を求める](#example-q-binomial-coefficient)
- [無平方数の個数](#example-count-squarefrees)
- [素数を法として多項式を既約因子に分解する](#example-polynomial-factorization)
- [添字の積を 2 冪で割った余りごとに集計する](#example-mul-mod2n-convolution)
- [小さい素数を法として符号付き第 1 種スターリング数を求める](#example-stirling-first-kind-small-prime)
- [小さい素数を法として第 2 種スターリング数を求める](#example-stirling-second-kind-small-prime)
- [乗法的関数の総和を求める（大きな n）](#example-sum-of-multiplicative-function-large)
- [多項式に集合冪級数を代入する](#example-set-power-series-composition)
- [各軸の端を折り返して多次元配列を畳み込む](#example-multivariate-convolution-cyclic)
- [集合冪級数の各べきと重みの内積を求める](#example-set-power-series-projection)
- [2⁶⁴ 元体での畳み込み](#example-convolution-gf-2-64)
- [多倍長整数で四則演算する](#example-big-integer)
- [多倍長整数を割る](#example-big-integer-division)
- [位置ごとに上下限がある広義単調増加列を数える](#example-count-nondecreasing-sequences)
- [変換長の上限を超える多項式の積](#example-convolution-large)

- [区間内の各整数をまとめて素因数分解する](#example-factorize-range)

- [積の係数から次の項を決める（オンライン畳み込み）](#example-online-convolution)

- [XOR 畳み込みの変換だけを使う](#example-xor-transform)

- [巡回シフトごとの内積をまとめて求める](#example-cyclic-correlation)

- [素因数が小さい整数の個数を数える](#example-count-smooth-numbers)

- [一次式の行列の行列式を多項式として求める](#example-determinant-linear)

</details>

<a name="example-choose2"></a>

## 2 個を選ぶ組数

`choose2(n)` は n 個の要素から異なる 2 個を選ぶ組数を、剰余ではなく `long` の整数で返します。
0 ≤ n ≤ 2³² で使え、0 個・1 個の場合は 0。階乗表の前計算は不要です。

```cpp
#include "utility/util.hpp"
#include <cassert>

int main() {
    assert(choose2(5) == 10);
    int n = 100'000;
    // n * (n - 1) / 2 では int の積があふれる。choose2 は途中の積も安全。
    long pairs = choose2(n);
    assert(pairs == 4'999'950'000L);
}
```

[ABC350 D](../tests/atcoder/abc350_d.cpp) は各連結成分の人数から作れる友達の組数を数えます。

<a name="example-combination"></a>

## 法と組合せの選び方
`mint` の法は 998244353 です。高速版だけを読み込んで `mint` と書いていたコードでは、型名を `fps_mint` に変更してください。両ヘッダを同時に使えます。動的な法は値や階乗表を作る前に設定し、使用中は変更しません。

素数法 p で n < p なら `C`、min(k, n-k) が小さく p 未満なら `C_large`、p 自体が小さいときは `C_lucas` が使えます。`C_lucas` の階乗表は最大 p 要素です。小さい n で法が合成数なら `PascalCombination` を使えます。

```cpp
#include "math/combination.hpp"
#include "math/modint_fast.hpp"
#include <cassert>

int main() {
    Combination<mint> comb;
    assert(comb.C(5, 2) == 10);
    assert(comb.multinomial({2, 1, 2}) == 30);
    assert(comb.C_large(1'000'000'000'000L, 1) == mint(1'000'000'000'000L));
    Combination<StaticModInt<7>> small;
    assert(small.C_lucas(10, 8) == 3);
    dmint::set_mod(12);
    PascalCombination<dmint> table(10);
    assert(table.C(10, 2) == 9);
    assert(fps_mint(2).inv().val() == mint(2).inv().val());
}
```

[ABC470 F](../tests/atcoder/abc470_f.cpp) は Union-Find で連結成分を求め、`multinomial` で成分の文字の並べ方を数えます。すべての成分で文字が相異なる場合だけ、交換回数の偶奇により半分になります。

<a name="example-monotone-paths-avoiding"></a>

## 巨大盤面で少数の壁を避ける経路数

`count_monotone_paths_avoiding<Mint>(h,w,blocked)` は (0,0) から (h-1,w-1) まで右・下に進み、壁を通らない経路数を返します。壁は 0 始まりの (行,列) の組で、重複可。始点や終点が壁なら 0 です。h,w>0、法は素数、h+w-2 < Mint::mod() が必要です。

```cpp
#include "math/count_monotone_paths_avoiding.hpp"
#include <cassert>

int main() {
    using M = mint1000000007;
    assert(count_monotone_paths_avoiding<M>(3, 3, {}) == 6);
    assert(count_monotone_paths_avoiding<M>(3, 3, {{1, 1}}) == 2);
    assert(count_monotone_paths_avoiding<M>(3, 3, {{0, 0}}) == 0);
}
```

B を壁の入力数とすると O(H+W+B²+log mod) 時間、O(H+W+B) 空間です。壁が少数だけ列挙されるとき向けで、密な小盤面では普通のマスDPも検討します。[ABC034 C](../tests/atcoder/abc034_c.cpp) の壁なしの二項係数を [EDPC Y](../tests/atcoder/dp_y.cpp) で一般化しています。

<a name="example-ext-gcd"></a>

## 合同式を解く
解は最小非負解と周期の組です。法が互いに素でなくても使えます。解なしは `{-1, 0}`、空の連立合同式は `{0, 1}` です。法の最小公倍数が `long` に収まることが条件です。

```cpp
#include "math/ext_gcd.hpp"
#include <cassert>

int main() {
    assert(mod_inv(3, 11) == 4 && mod_inv(6, 9) == -1);
    auto [x, period] = linear_congruence(6, 8, 14);  // 6x ≡ 8 (mod 14)
    assert(x == 6 && period == 7);
    auto [r, m] = crt({2, 4}, {6, 8});  // x ≡ 2 (mod 6), x ≡ 4 (mod 8)
    assert(r == 20 && m == 24);
    assert(crt({0, 1}, {2, 4}).first == -1);
}
```

<a name="example-floor-sum-moments"></a>

## 床関数の和・添字を掛けた和・二乗和
`floor_sum_moments(n, m, a, b)` は、`0 ≤ i < n`、`y = floor((a*i+b)/m)` に対する `Σy`、`Σi*y`、`Σy²` を一度に求めます。分母 `m > 0`、`a, b` は負でもかまいません。各結果は符号付き 128 ビットに収まる必要があります。

```cpp
#include "math/floor_sum_moments.hpp"
#include <cassert>

int main() {
    auto [sum, weighted_sum, square_sum] = floor_sum_moments(5, 3, 2, -1);
    // 床関数の値は -1, 0, 1, 1, 2。
    assert(sum == 3 && weighted_sum == 13 && square_sum == 7);
}
```

[ABC402 G](../tests/atcoder/abc402_g.cpp) は、2つの剰余の積を展開し、床関数の差が 0 か 1 であることを使って二乗和に帰着させる例です。

<a name="example-floor-sum"></a>

## 切り捨ての和と商が一定の区間
```cpp
#include "math/floor_sum.hpp"
#include "utility/util.hpp"
#include <cassert>

int main() {
    // i = 0, 1, 2, 3 について floor((6i+3)/10) を足す
    assert(floor_sum(4, 10, 6, 3) == 3);
    assert(floor_sum(3, 2, -1, 0) == -2);
    long sum = 0;
    for_each_quotient(10, [&](long l, long r, long q) {
        sum += (r - l) * q;  // [l, r) の全 i で 10/i == q
    });
    assert(sum == 27);
}
```

<a name="example-floor-linear-fraction"></a>

## 分母も一次式の床関数の種類数

`count_distinct_floor_fraction(a, b, c, d, l, r)` は整数 k ∈ [l,r) に対する floor((ak+b)/(ck+d)) の異なる値の個数を返します。空区間は0。係数・添字は負でもよく、区間内の全整数 k で分母が非零、答えが long に収まることが条件です。非整数の極をまたいで分母の符号が変わっても使えます。負の分数も数学的な floor（負の無限大向き）で丸めます。

```cpp
#include "math/floor_linear_fraction.hpp"
#include <cassert>

int main() {
    // 10/k (k=1..10) の商は 10, 5, 3, 2, 1 の5種類。
    assert(count_distinct_floor_fraction(0, 10, 1, 0, 1, 11) == 5);
    // 分母が定数の場合。floor(k/2), k=-1,0 は -1,0 の2種類。
    assert(count_distinct_floor_fraction(1, 0, 0, 2, -1, 1) == 2);
    // 分母の符号が変わる。floor(k/(2k+1)), k=-2,-1,0 は 0,1,0。
    assert(count_distinct_floor_fraction(1, 0, 2, 1, -2, 1) == 2);
}
```

[ABC491 F](../tests/atcoder/abc491_f.cpp) は両端を含むため `count_distinct_floor_fraction(A,B,C,D,L,R+1)` と呼ぶだけです。

考え方：分母の絶対値が小さい側から進むと、丸める前の隣接項の差の絶対値は |ad−bc| / (|ck+d|·|c(k+1)+d|) で非増加になります。差が1以上の前半は毎回新しい床値が現れ、差が1未満の後半は値を飛ばさないため端点の床値の差＋1で種類数を求められます。この境界を二分探索します。極をまたぐときは符号ごとに分割し、両枝で水平漸近線 a/c に最も近い床値が同じなら重複を1引きます。

時間 O(log(r-l+2))、追加空間 O(1)。浮動小数点を使わず、分母の積を作らないことで128bitの中間積のオーバーフローも避けます。

- 値の**種類数**だけ：`count_distinct_floor_fraction`
- 固定分母の床値の**総和**：`floor_sum`
- `n/k` の等商区間を**列挙**：`for_each_quotient`

<a name="example-rational"></a>

## 境界時刻を正確な分数として比較する

[Rational](../math/rational.hpp) は分子・分母を既約分数で持ち、計算や比較を丸めずに行います。約分後の分子と正の分母が `long` に収まる範囲で使えます。[ABC274 F のコード](../tests/atcoder/abc274_f.cpp)では、閉区間へ入る時刻と出る時刻を正確に並べ、同時なら入る魚を足してから出る魚を引きます。分母に上限をつけて値を近似したい場合は、下の Stern–Brocot 木を使います。

[ABC479 G](../tests/atcoder/abc479_g.cpp) は比例条件を原点を通る直線に置き換え、傾きを重み付き中央値として求めます。有理数と外積で丸め誤差のない答えを計算します。

<a name="example-stern-brocot-tree"></a>

## 分母の上限を指定して平方根を近似する
`sqrt_approximation(n, m)` は、`1 <= q <= m` の範囲で `|√n - p/q|` が最小になる既約分数を `{p, q}` で返します。平方根を浮動小数点数に変換せず、Stern–Brocot 木の同じ向きへの移動を連分数でまとめます。時間 O(log(n+2) + log(m+1))、追加空間 O(1) です。

```cpp
#include "math/stern_brocot_tree.hpp"
#include <cassert>
#include <utility>

int main() {
    auto [p, q] = sqrt_approximation(2, 100);
    assert(p == 140 && q == 99);

    auto [lo, hi] = sqrt_bounds(2, 10);
    assert((lo == std::pair{7L, 5L}));   // √2 以下で最大
    assert((hi == std::pair{10L, 7L}));  // √2 以上で最小
    assert(sqrt_approximation(2, 10) == lo);
    assert((sqrt_approximation(49, 10) == std::pair{7L, 1L}));
}
```

`n >= 0`、`m >= 1` が必要です。既定の分母上限は 1,000,000 です。分子が `long` を超え得るときは `sqrt_approximation<__int128_t>(n, m)` や `sqrt_bounds<__int128_t>(n, m)` を使います。分母はどちらも `long` です。

<a name="example-stern-brocot-tree-2"></a>

## 有理数や実数に近い分数を求める
Python の `Fraction.limit_denominator` と同様に、同じ誤差なら分母が小さい方、それも同じなら値が小さい方を選びます。整数の比は `limit_denominator(分子, 分母, 上限)` または `limit_denominator({分子, 分母}, 上限)` と書けます。実数版は渡された `long double` の二進値を近似します。

```cpp
#include "math/stern_brocot_tree.hpp"
#include <cassert>
#include <numbers>
#include <utility>

int main() {
    auto a = limit_denominator(314159265, 100000000, 1000);
    assert((a == std::pair{355L, 113L}));
    assert((limit_denominator({-1, 2}, 1) == std::pair{-1L, 1L}));
    assert((limit_denominator(std::numbers::pi_v<long double>, 10) == std::pair{22L, 7L}));
}
```

<a name="example-stern-brocot-tree-3"></a>

## 独自の比較関数で分数を探索する
`stern_brocot_search(m, compare)` は、分母が `1` 以上 `m` 以下の非負の既約分数から、目標値以下で最大の `lo` と目標値以上で最小の `hi` を返します。どちらも `{分子, 分母}` です。目標値と完全に一致する分数があれば `lo == hi` になります。

目標値を直接計算できなくても、候補 `p/q` との大小を判定できれば使えます。`compare(p, q)` は次の表に従って符号を返します。差の値をそのまま返せるので、`-1` や `1` にそろえる必要はありません。

| 候補と目標値の関係 | 戻り値 | 目標が √2 のとき |
|---|---|---|
| 候補が小さい | 負 | p² − 2q² < 0 |
| 一致する | 0 | p² − 2q² = 0 |
| 候補が大きい | 正 | p² − 2q² > 0 |

#### √2 を挟む分数を求める

非負の分数では `p/q < √2` と `p² < 2q²` が同値です。整数のまま比較できるので、平方根の丸め誤差が入りません。

```cpp
#include "math/stern_brocot_tree.hpp"
#include <cassert>
#include <cstdint>
#include <utility>

int main() {
    auto compare = [](long p, long q) {
        return __int128_t(p) * p - __int128_t(2) * q * q;
    };
    auto [lo, hi] = stern_brocot_search(10, compare);
    assert((lo == std::pair{7L, 5L} && hi == std::pair{10L, 7L}));

    // 第 3 引数を指定すると、分子にも上限を付けられる。
    auto [a, b] = stern_brocot_search(100, compare, 100);
    assert((a == std::pair{41L, 29L} && b == std::pair{99L, 70L}));
}
```

`stern_brocot_search(m, compare, max_num)` の分子上限 `max_num` は省略すると `long` の最大値です。上側に候補がない場合、`hi` は正の無限大を表す `{1, 0}` になります。

分母だけに上限がある平方根の問題では、最も近い **1 つ** を求める場合は `sqrt_approximation(n, m)`、上下の **両方** を求める場合は `sqrt_bounds(n, m)` も使えます。

#### 立方根や黄金比に応用する

∛5 には `p³ − 5q³`、黄金比には方程式 `x² − x − 1 = 0` に `x = p/q` を代入して得られる `p² − pq − q²` を使います。候補を小さい順に見たとき、戻り値の符号が負から正へ一度だけ切り替わるようにします。途中の積や差が `__int128_t` に収まる範囲で使ってください。

```cpp
#include "math/stern_brocot_tree.hpp"
#include <cassert>
#include <cstdint>
#include <utility>

int main() {
    long n = 5;
    auto [lo, hi] = stern_brocot_search(100, [n](long p, long q) {
        return __int128_t(p) * p * p - __int128_t(n) * q * q * q;
    });
    assert((lo == std::pair{53L, 31L} && hi == std::pair{171L, 100L}));

    auto [a, b] = stern_brocot_search(100, [](long p, long q) {
        return __int128_t(p) * p - __int128_t(p) * q - __int128_t(q) * q;
    });
    assert((a == std::pair{144L, 89L} && b == std::pair{89L, 55L}));
}
```

<a name="example-stern-brocot-tree-4"></a>

## Stern–Brocot 木をたどる
木の移動を自分で指定する場合は `SternBrocotTree` を使います。

```cpp
#include "math/stern_brocot_tree.hpp"
#include <cassert>
#include <cstdint>
#include <utility>

int main() {
    // 分母 10 以下で 3/7 に最も近い上下の分数を、分子 2 以下に制限して求める。
    auto [lo, hi] = stern_brocot_search(10, [](long p, long q) {
        return __int128_t(7) * p - __int128_t(3) * q;
    }, 2);
    assert((lo == std::pair{2L, 5L} && hi == std::pair{1L, 2L}));

    SternBrocotTree tree;  // 根は 1/1
    tree.go_right(2);      // 3/1
    tree.go_left(3);       // 9/4
    assert((tree.value() == std::pair{9L, 4L}));
}
```

<a name="example-count-smooth-numbers"></a>

## 素因数が小さい整数の個数を数える
`count_smooth_numbers(n, p)` は `[1,n]` にある、素因数がすべて p 以下の整数の個数を返します。n は非負の `long`、p は 0 以上 100 以下です。n が 1 以上なら、素因数を持たない 1 も数えます。素数を2組に分け、各組だけを使った積を列挙して組み合わせるため、積の候補が多い入力では時間とメモリが増えます。

```cpp
#include "math/count_smooth_numbers.hpp"
#include <cassert>

int main() {
    assert(count_smooth_numbers(36, 3) == 14);
}
```

[ABC300 G](../tests/atcoder/abc300_g.cpp) が使い方の例です。

<a name="example-prime"></a>

## 素因数分解・約数・数論関数
上限が小さく問い合わせが多いときは `PrimeSieve`、大きな整数を単発で扱うときは `prime::` の関数を使えます。

```cpp
#include "math/prime.hpp"
#include <cassert>

int main() {
    PrimeSieve sieve(100);
    auto phi = sieve.totient_table();
    auto mu = sieve.mobius_table();
    assert(phi[12] == 4 && mu[12] == 0 && mu[30] == -1);
    assert(prime::divisor_count(12) == 6 && prime::divisor_sum(12) == 28);
    assert(prime::factorize(1'000'000'007L * 13).size() == 2);
}
```

[ABC445 E](../tests/atcoder/abc445_e.cpp) は素因数分解と `DistinctTopK<2, int>` を組み合わせて、素数ごとに除外したときの指数の減少量を求めます。

[ABC371 G](../tests/atcoder/abc371_g.cpp) は置換の閉路を共通の回数だけ回転させます。閉路長を素因数分解し、既に選んだ回転回数の条件を素数冪ごとの剰余で持つと、巨大な最小公倍数を作らずに辞書順最小化できます。

<a name="example-factorial-prime-exponent"></a>

## 階乗に含まれる素数の指数
`prime::factorial_prime_exponent(n, p)` は `n!` の素因数分解で素数 `p` が何個含まれるかを返します。n は非負、p は素数と分かっている値（2 以上）です。階乗や p のべき乗を直接作らず、時間 O(1 + logₚ(n+1))、追加空間 O(1) で求めます。

```cpp
#include "math/prime.hpp"
#include <cassert>

int main() {
    assert(prime::factorial_prime_exponent(10, 2) == 8);
    assert(prime::factorial_prime_exponent(10, 5) == 2);
    assert(prime::factorial_prime_exponent(0, 2) == 0);
}
```

- [ABC052 C](../tests/atcoder/abc052_c.cpp)：N! の各素数指数に 1 を足して掛け、約数の個数を求める。
- [ABC148 E](../tests/atcoder/abc148_e.cpp)：偶数の二重階乗は 2^(N/2) × (N/2)!。末尾の 0 の個数を 5 の指数として求める。

<a name="example-lcm-at-most"></a>

## 上限を超えない最小公倍数
`lcm_at_most(a, b, limit)` は非負の long 整数を受け取り、最小公倍数が limit 以下ならその値、超えるなら -1 を返します。0 を含めば最小公倍数は 0。上限と等しい値も成功です。積を作る前に上限を確認するため、long に収まらない LCM を誤って計算しません。時間 O(log(min(a,b)+2))、追加空間 O(1)。

```cpp
#include "utility/util.hpp"
#include <cassert>

int main() {
    assert(lcm_at_most(6, 10, 30) == 30);
    assert(lcm_at_most(6, 10, 29) == -1);
    assert(lcm_at_most(0, 10, 0) == 0);
}
```

[典型90 038](../tests/atcoder/typical90_038.cpp) は LCM を直接上限と比較し、[ABC150 D](../tests/atcoder/abc150_d.cpp) は正整数の LCM を累積して候補範囲を超えたら終了します。後者では 2 の素数指数が揃う条件も別に判定します。途中で 0 が現れる可能性のある列では、途中の LCM が上限を超えたことだけで最終結果を打ち切れません。

<a name="example-matrix"></a>

## 行列累乗・逆行列と連立一次方程式
`rank`・`det`・`solve` には素数法の ModInt など、正確に除算できる型を使います。`solve` は解が複数あるとき自由変数を 0 にして 1 つ返します。

正方行列の `inverse()` は `{成功, 逆行列}` を返し、特異なら `{false, {}}` です。`solve_all(b)` は `{成功, 特解, 核の基底}` を返します。解がある場合、特解に基底の任意の線形結合を加えたものが解の全体です。基底を求める分だけ、自由変数の個数 × 列数の時間と空間が追加でかかります。どちらも `solve` と同じく素数法などの体で使います。

```cpp
#include "math/matrix.hpp"
#include "math/modint.hpp"
#include <cassert>

int main() {
    Matrix<mint> a{{1, 1}, {1, 0}};
    assert(a.pow(10)[0][1] == 55);
    assert(a.rank() == 2 && a.det() == -1);
    auto [ok, x] = a.solve({5, 3});
    assert(ok && x[0] == 3 && x[1] == 2);
    auto [regular, inv] = a.inverse();
    assert(regular && inv[1][1] == -1);
    Matrix<mint> b{{1, 2}};
    auto [found, c, basis] = b.solve_all({3});
    assert(found && c[0] == 3 && c[1] == 0);
    assert(basis.size() == 1 && basis[0][0] == -2 && basis[0][1] == 1);
}
```

<a name="example-linear-recurrence"></a>

## 線形漸化式の第 n 項を求める
係数は直前の項から順に並べます。次数 k のとき第 n 項を O(k² log(n+2)) で求められます。係数が未知で次数が高々 k と分かる場合は、先頭 2k 項から `berlekamp_massey` で復元できます。

```cpp
#include "math/polynomial/linear_recurrence.hpp"
#include "math/modint.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<mint> a{0, 1, 1, 2, 3, 5, 8, 13};
    auto c = berlekamp_massey(a);
    assert((c == std::vector<mint>{1, 1}));
    assert(linear_recurrence({0, 1}, c, 10) == 55);
}
```

<a name="example-bostan-mori"></a>

## ボスタン–モリ法で遠い項を求める
法が `998244353` なら、次数 d の漸化式の第 n 項を、畳み込みを使って O(d log(d+2) log(n+2)) で求められます。添字は 0 始まりです。係数が未知なら `infer_linear_recurrence_nth` がベルレカンプ–マッセイ法で推定します。真の次数が高々 d なら先頭 2d 項で復元できますが、十分な項がないと外挿は保証されません。別の法や除算を使えない型で係数が既知なら、上の `linear_recurrence` を使えます。

```cpp
#include "math/polynomial/bostan_mori.hpp"
#include <cassert>

int main() {
    // a[i] = a[i-1] + a[i-2]、a[0] = 0、a[1] = 1。
    assert(linear_recurrence_nth({0, 1}, {1, 1}, 10) == 55);
    assert(infer_linear_recurrence_nth({0, 1, 1, 2}, 10) == 55);
    // 生成関数 x / (1 - x - x^2) の x^10 の係数を直接求める。
    assert(bostan_mori({0, 1}, {1, -1, -1}, 10) == 55);
}
```

重み付きの非負整数解を数えるときは、次の `count_unbounded_sum` が内部で `polynomial_product` と `bostan_mori` を使います。

<a name="example-count-unbounded-sum"></a>

## 各重みを何回でも選んで目標の和を作る

`count_unbounded_sum(weights, target)` は、各重みを何個使うか決めて、重み付き和がちょうど `target` になる非負整数ベクトルの個数を法998244353の `int` で返します。同じ重みでも別々の変数とし、選ぶ順序は数えません。

重みは正の `int`、目標は `long`。負の目標は0通り、目標0は1通りです。
正の目標に使える重みがない場合や、使える重みの最大公約数で目標が割り切れない場合は0通りです。それ以外では、目標を超える重みを除き、最大公約数で割った後の総和 D が 2²²−1 以下であることが条件です。目標が巨大で D が小さい問題に向き、D が大きく目標が小さい場合は通常の完全ナップサック DP が適します。

```cpp
#include "math/count_unbounded_sum.hpp"
#include <cassert>

int main() {
    // x + 2*y = 3 → (3,0), (1,1)
    assert(count_unbounded_sum({1, 2}, 3) == 2);
    // 2*x + 2*y = 4 → (0,2), (1,1), (2,0)
    assert(count_unbounded_sum({2, 2}, 4) == 3);
    // 2*x + 3*y <= 4 → 余り用の変数 z を加えて 2*x+3*y+z=4
    assert(count_unbounded_sum({2, 3, 1}, 4) == 4);
}
```

[ABC198 F](../tests/atcoder/abc198_f.cpp) は立方体の回転で同じ値を取る面の閉路長を重みにし、各回転で固定される割り当てを数えます。
[ABC436 G](../tests/atcoder/abc436_g.cpp) は不等式を余り用の重み1の変数を追加して等式に直します。

<a name="example-fps-power-projection"></a>

## 冪ごとに同じ次数の係数を一括で求める
`fps_power_projection(f, g, n)` は、`i = 0, ..., n` について `g(x) f(x)^i` の `x^n` の係数を、法 998244353 でまとめて返します。係数は昇べき順で、足りない高次の係数は 0 とみなします。通常の形式的冪級数向けで、集合冪級数の演算とは異なります。 時間 O((n+1) log²(n+2))、追加空間 O(n+1) です。

```cpp
#include "math/polynomial/fps_power_projection.hpp"
#include <cassert>
#include <vector>

int main() {
    // (1+x)^(i+1) の x^2 の係数を i = 0, 1, 2 で求める。
    assert((fps_power_projection({1, 1}, {1, 1}, 2) == std::vector<int>{0, 1, 3}));
}
```

[ABC439 G](../tests/atcoder/abc439_g.cpp) では、出目を表す確率母関数の冪から到達前の確率をまとめて求めます。

[ABC345 G](../tests/atcoder/abc345_g.cpp) では、未到達の確率を全ターンについて求め、隣り合うターンの差から到達時刻の分布を得ます。

<a name="example-convolution"></a>

## 多項式とビット演算の畳み込み
`convolution` は添字の和で集計し、法は 998244353、結果は最大 2²³ 項です。ビット演算の畳み込みは長さが同じ 2 冪の配列を使い、添字の OR・AND・XOR で集計します。整数では変換途中の値も型に収まるようにしてください。

```cpp
#include "math/convolution/convolution.hpp"
#include "math/convolution/bitwise_convolution.hpp"
#include <cassert>
#include <vector>

int main() {
    assert((convolution({1, 2, 3}, {4, 5}) == std::vector{4, 13, 22, 15}));
    std::vector<long> a{1, 2}, b{3, 4};
    assert((or_convolution(a, b) == std::vector<long>{3, 18}));
    assert((and_convolution(a, b) == std::vector<long>{13, 8}));
    assert((xor_convolution(a, b) == std::vector<long>{11, 10}));
}
```

<a name="example-cyclic-correlation"></a>

## 巡回シフトごとの内積をまとめて求める
`cyclic_correlation(a, b)` は同じ長さ n の列を受け取り、`c[s] = Σ a[(i+s)%n] * b[i]` を法 998244353 で返します。長さは 2 の冪でなくてもよく、上限は 2²² です。両方が空なら空を返します。

```cpp
#include "math/convolution/cyclic_correlation.hpp"
#include <cassert>
#include <vector>

int main() {
    assert((cyclic_correlation({1, 3, 0}, {2, 1, 3}) == std::vector<int>{5, 9, 10}));
}
```

片方を反転して線形畳み込みを一度だけ行い、端を折り返します。時間 O(n log(n+1))、追加空間 O(n) です。[ABC291 G](../tests/atcoder/abc291_g.cpp) では両方のビットが 0 になる組をシフトごとに数えます。

<a name="example-xor-transform"></a>

## XOR 畳み込みの変換だけを使う
`xor_transform(a)` は長さが 2 の冪の配列をその場で Walsh–Hadamard 変換し、`xor_transform(a, true)` で逆変換します。途中の加減算が要素型に収まり、逆変換では配列長で正確に割れるか、法の下で配列長の逆元がある必要があります。時間は O(n log n)、追加空間は O(1) です。

```cpp
#include "math/convolution/bitwise_convolution.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<long> a{1, 2, 3, 4};
    xor_transform(a);
    assert((a == std::vector<long>{10, -2, -4, 0}));
    xor_transform(a, true);
    assert((a == std::vector<long>{1, 2, 3, 4}));
}
```

[ABC367 G](../tests/atcoder/abc367_g.cpp) では整数の出現回数を順変換し、変換先ごとに法の下で答えを計算してから逆変換します。

[ABC212 H](../tests/atcoder/abc212_h.cpp) は山の個数ごとの XOR 畳み込みを `xor_transform` で変換し、`geometric_power_sum` で1回から N 回までまとめて計算します。逆変換の非零 XOR の係数和が勝つ組数です。

<a name="example-polynomial-product"></a>

## 多項式列の総積を求める
`polynomial_product(fs)` は、係数が低い次数から並んだ多項式をすべて掛け、法 998244353 で係数を返します。空積は `{1}`、空の因子を含む場合は空の列を返します。末尾の係数が 0 でも省略しません。結果は最大 2²³ 項です。

```cpp
#include "math/polynomial/polynomial_product.hpp"
#include <cassert>
#include <vector>

int main() {
    // (1 + x)(1 + 2x)(1 + 3x)。
    assert((polynomial_product<int>({{1, 1}, {1, 2}, {1, 3}}) == std::vector{1, 6, 11, 6}));
}
```

色ごとの包除原理をまとめる [ABC462 G](../tests/atcoder/abc462_g.cpp) と、確率の母関数を掛け合わせる [ABC473 G](../tests/atcoder/abc473_g.cpp) の両方で使えます。

[ARC115 D](../tests/atcoder/arc115_d.cpp) は連結成分ごとの奇数次数頂点の選び方を二項係数で表し、母関数の積にします。全域森の外の辺の選択は独立です。

[ABC331 G](../tests/atcoder/abc331_g.cpp) は未収集のラベル集合の枚数を多項式の次数にし、包除の符号つき係数から全種類が揃うまでの期待値を求めます。

<a name="example-subset-convolution"></a>

## 部分集合畳み込み
`subset_convolution(a, b)[s]` は、集合 `s` を重ならない 2 組に分け、片方を `a`、残りを `b` に割り当てた積の総和です。OR 畳み込みと違い、両方に同じビットが立つ組は数えません。空集合は添字 0 です。

```cpp
#include "math/convolution/subset_convolution.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<long> a{1, 2, 3, 4}, b{5, 6, 7, 8};
    auto c = subset_convolution(a, b);
    assert((c == std::vector<long>{5, 16, 22, 60}));
    // c[3] = 1×8 + 2×7 + 3×6 + 4×5
}
```

長さが等しい 2 冪の配列を使います。空配列同士なら空配列を返します。長さを n = 2ᵐ とすると時間 O(n(m+1)²)、追加空間 O(n(m+1))。作業表 2 枚の要素数は合計 (m+2)n です。整数では最終結果だけでなく変換中の和・差・積も型に収まることが必要です。除算はないので、合成数を法とする ModInt も使えます。

<a name="example-discrete-log"></a>

## 離散対数の最小非負解を求める
`discrete_log(a, b, m)` は `a^x ≡ b (mod m)` を満たす最小の非負整数を返します。解がなければ `-1` です。正の法なら、底と法が互いに素でなくても使えます。期待時間・追加空間は O(√m) で、大きな法ではメモリに注意してください。

```cpp
#include "math/discrete_log.hpp"
#include <cassert>

int main() {
    assert(discrete_log(2, 8, 12) == 3);   // 2^3 ≡ 8。以降も 4 と 8 を繰り返す
    assert(discrete_log(2, 0, 12) == -1);
    assert(discrete_log(0, 1, 7) == 0);    // 0^0 = 1
}
```

<a name="example-interpolate-consecutive"></a>

## 連続する整数での値から多項式を補間する
`interpolate_consecutive(y, x)` は `y[i] = f(i)` を満たす次数 `n` 未満の多項式の `f(x)` を求めます。空列なら 0 です。加減乗算は O(n)、除算は高々 1 回、追加空間は O(n) です。`(n-1)!` が可逆な型を使います。素数法 `p` の場合は `n <= p` が条件です。

```cpp
#include "math/polynomial/interpolate_consecutive.hpp"
#include "math/modint.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<mint> y{0, 1, 5, 14};  // f(x) = 1² + 2² + ... + x²
    assert(interpolate_consecutive(y, 10) == 385);
    assert(interpolate_consecutive(y, mint(2)) == 5);
}
```

<a name="example-mod-sqrt"></a>

## 素数を法とする平方根を求める
`mod_sqrt(a, p)` は `x² ≡ a (mod p)` を満たす最小の非負整数を返します。解がない場合は `-1` です。法は素数に限ります。素数判定は行いません。

```cpp
#include "math/mod_sqrt.hpp"
#include <cassert>

int main() {
    assert(mod_sqrt(10, 13) == 6);  // 6 と 7 のうち小さい方
    assert(mod_sqrt(-3, 13) == 6);
    assert(mod_sqrt(2, 13) == -1);
    assert(mod_sqrt(0, 2) == 0);
}
```

<a name="example-solve-gf2"></a>

## XOR の連立方程式を解く
`solve_gf2(n, a, b)` は、変数の個数を `n`、係数の各行を 01 文字列、右辺を 0 または 1 の配列で受け取ります。行を 64 ビットずつまとめて消去するため、変数が 64 個を超えても使えます。解があるときの解の個数は 2 の `n - rank` 乗です。

全解が必要なら `solve_gf2_space` を使います。代表解 `x` に、`basis` の各 01 文字列を選んで XOR すると全解が重複なく得られます。解がなければ `x` と `basis` は空です。正方行列の逆行列には `inverse_gf2` を使います。

```cpp
#include "math/solve_gf2.hpp"
#include <cassert>
#include <string>
#include <vector>

int main() {
    // x[0] XOR x[1] = 1, x[1] XOR x[2] = 0
    auto [rank, ok, x] = solve_gf2(3, {"110", "011"}, {1, 0});
    assert(rank == 2 && ok);
    assert((x == std::vector<int>{1, 0, 0}));  // 自由変数 x[2] を 0 にした解
    assert(!solve_gf2(1, {"1", "1"}, {0, 1}).solvable);

    auto s = solve_gf2_space(3, {"110", "011"}, {1, 0});
    assert(s.x == x && s.basis == std::vector<std::string>{"111"});  // 解は 100 と 011

    auto [regular, inv] = inverse_gf2({"11", "10"});
    assert(regular && (inv == std::vector<std::string>{"01", "11"}));
    assert(!inverse_gf2({"11", "11"}).first);
}
```

<a name="example-divisor-convolution"></a>

## 最大公約数・最小公倍数ごとに積を集計する
正整数 `i` に対する値は `a[i-1]` に置きます。長さは揃え、最小公倍数が長さを超える組は捨てます。約数和・倍数和のゼータ変換は第 2 引数を `true` にすると逆変換になります。いずれも時間 O(n log log(n+3))、追加空間 O(n) です。

```cpp
#include "math/convolution/divisor_convolution.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<long> a(4, 1);  // 1, 2, 3, 4 を各 1 回
    assert((gcd_convolution(a, a) == std::vector<long>{11, 3, 1, 1}));
    assert((lcm_convolution(a, a) == std::vector<long>{1, 3, 3, 5}));
    divisor_zeta_transform(a);
    assert((a == std::vector<long>{1, 2, 2, 3}));  // 約数の個数
    divisor_zeta_transform(a, true);
    multiple_zeta_transform(a);
    assert((a == std::vector<long>{4, 2, 1, 1}));
}
```

### 順序なしの GCD 別ペア数
正の整数の出現回数を `freq[x - 1]` として持ち、倍数の出現回数から 2 個を選び、逆変換します。同じ値でも異なる添字の組は数え、自分自身との組は除きます（`gcd_convolution(freq, freq)` は順序付きで自己ペアを含みます）。

```cpp
#include "utility/util.hpp"
#include "math/convolution/divisor_convolution.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<long> freq{0, 2, 1};  // 値 2, 2, 3
    multiple_zeta_transform(freq);
    for (auto& x : freq) x = choose2(x);
    multiple_zeta_transform(freq, true);
    assert((freq == std::vector<long>{2, 1, 0}));
}
```

[AGC038 C](../tests/atcoder/agc038_c.cpp) は LCM の総和ですが、lcm(x,y) = xy / gcd(x,y) を使うと、重み付き GCD 畳み込みで求められます。LCM が値域を超えても取りこぼしません。

<a name="example-divisor-fold"></a>

## 約数・倍数ごとの最大値・最小値などを集計する
`divisor_fold<M>(a)` は正整数 i の全約数に対応する値を、`multiple_fold<M>(a)` は i の全倍数（配列の長さ以下）に対応する値を、可換モノイド M の演算で集約して配列を上書きします。正整数 i の値は `a[i-1]`。入力に含まれない値はモノイドの単位元で初期化します。max・min・GCD・XOR などに使えますが、逆変換はありません。時間 O(n log log(n+3)) 回の演算、追加空間 O(n)。

```cpp
#include "data_structure/monoid.hpp"
#include "math/convolution/divisor_convolution.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{4, 1, 7, 3};
    auto b = a;
    divisor_fold<monoid::Max<int>>(a);
    multiple_fold<monoid::Max<int>>(b);
    assert((a == std::vector<int>{4, 4, 7, 4}));
    assert((b == std::vector<int>{7, 3, 7, 3}));
}
```

[ABC393 E](../tests/atcoder/abc393_e.cpp) では、まず `multiple_zeta_transform(count)` で各 d の倍数の個数を数え、個数が K 以上の d を候補にして `divisor_fold<monoid::Max<int>>(best)` で各値の適格な約数の最大値を得ます。

値域が大きく密な配列が作れない場合は別の方法を選びます。[ABC191 F](../tests/atcoder/abc191_f.cpp) は各入力値の約数だけを列挙し、辞書の各約数に GCD を集約します。[ARC197 C](../tests/atcoder/arc197_c.cpp) は素数の個数から有限の探索上限を保証し、倍数の削除後に Fenwick 木で残った整数の k 番目を求めます。

<a name="example-taylor-shift"></a>

## 多項式の変数を平行移動する
`taylor_shift(a, c)` は `f(x+c)` の係数を定数項から順に返します。法は 998244353、入力長は 2²² 以下です。係数と移動量には `int`、`long` または同じ法の ModInt を使えます。時間 O(n log(n+1))、追加空間 O(n) です。

```cpp
#include "math/polynomial/taylor_shift.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{1, 2, 3};  // f(x) = 1 + 2x + 3x²
    auto b = taylor_shift(a, 4);
    assert((b == std::vector<int>{57, 26, 3}));
    assert(taylor_shift(b, -4) == a);
}
```

<a name="example-count-mod-less"></a>

## 等差数列の剰余が指定範囲に入る個数を数える
`count_mod_less(n, m, a, b, x)` は `0 <= i < n` で `(a*i+b) mod m < x` となる個数を返します。`n >= 0, m > 0` とし、負の値の剰余も `[0, m)` に取ります。時間 O(log(m+1))、追加空間 O(1) です。

```cpp
#include "math/count_mod_less.hpp"
#include <cassert>

int main() {
    // (3*i-1) mod 7 は 6, 2, 5, 1, 4, 0 の順。
    auto f = [](long x) { return count_mod_less(6, 7, 3, -1, x); };
    assert(f(3) == 3);
    assert(f(6) - f(2) == 3);  // [2, 6) に入るのは 2, 5, 4
}
```

[ABC465 G](../tests/atcoder/abc465_g.cpp) は剰余の開始点を合同式で逆引きし、`count_mod_less` で区間内の開始点の出現回数を数えます。存在値の連続区間を `IntervalSet` で更新すると mex の総和を差分で管理できます。

<a name="example-multiplicative-order"></a>

## 合同式の乗法位数を求める
`multiplicative_order(a, m)` は `a^k ≡ 1 (mod m)` となる最小の正整数を返します。法は正の整数で、合成数でも使えます。法が 1 なら 1、互いに素でない場合は `-1` です。`m` と `φ(m)` の素因数分解に加え、時間 O(log²(m+1))、追加空間 O(log(m+1)) です。

```cpp
#include "math/multiplicative_order.hpp"
#include <cassert>

int main() {
    assert(multiplicative_order(10, 7) == 6);  // 1/7 の循環節の長さ
    assert(multiplicative_order(-2, 9) == 3);
    assert(multiplicative_order(2, 6) == -1);
}
```

<a name="example-crt-mod"></a>

## 巨大な周期の連立合同式（拡張 Garner 法）
`crt_mod(r, m, mod)` は最小非負解と周期をそれぞれ `mod` で割って返します。すべての法は正で、互いに素でなくても構いません。解がなければ `residue == -1`、解があって元の周期が `long` を超えるときだけ `overflow == true` です。法の最大値を M として時間 O(n² log(M+1))、追加空間 O(n)。周期が `long` に収まるなら `crt` の方が高速です。

```cpp
#include "math/crt_mod.hpp"
#include <cassert>

int main() {
    // 最小非負解 20、周期 24 を 10 で割った余り。
    auto [x, period, overflow] = crt_mod({2, 4}, {6, 8}, 10);
    assert(x == 0 && period == 4 && !overflow);
    assert(crt_mod({0, 1}, {2, 4}, 10).residue == -1);
}
```

<a name="example-summatory-totient"></a>

## オイラー関数の総和
`summatory_totient(n)` は 1 以上 n 以下の φ(i) の総和を `__int128_t` で返します。0 ≤ n ≤ 10¹²。線形篩で小さい範囲を前計算し、残りは n を整数で割った商に絞って求めます。時間・追加空間 O(n^(2/3)+1) で、上限では前計算に約 240 MB 必要です。

```cpp
#include "math/summatory_totient.hpp"
#include <cassert>

int main() {
    assert(summatory_totient(0) == 0);
    assert(summatory_totient(10) == 32);
    assert(summatory_totient(1000000) == 303963552392L);
}
```

<a name="example-composite-binomial"></a>

## n が大きく法が合成数のときの組合せ
`CompositeBinomial(m)` は正の `int` の法 m で `C(n, k)` を計算します。n が小さい場合の `PascalCombination` と異なり、n は `long` の最大値まで使えます。

m を互いに素な素数冪 q = p^e に分け、S = Σq とすると構築 O(√m+S)、表は約 8S バイト、問い合わせは O(1+Σ(1+log_p(n+1))) です。**大きい素数冪を含む法はメモリに注意**してください。例えば 1,000,000,008 は 8 × 9 × 7 × 109² × 167 で、S は 12,072 です。

```cpp
#include "math/composite_binomial.hpp"
#include <cassert>

int main() {
    CompositeBinomial comb(1'000'000'008);
    assert(comb.C(100, 40) == 603856008);
    assert(comb.C(1'000'000'000'000'000'000L, 37) == 813332016);
    assert(comb.C(3, 4) == 0);
}
```

<a name="example-count-diophantine"></a>

## 長方形内の一次不定方程式の解の個数
`count_diophantine(a, b, c, xl, xr, yl, yr)` は `ax + by = c` の整数解を `[xl, xr) × [yl, yr)` 内で数えます。係数が両方 0 でも使えます。戻り値は `__uint128_t`、時間 O(log(max(|a|, |b|)+2))、追加空間 O(1) です。

```cpp
#include "math/count_diophantine.hpp"
#include <cassert>

int main() {
    // 2x + 3y = 12 の解は (0, 4), (3, 2), (6, 0)。
    assert(count_diophantine(2, 3, 12, 0, 7, 0, 5) == 3);
    assert(count_diophantine(2, 3, 12, 0, 6, 0, 5) == 2);
    assert(count_diophantine(0, 0, 0, -1, 2, 0, 4) == 12);
}
```

<a name="example-formal-power-series"></a>

## 形式的冪級数（FPS）
法は `998244353`、係数は定数項から順に並べます。出力は指定した長さの係数列です。逆元は定数項が非零、対数は定数項が 1、指数は定数項が 0 のとき使えます。平方根がなければ `{false, {}}` を返します。

```cpp
#include "math/polynomial/formal_power_series.hpp"
#include <cassert>
#include <vector>

int main() {
    assert((fps_inv({1, -1}, 4) == std::vector<int>{1, 1, 1, 1}));
    assert((fps_exp(fps_log({1, 2}, 4), 4) == std::vector<int>{1, 2, 0, 0}));
    assert((fps_pow({0, 1, 1}, 2, 5) == std::vector<int>{0, 0, 1, 2, 1}));
    auto [ok, root] = fps_sqrt({0, 0, 1, 2, 1}, 5);
    assert(ok && (root == std::vector<int>{0, 1, 1, 0, 0}));
}
```

<a name="example-convolution-mod"></a>

## 任意の法での畳み込み
`convolution_mod(a, b, mod)` は多項式の積の各係数を `[0, mod)` に直して `std::vector<int>` で返します。係数は `int` または `long` で、負の値も使えます。法は正の `int` なら合成数でもよく、省略時は 1,000,000,007 です。片方が空なら空配列を返します。

結果の長さ `n = |a| + |b| - 1` は 2²⁴ 以下。時間 O(n log(n+1))、追加空間 O(n) です。法が 998244353 で 2²³ 項以内なら専用の `convolution` の方が高速です。

```cpp
#include "math/convolution/convolution_mod.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a = {1, -2, 3}, b = {4, 5};
    assert((convolution_mod(a, b, 12) == std::vector<int>{4, 9, 2, 3}));
    assert((convolution_mod({-1}, {2}) == std::vector<int>{1'000'000'005}));
}
```

<a name="example-convolution-mod-2-64"></a>
## 2⁶⁴ を法とする畳み込み

`convolution_mod_2_64(a, b)` は `std::uint64_t` の配列を掛け、各係数の下位 64 bit を返します。係数の積や和が 64 bit に収まらない場合も使えます。片方が空なら空配列を返します。

結果の長さ `n = |a|+|b|-1` は 2²² 以下。時間 O(n log(n+1))、追加空間 O(n) です。

```cpp
#include "math/convolution/convolution_mod_2_64.hpp"

#include <cassert>
#include <cstdint>
#include <limits>
#include <vector>

int main() {
    constexpr auto hi = std::numeric_limits<std::uint64_t>::max();
    auto c = convolution_mod_2_64({hi, 2}, {3, 4});
    assert((c == std::vector<std::uint64_t>{hi - 2, 2, 8}));
}
```

<a name="example-min-plus-convolution"></a>

## 凸列・凹列の min-plus 畳み込み
`c[k] = min_{i+j=k} (a[i] + b[j])` を求めます。隣接差が広義単調増加なら凸、広義単調減少なら凹です。片方だけが凸・凹なら、その列を第 1 引数にします。

長さを `n, m` として、凸 × 任意は O(n + m log(n+m))、凸 × 凸は O(n+m)、凹 × 任意は O(n + m log(n+1))。どちらかが空なら空配列を返します。出力の長さは `int`、各最小値は `long` に収まる必要があります。

```cpp
#include "math/convolution/min_plus_convolution.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<long> a{3, 0, 1}, b{1, 4, 0, 2};
    assert((min_plus_convolution_convex_arbitrary(a, b) == std::vector<long>{4, 1, 2, 0, 1, 3}));
    assert((min_plus_convolution_convex_convex(a, {2, 0, 1}) == std::vector<long>{5, 2, 0, 1, 2}));
    assert((min_plus_convolution_concave_arbitrary({0, 3, 2}, b) == std::vector<long>{1, 4, 0, 2, 2, 4}));
}
```

[ABC348 G](../tests/atcoder/abc348_g.cpp) では、値の大きい方から選ぶ累積和を符号反転すると凸列になり、反対側の任意列と畳み込めます。

<a name="example-multipoint-evaluation"></a>

## 任意の点での多点評価と多項式補間
`multipoint_evaluation(f, x)` は法 998244353 で各 `f(x[i])` を入力順に返します。評価点は重複しても構いません。逆に、法の下で相異なる n 点での値から `polynomial_interpolation(x, y)` で次数 n 未満の多項式を復元できます。係数は定数項から並び、補間結果は末尾の 0 も含めて n 項です。

係数の個数 m、点数 n はそれぞれ 2²² 以下。評価は時間 O(m log(m+2) + n log²(n+2))、追加空間 O(m + n log(n+2))、補間は m = n の場合と同じ計算量です。

```cpp
#include "math/polynomial/multipoint_evaluation.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> f{1, 2, 3}, x{0, -1, 4};
    auto y = multipoint_evaluation(f, x); // 1 + 2t + 3t²
    assert((y == std::vector<int>{1, 2, 57}));
    assert(polynomial_interpolation(x, y) == f);
}
```

<a name="example-polynomial-division"></a>

## 多項式の商と余り
`polynomial_divmod(f, g)` は法 998244353 で `f = qg + r`、`deg(r) < deg(g)` となる `{q, r}` を返します。係数は定数項から並べ、除数には零でない多項式を指定します。出力の末尾の 0 は取り除くので、割り切れたかは `r.empty()` で判定できます。

入力はそれぞれ 2²² 項以下。長い方の項数を n として時間 O(n log(n+2))、追加空間 O(n) です。

```cpp
#include "math/polynomial/polynomial_division.hpp"
#include <cassert>
#include <vector>

int main() {
    // 3 + 2x + x² = (1 + x)(1 + x) + 2
    auto [q, r] = polynomial_divmod({3, 2, 1}, {1, 1});
    assert((q == std::vector<int>{1, 1}));
    assert(r == std::vector<int>{2});
    assert(polynomial_divmod({-1, 0, 1}, {1, 1}).second.empty());
}
```

<a name="example-shift-of-sampling-points"></a>

## 連続する整数での値から別の区間の値を求める
`shift_of_sampling_points(y, c, m)` は `y[i] = f(i)` を満たす次数 `n = y.size()` 未満の多項式について、`f(c), ..., f(c+m-1)` をまとめて返します。係数を移動する `taylor_shift` と違い、入力も出力も標本値です。空列は零多項式として扱います。

法は 998244353 で、`y` の要素と `c` には `int`、`long` または同じ法の ModInt を使えます。`m >= 0`、`n+m-1 <= 2^23` が条件です。時間 O((n+m) log(n+m+2))、追加空間 O(n+m) です。

```cpp
#include "math/polynomial/shift_of_sampling_points.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> y{0, 1, 4};  // f(x) = x² の x = 0, 1, 2 での値
    auto z = shift_of_sampling_points(y, -1, 5);
    assert((z == std::vector<int>{1, 0, 1, 4, 9}));  // x = -1, 0, 1, 2, 3
}
```

<a name="example-tetration-mod"></a>

## テトレーションの余りを求める
`tetration_mod(a, h, m)` は、`a` を右から `h` 段積み重ねた累乗を `m` で割った余りを返します。引数はすべて `int` で、`a, h >= 0`、`m > 0`。底と法が互いに素でなくても使えます。高さ 0 の値と `0^0` は 1 です。

```cpp
#include "math/tetration_mod.hpp"
#include <cassert>

int main() {
    assert(tetration_mod(2, 3, 32) == 16);  // 2^(2^2)
    assert(tetration_mod(2, 4, 32) == 0);   // 2^16
    assert(tetration_mod(0, 1'000'000'000, 7) == 1);
}
```

<a name="example-gaussian-gcd"></a>

## ガウス整数の最大公約数を求める
`gaussian_gcd(x, y)` はガウス整数を `{実部, 虚部}` で受け取ります。各成分の絶対値は 10^18 以下。最大公約数は ±1, ±i 倍してもよいので、実部が正で虚部が非負のものを返します。両方が 0 なら `{0, 0}` です。

```cpp
#include "math/gaussian_gcd.hpp"
#include <cassert>

int main() {
    auto [a, b] = gaussian_gcd({5, 0}, {3, 4});  // 5 = (2+i)(2-i), 3+4i = (2+i)^2
    assert(a == 2 && b == 1);
}
```

<a name="example-sparse-matrix-det"></a>

## 疎行列の行列式
各行を `{列番号, 値}` の列で渡します。列番号は 0 始まりで、重複した値は加算します。n 次で全行の項数が m なら、Wiedemann 法の 1 回の計算時間は O(n(n+m)) です。

`ok` が真なら値は確定です。偽は行列式 0 ではなく**判定不能**なので、乱数生成器を初期化し直さずに再試行します。素数法 p が n(n+1) より十分大きいときに向きます。小さい法や密な行列には `Matrix<T>::det()` を使います。

```cpp
#include "math/sparse_matrix_det.hpp"
#include "math/modint.hpp"
#include <cassert>
#include <random>
#include <utility>
#include <vector>

int main() {
    std::vector<std::vector<std::pair<int, mint>>> a{{{1, 3}}, {{0, 4}}};
    std::mt19937_64 rng(1729);
    while (true) {
        auto [ok, det] = try_sparse_matrix_det(a, rng);
        if (!ok) continue;
        assert(det == -12);
        break;
    }
}
```

<a name="example-matrix-det-arbitrary-mod"></a>

## 合成数を含む任意の法での行列式
法が素数とは限らないときは、除算に逆元を使う `Matrix<T>::det()` の代わりに、整数の互除法で消去します。
`int` または `long` 成分の正方行列と正の `int` の法を渡すと、答えを `[0, mod)` で返します。負の成分も使えます。空行列は `1 % mod` です。

```cpp
#include "math/matrix_det_arbitrary_mod.hpp"
#include <cassert>
#include <vector>

int main() {
    // 法 6 で各成分に逆元はないが、行列式 4 - 9 = -5 は 1 と合同。
    std::vector<std::vector<int>> a{{2, 3}, {3, 2}};
    assert(matrix_det_arbitrary_mod(a, 6) == 1);
}
```

<a name="example-montmort"></a>

## 撹乱順列（モンモール数）を数える
`montmort_numbers_mod(n, mod)` は、どの要素も元の位置にない順列の個数を、長さ 0 から n まで順に返します。空順列は 1 通りです。各項は正の整数 `mod` で割った余りで、合成数や 1 も指定できます。時間・空間ともに O(n + 1) です。

```cpp
#include "math/montmort.hpp"
#include <cassert>

int main() {
    auto d = montmort_numbers_mod(5, 12);
    assert(d[0] == 1 && d[1] == 0);
    assert(d[4] == 9 && d[5] == 8);  // 44 % 12 = 8
}
```

<a name="example-linear-recurrence-range"></a>

## 線形漸化式の遠くの連続項を求める
第 k 項から m 項をまとめて求めるなら、`linear_recurrence_nth` を繰り返すよりも、分母の計算を共有できます。法は 998244353、次数 d に対して 2d+m ≤ 2²³。係数は直前の項から順に渡します。

```cpp
#include "math/polynomial/linear_recurrence_range.hpp"
#include <cassert>
#include <vector>

int main() {
    // フィボナッチ数列の [10, 14) をまとめて取る。
    auto a = linear_recurrence_range({0, 1}, {1, 1}, 10, 4);
    assert(a == std::vector<int>({55, 89, 144, 233}));
}
```

<a name="example-characteristic-polynomial"></a>

## 行列の特性多項式を求める
`characteristic_polynomial(a)` は正方行列 A の特性多項式 `det(xI - A)` を、定数項から最高次の係数 1 まで順に返します。空行列なら `{1}` です。
素数法の `ModInt` など、厳密に除算できる体で使います。時間 O(n³)、追加空間 O(n²) です。

```cpp
#include "math/characteristic_polynomial.hpp"
#include "math/modint.hpp"
#include <cassert>
#include <vector>

int main() {
    Matrix<mint> a{{1, 2}, {3, 4}};
    // det(xI - A) = (x - 1)(x - 4) - 6 = x² - 5x - 2
    auto p = characteristic_polynomial(a);
    assert(p == std::vector<mint>({-2, -5, 1}));
}
```

<a name="example-determinant-linear"></a>

## 一次式の行列の行列式を多項式として求める
`determinant_linear(a, b)` は同じ大きさの正方行列 A, B に対して `det(A+xB)` の係数を定数項から返します。n 次の行列なら結果は末尾の 0 も含め n+1 項です。A や B が特異でも扱えます。正確に除算できる体の上で使い、時間 O(n³)、追加空間 O(n²) です。

```cpp
#include "math/determinant_linear.hpp"
#include "math/modint.hpp"
#include <cassert>
#include <vector>

int main() {
    Matrix<mint> a{{1, 2}, {3, 4}}, b{{1, 0}, {0, 0}};
    assert((determinant_linear(a, b) == std::vector<mint>{-2, 4, 0}));
}
```

[ABC323 G](../tests/atcoder/abc323_g.cpp) では、転倒する辺に x を掛けたグラフのラプラシアンから、転倒数ごとの全域木数を求めます。

<a name="example-prefix-sum-of-polynomial"></a>

## 多項式の累積和を求める
`prefix_sum_of_polynomial(f)` は `g(k) = f(0) + ... + f(k-1)` を満たす多項式の係数を返します。入力も出力も定数項から順に並べます。入力が n 項なら答えは n+1 項で、空なら `{0}` です。

法は 998244353、n ≤ 2²²。係数は `int`、`long` または同じ法の ModInt。時間 O(n log(n+1))、追加空間 O(n+1) です。

```cpp
#include "math/polynomial/prefix_sum_of_polynomial.hpp"
#include <cassert>
#include <vector>

int main() {
    // 最初の k 個の奇数の和は k²。
    auto g = prefix_sum_of_polynomial({1, 2});
    assert(g == std::vector<int>({0, 0, 1}));
}
```

<a name="example-exponential-power-sum"></a>

## 等比数列にべき乗を掛けた和を求める
`exponential_power_sum(r, d, n)` は区間 `[0, n)` で `r^i * i^d` を足します。等比級数（d = 0）や、べき乗和（r = 1）にも使えます。0 の 0 乗は 1 とします。

`exponential_power_sum_limit(r, d)` は、無限和を有理関数にしてから r を代入した値です。こちらは r = 1 を指定できません。
素数法 p の ModInt で 0 ≤ d、d + 1 < p、n ≥ 0 とします。時間 O(d + log p + log(n+1))、追加空間 O(d+1) です。

```cpp
#include "math/polynomial/exponential_power_sum.hpp"
#include "math/modint.hpp"
#include <cassert>

int main() {
    // 0 + 2 + 8 + 24
    assert(exponential_power_sum(mint(2), 1, 4) == 34);
    // Σ i / 2^i = 2
    assert(exponential_power_sum_limit(mint(1) / 2, 1) == 2);
}
```

<a name="example-adjugate-matrix"></a>

## 余因子行列を求める
`adjugate_matrix(a)` の成分 `[i][j]` は、正方行列 A の **j 行・i 列**を除いた小行列式に `(-1)^(i+j)` を掛けた値です。
正則なら `det(A) A⁻¹` と等しく、特異行列でも使えます。0 次なら空、1 次なら元の成分にかかわらず `[1]` です。
素数法の `ModInt` など、厳密に除算できる体で使います。時間 O(n³)、追加空間 O(n²) です。

```cpp
#include "math/adjugate_matrix.hpp"
#include "math/modint.hpp"
#include <cassert>

int main() {
    Matrix<mint> a{{1, 2}, {3, 6}};  // 行列式が 0 でも余因子行列は 0 とは限らない
    auto b = adjugate_matrix(a);
    assert(b[0][0] == 6 && b[0][1] == -2);
    assert(b[1][0] == -3 && b[1][1] == 1);
}
```

<a name="example-kth-root-mod"></a>

## 素数を法とする k 乗根を求める
`kth_root_mod(k, y, p)` は `x^k ≡ y (mod p)` を満たす `0 <= x < p` を 1 つ返します。解がなければ `-1` です。
`k >= 0`、`p` は `int` に収まる素数で、`0^0 = 1` とします。最小の平方根が必要なら `mod_sqrt(y, p)` を使ってください。
`m = (p-1)/gcd(k,p-1)` と `k` が互いに素なら O(log p) です。それ以外も、共通の素因数 q ごとに位数 q の小さな部分群だけで離散対数を求めます。

```cpp
#include "math/kth_root_mod.hpp"
#include <cassert>

int main() {
    int x = kth_root_mod(3, 8, 19);  // 2, 3, 14 のいずれか
    assert(x >= 0 && x * x * x % 19 == 8);
    assert(kth_root_mod(3, 2, 19) == -1);
    assert(kth_root_mod(0, 0, 19) == -1);
}
```

<a name="example-polynomial-root-finding"></a>

## 有限体上で多項式の根を列挙する
`polynomial_roots(f)` は法 `p = 998244353` で `f(x) = 0` を満たす `0 <= x < p` を昇順で返します。重根は 1 回だけ、解がなければ空列です。係数は定数項から並べ、負数や末尾の 0 も指定できます。法 p で零多項式になる入力は除きます。

まず `x^p - x` との最大公約数で異なる一次因子だけを残し、乱択で分割します。分割できなければ再試行するため、乱数で変わるのは実行時間だけです。入力の項数 n は 2²¹ 以下で、期待時間 O(n² log p)、追加空間 O(n) です。

```cpp
#include "math/polynomial/polynomial_root_finding.hpp"
#include <cassert>
#include <vector>

int main() {
    // x(x-2)² = 4x - 4x² + x³
    assert((polynomial_roots({0, 4, -4, 1}) == std::vector<int>{0, 2}));
    assert(polynomial_roots({-3, 0, 1}).empty()); // 3 は平方非剰余
}
```

<a name="example-set-power-series-log"></a>

## 集合冪級数の対数
`set_power_series_log(a)` は、各集合の分割に対する重みの総和から、分割前のブロック一つの重みを復元します。分割の重みは各ブロックの重みの積です。添字はビットマスクで、空集合には `a[0] = 1` を与え、結果の空集合は 0 です。

```cpp
#include "math/polynomial/set_power_series_log.hpp"
#include <cassert>
#include <vector>

int main() {
    // 2 要素を別々に分けた場合の 2×3 を引くと、1 ブロックの重みは 10−6 = 4。
    auto c = set_power_series_log(std::vector{1, 2, 3, 10});
    assert((c == std::vector{0, 2, 3, 4}));
}
```

長さ 2ⁿ の配列に対して時間 O((n+1)² 2ⁿ)、追加空間 O((n+1) 2ⁿ) です。[部分集合畳み込み](#example-subset-convolution)を使い、除算しないので整数や合成数を法とする ModInt でも使えます。途中の和・差・積も型に収まるようにしてください。

<a name="example-two-square-sum"></a>

## 二平方和の表し方を列挙する
`two_square_sum(n)` は `x² + y² = n` を満たす非負整数の組を順不同で返します。`0 <= n <= 10^18`。座標を交換した組は区別し、解がなければ空です。

```cpp
#include "math/two_square_sum.hpp"
#include <cassert>

int main() {
    auto ans = two_square_sum(25);  // (0,5), (3,4), (4,3), (5,0)
    assert(ans.size() == 4);
    assert(two_square_sum(0).size() == 1);  // (0,0)
    assert(two_square_sum(3).empty());
}
```

<a name="example-fps-composition"></a>

## 形式的冪級数を合成する
`fps_compose(f, g, n)` は `f(g(x))` の先頭 n 項を法 998244353 で返します。係数は定数項から並べ、不足分は 0 とします。内側の `g` の定数項が 0 なら、外側の `f` の n 次以降は結果に影響しません。

`0 <= n <= 2^21`、n が正なら `g(0) = 0` が必要です。時間 O(n log²(n+2))、追加空間 O(n log(n+2)) です。

```cpp
#include "math/polynomial/fps_composition.hpp"
#include <cassert>
#include <vector>

int main() {
    // f(x) = 1 + 2x + 3x² に g(x) = x + x² を代入する。
    assert((fps_compose({1, 2, 3}, {0, 1, 1}, 5) == std::vector<int>{1, 2, 5, 6, 3}));
}
```

<a name="example-dirichlet-convolution"></a>

## ディリクレ畳み込みの累積和を求める
`floor(n/k)`（1 ≤ k ≤ n）の異なる値 x を昇順に並べ、各 x までの f と g の累積和を渡します。戻り値は同じ順の `Σ_{ij≤x} f(i)g(j)` です。n = 0 なら入出力は空です。時間 O(n^(2/3)+1)、追加空間 O(√n+1) で、n 項の配列は不要です。

```cpp
#include "math/convolution/dirichlet_convolution.hpp"
#include <cassert>
#include <vector>

int main() {
    // n = 10 の商は 1, 2, 3, 5, 10。f(i) = g(i) = 1 のとき、積は約数の個数。
    std::vector<long> sums{1, 2, 3, 5, 10};
    auto h = dirichlet_convolution_prefix_sums(10, sums, sums);
    assert((h == std::vector<long>{1, 3, 5, 10, 27}));
}
```

<a name="example-fixed-discrete-log"></a>

## 素数と原始根を固定して離散対数を求める
`FixedDiscreteLog(g, p)` は、同じ素数 `p` とその原始根 `g` に対し、多数の `g^x ≡ a (mod p)` を解くときに使います。`get(a)` は最小の非負指数を返し、`a ≡ 0` なら `-1` です。単発の計算や合成数の法には [discrete_log](#example-discrete-log) を使います。

```cpp
#include "math/fixed_discrete_log.hpp"
#include <cassert>

int main() {
    FixedDiscreteLog log_g(3, 17);
    assert(log_g.get(1) == 0);
    assert(log_g.get(8) == 10);  // 3^10 ≡ 8 (mod 17)
    assert(log_g.get(-1) == 8);
    assert(log_g.get(0) == -1);
}
```

√p 以下の素数の個数を k とすると、構築はハッシュが一様なら期待時間・作業空間 O(√(p(k+1)))。構築後は √p 以下の整数の対数だけを保存し、各クエリを互除法で小さい整数の比に直して O(log p) で答えます。

<a name="example-pfaffian"></a>

## 交代行列のパフィアンを求める
`pfaffian(a)` は対角成分が 0 で `a[j][i] = -a[i][j]` を満たす行列を受け取ります。0 次なら 1、奇数次なら 0 です。
パフィアンの二乗は行列式ですが、行列式だけでは分からない符号も求まります。素数法などの体上で時間 O(n³)、追加空間 O(n²) です。

```cpp
#include "math/pfaffian.hpp"
#include "math/modint.hpp"
#include <cassert>

int main() {
    Matrix<mint> a{{0, 0, 2, 0}, {0, 0, 0, 3}, {-2, 0, 0, 0}, {0, -3, 0, 0}};
    mint p = pfaffian(a);
    assert(p == -6);  // 0·0 - 2·3 + 0·0
    assert(p * p == a.det());
}
```

<a name="example-fps-compositional-inverse"></a>

## 形式的冪級数の合成逆元を求める
`fps_compositional_inverse(f, n)` は、[合成](#example-fps-composition)すると `x` に戻る級数 `g` の先頭 n 項を法 998244353 で返します。積の逆元 `1/f(x)` を求める [fps_inv](#example-formal-power-series) とは異なります。

`0 <= n <= 2^21`。n が正なら定数項は 0、n が 2 以上なら一次の係数は非零とします。時間 O(n log²(n+2))、追加空間 O(n log(n+2)) です。

先頭 `m = (n + 1) / 2` 項から Newton 法で残りを求めます。補正の先頭 1 項を先に計算することで、n が 2 の冪でも同じ大きさの NTT で合成を繰り返さずに済みます。

```cpp
#include "math/polynomial/fps_compositional_inverse.hpp"
#include <cassert>
#include <vector>

int main() {
    // g - g² = x なので、一次以降の係数はカタラン数。
    auto g = fps_compositional_inverse({0, 1, -1}, 6);
    assert((g == std::vector<int>{0, 1, 1, 2, 5, 14}));
}
```

<a name="example-newton-basis"></a>

## 単項式基底から Newton 基底に変換する
`monomial_to_newton(f, p)` は、昇べき順の係数列を基底 `1, (x-p[0]), (x-p[0])(x-p[1]), …` に変換します。法は 998244353。節点は重複しても構いません。`f` と `p` は同じ長さで、最後の節点は結果に影響しません。

```cpp
#include "math/polynomial/newton_basis.hpp"
#include <cassert>
#include <vector>

int main() {
    // 1 + 2x + 3x² = 6 + 11(x-1) + 3(x-1)(x-2)
    auto b = monomial_to_newton({1, 2, 3}, {1, 2, 0});
    assert((b == std::vector{6, 11, 3}));
}
```

<a name="example-binomial-prefix-sum"></a>

## 二項係数の累積和をまとめて求める
各 `(n, k)` について、`C(n, 0) + … + C(n, k)` を入力順に返します。`k < 0` なら 0、`k >= n` なら `2^n` です。法は奇素数で、`0 <= n < 法` が必要です。既定は 998244353 で、`binomial_prefix_sum<mint1000000007>(queries)` のように変更できます。

```cpp
#include "math/binomial_prefix_sum.hpp"
#include <cassert>

int main() {
    auto a = binomial_prefix_sum({{5, 2}, {5, 4}, {5, 5}, {0, -1}});
    assert(a[0] == 16);  // 1 + 5 + 10
    assert(a[1] == 31 && a[2] == 32 && a[3] == 0);
}
```

<a name="example-fps-inv-2d"></a>

## 二変数の形式的冪級数の逆元を求める
`fps_inv_2d(a, n, m)` は法 998244353 で `1/a(x,y)` の先頭 n 行 m 列を返します。
`x^i y^j` の係数は入出力とも `i*m+j` 番目。要素数は 2²² 以下で、空でなければ定数項は非零です。

```cpp
#include "math/polynomial/fps_inv_2d.hpp"
#include <cassert>

int main() {
    // 1/(1-x-y) を x², y³ で打ち切る。
    auto g = fps_inv_2d({1, -1, 0, -1, 0, 0}, 2, 3);
    assert((g == std::vector{1, 1, 1, 1, 2, 3}));
}
```

<a name="example-nim-product"></a>

## 64 ビット整数の Nim 積を求める
`nim_product(a, b)` はニム数の積を返します。和は XOR です。通常の整数の積や、法 2⁶⁴ の積とは異なります。

```cpp
#include "math/nim_product.hpp"
#include <cassert>

int main() {
    assert(nim_product(2, 2) == 3);
    assert(nim_product(2, 3) == 1);
    assert(nim_product(4, 4) == 6);
}
```

<a name="example-multivariate-convolution"></a>

## 各変数の次数を制限して多項式を掛ける
`multivariate_convolution(a, b, shape)` は法 998244353 で積を求め、各軸の次数が `shape[i]` 以上になる項を捨てます。各軸の長さは正で、積は 2²² 以下です。最初の軸から順に添字が変わり、たとえば `{2, 3}` なら `x^i y^j` の係数は添字 `i + 2*j` です。

```cpp
#include "math/convolution/multivariate_convolution.hpp"
#include <cassert>
#include <vector>

int main() {
    // (1 + x + y)² から x² を捨てる。係数の順は 1, x, y, xy, y², xy²。
    std::vector<int> a{1, 1, 1, 0, 0, 0};
    auto c = multivariate_convolution(a, a, {2, 3});
    assert((c == std::vector{1, 2, 2, 2, 1, 0}));
}
```

<a name="example-permutation-group-order"></a>

## 生成元から置換群の位数を求める
`permutation_group_order<T>(n, generators)` は、与えた置換とその逆を何度でも合成して作れる置換の個数を、恒等置換も含めて返します。各置換は `[0, n)` 上で `p[i]` が `i` の移動先です。生成元が空なら答えは 1 です。位数は最大で `n!` になるため、必要に応じて `T` に ModInt や多倍長整数を使います。

```cpp
#include "math/permutation_group_order.hpp"
#include <cassert>
#include <vector>

int main() {
    // 正方形の回転だけなら 4 通り。反転も許すと 8 通り。
    std::vector<int> rotate{1, 2, 3, 0}, flip{0, 3, 2, 1};
    assert(permutation_group_order<int>(4, {rotate}) == 4);
    assert(permutation_group_order<int>(4, {rotate, flip}) == 8);
}
```

<a name="example-large-factorial"></a>

## 大きな n の階乗を 998244353 で割った余り
`large_factorial(n)` は非負の `long` を受け取り、`n!` を `mint` で返します。法以上なら 0 です。小さな階乗を繰り返し使うなら `Combination<mint>::fact`、数億までの階乗が必要ならこちらを使います。

法の後半はウィルソンの定理で前半に折り返します。4096 ごとの階乗を初めて必要になったときにまとめて求め、以降は端数の最大 4095 項だけを掛けます。反転した場合はさらに逆元を 1 回計算します。

```cpp
#include "math/large_factorial.hpp"
#include <cassert>

int main() {
    assert(large_factorial(100'000'000) == 808258749);
    assert(large_factorial(998244352) == -1);
    assert(large_factorial(998244353) == 0);
}
```

<a name="example-dirichlet-inverse"></a>

## ディリクレ積の逆元の累積和を求める
[ディリクレ畳み込み](#example-dirichlet-convolution)と同じ商の昇順で f の累積和を渡すと、積が単位元（1 でのみ 1、他は 0）になる g の累積和を返します。`T(1) / f(1)` が逆元になる型で使います。n = 0 なら入出力は空です。時間 O(n^(2/3)+1) と除算 1 回、追加空間 O(√n+1) です。

```cpp
#include "math/convolution/dirichlet_inverse.hpp"
#include <cassert>
#include <vector>

int main() {
    // f(i) = 1 の逆元はメビウス関数。商 1, 2, 3, 5, 10 までの和を求める。
    std::vector<long> sums{1, 2, 3, 5, 10};
    auto g = dirichlet_inverse_prefix_sums(10, sums);
    assert((g == std::vector<long>{1, 0, -1, -2, -1}));
}
```

<a name="example-polynomial-inverse"></a>

## 多項式を法とする逆元
`polynomial_inverse(f, g)` は係数を法 998244353 とし、`f h ≡ 1 (mod g)` かつ `deg(h) < deg(g)` となる `{true, h}` を返します。共通因子があって逆元が存在しないときは `{false, {}}`、`g` が非零定数のときは `{true, {}}` です。法が `x^k` で、結果をちょうど k 項ほしいときは `fps_inv(f, k)` を使います。

係数は定数項から並べ、`g` は零でない多項式を指定します。出力は末尾の 0 を除きます。長い方の項数を n として n ≤ 2²²、時間 O(n log²(n+2))、追加空間 O(n) です。

```cpp
#include "math/polynomial/polynomial_inverse.hpp"
#include <cassert>
#include <vector>

int main() {
    // x² ≡ 1 (mod x² - 1) なので、x の逆元は x 自身。
    auto [ok, h] = polynomial_inverse({0, 1}, {-1, 0, 1});
    assert(ok && (h == std::vector<int>{0, 1}));
    assert(!polynomial_inverse({0, 1}, {0, 0, 1}).first);
}
```

<a name="example-sum-of-multiplicative-function"></a>

## 乗法的関数の総和（Min_25 篩）

`sum_of_multiplicative_function(n, a, b, prime_power)` は、互いに素な x, y について f(xy) = f(x)f(y) を満たす関数の f(1) + … + f(n) を返します。f(1) = 1、素数では f(p) = a + bp とし、指数 e ≥ 2 のときだけ `prime_power(p, e)` で f(p^e) を指定します。

0 ≤ n ≤ 10¹¹。n = 0 なら 0 です。n を整数で割った商ごとに素数の寄与を求め、最小素因数の大きい順に合成数を加えます。各演算と `prime_power` が O(1) なら時間 O(n^(3/4)/log(n+2)+1)、追加空間 O(√n+1)。途中で b 倍した整数の和も扱うので、剰余を取らない場合は型の範囲に注意してください。

```cpp
#include "math/sum_of_multiplicative_function.hpp"
#include "math/modint.hpp"
#include <cassert>

int main() {
    // 約数の個数は f(p) = 2、f(p^e) = e+1。
    auto divisors = [](int, int e) { return e + 1; };
    assert(sum_of_multiplicative_function(10, 2L, 0L, divisors) == 27);

    // f(p^e) = 2e + 3p の場合。f(6) = f(2)f(3) = 8 × 11。
    using Mint = StaticModInt<469762049>;
    auto power = [](int p, int e) { return 2 * e + 3 * Mint(p); };
    assert(sum_of_multiplicative_function(6, Mint(2), Mint(3), power) == 135);
}
```

<a name="example-hafnian"></a>

## 完全マッチングの重みの総和を求める（ハフニアン）
`hafnian(a)` は対称行列の成分を無向辺の重みとし、各完全マッチングの辺の重みの積を合計します。対角成分は無視し、0 次なら 1、奇数次なら 0 を返します。辺の有無を 1 と 0 で表すと、完全マッチングの個数になります。

```cpp
#include "math/hafnian.hpp"
#include "math/modint.hpp"
#include <cassert>

int main() {
    Matrix<mint> a{{0, 1, 2, 3}, {1, 0, 4, 5}, {2, 4, 0, 6}, {3, 5, 6, 0}};
    assert(hafnian(a) == 28);  // 1·6 + 2·5 + 3·4
}
```

時間 O(n² 2^(n/2))、追加空間 O(n⁴) で、n = 38 程度までが目安です。除算を使わないため、合成数を法としても計算できます。

<a name="example-q-binomial-coefficient"></a>

## 素数を法として q 二項係数を求める

素数 `p` と `q` を固定し、`QBinomialCoefficient<Mint>(max_n, q)` で `0 <= n <= max_n < p` の表を準備します。`C(n, k)` は O(1) です。`k < 0` または `k > n` なら 0、それ以外では `q = 0` なら 1、`q = 1` なら通常の二項係数になります。

`q` の位数が `d > 1` なら、`[d]_q = 0` なので q 階乗をそのまま割れません。q-Lucas の定理で、`n, k` を `d` で割った商には通常の組合せ、余りには q 二項係数を使います。

```cpp
#include "math/q_binomial_coefficient.hpp"
#include <cassert>

int main() {
    QBinomialCoefficient<StaticModInt<7>> comb(6, 2);  // 2 の位数は 3
    assert(comb.C(6, 3) == 2);  // C(2, 1) × [0, 0]₂
    assert(comb.C(4, 2) == 0);  // 余りが 1 < 2
    assert(comb.C(5, 1) == 3);
}
```

<a name="example-count-squarefrees"></a>

## 無平方数の個数
`count_squarefrees(n)` は 1 以上 n 以下で、2 以上の整数の平方で割り切れない数の個数を返します。1 は含めます。0 ≤ n ≤ 10¹⁸。時間・追加空間 O(n^(2/5)+1)、上限での前計算は約 66 MB です。

無平方数の個数は Σ μ(d)⌊n/d²⌋ です。小さい d は線形篩で求め、大きい d は和の順序を入れ替えて、⌊√(n/i)⌋ までのメビウス関数の累積和を使います。平方根や 5 乗根は整数演算で求めます。

```cpp
#include "math/count_squarefrees.hpp"
#include <cassert>

int main() {
    assert(count_squarefrees(0) == 0);
    assert(count_squarefrees(10) == 7);  // 1, 2, 3, 5, 6, 7, 10
    // [10, 20) の無平方数は 10, 11, 13, 14, 15, 17, 19。
    assert(count_squarefrees(19) - count_squarefrees(9) == 7);
}
```

<a name="example-polynomial-factorization"></a>

## 素数を法として多項式を既約因子に分解する
`factorize_polynomial(f, p)` は、素数 `p` を法とする非零多項式を、最高次係数 `leading` と `{モニック既約因子, 重複度}` の列 `factors` に分けます。係数は定数項から並べ、負数や末尾の 0 も指定できます。因子の係数は `[0, p)` に直し、係数列の辞書順で返します。定数のときは因子がありません。

同じ次数の因子は乱択で分割し、分かれなければ再試行します。法が 2 の場合や、微分すると 0 になる場合にも使えます。項数 n に対して期待時間 O(n³ log p)、追加空間 O(n) で、次数 100 程度向けです。

```cpp
#include "math/polynomial/polynomial_factorization.hpp"
#include <cassert>
#include <vector>

int main() {
    // 法 3 では -(x⁴ + 2x² + 1) = 2(x² + 1)² で、x² + 1 は既約。
    auto [leading, factors] = factorize_polynomial({-1, 0, -2, 0, -1}, 3);
    assert(leading == 2 && factors.size() == 1);
    const auto& [g, e] = factors[0];
    assert((g == std::vector<int>{1, 0, 1} && e == 2));
}
```

<a name="example-mul-mod2n-convolution"></a>

## 添字の積を 2 冪で割った余りごとに集計する

`mul_mod2n_convolution(a, b)` は、すべての組について `c[i*j % n]` に `a[i]*b[j]` を加えます。添字の法は配列の長さ `n`（1 以上 2²⁵ 以下の 2 冪）、係数の法は 998244353 です。長さの等しい `int` 配列を渡し、負の値も使えます。時間 O(n log(n+1))、追加空間 O(n) です。

```cpp
#include "math/convolution/mul_mod2n_convolution.hpp"
#include <cassert>
#include <vector>

int main() {
    // 添字を 2 倍すると、偶数は 0、奇数は 2 に集まる。
    auto c = mul_mod2n_convolution({0, 0, 1, 0}, {1, 2, 3, 4});
    assert((c == std::vector{4, 0, 6, 0}));
}
```

<a name="example-stirling-first-kind-small-prime"></a>

## 小さい素数を法として符号付き第 1 種スターリング数を求める

`StirlingFirstKindSmallPrime(p).get(n, k)` は下降階乗 `x(x-1)…(x-n+1)` の `x^k` の係数を素数 `p` で割った余りです。`n >= 0` で、`k < 0` または `k > n` なら 0 を返します。

`n = ap + b` とすると、長さ p の積が `x^p - x` になるため、長さ b の下降階乗の係数を 1 つと二項係数を 1 つ調べれば十分です。構築時間・空間は O(p²)、1 回の問い合わせは O(1 + log_p(n+1)) です。`p <= 65535` で、係数表は p(p+1) バイト（p = 4999 なら約 25 MB）使います。

```cpp
#include "math/stirling_first_kind_small_prime.hpp"
#include <cassert>

int main() {
    StirlingFirstKindSmallPrime s(5);
    assert(s.get(0, 0) == 1);
    assert(s.get(3, 2) == 2);  // x(x-1)(x-2) の 2 次の係数は -3
    assert(s.get(1'000'000'000'000'000'000L, 200'000'000'000'000'000L) == 1);
}
```

<a name="example-stirling-second-kind-small-prime"></a>

## 小さい素数を法として第 2 種スターリング数を求める

`StirlingSecondKindSmallPrime(p).get(n, k)` は、区別できる n 個の要素を、順序を付けずに空でない k 組に分ける方法の数を素数 p で割った余りです。n は非負の `long` で、`S(0, 0) = 1`、`k < 0` または `k > n` なら 0 です。

`2 <= p <= 65535` で、同じ法で何度も求めるときに使います。構築時間・空間は O(p²)（p = 4999 の三角表で約 25 MB）、1 回の計算は O(1 + log_p(n+1)) です。

```cpp
#include "math/stirling_second_kind_small_prime.hpp"
#include <cassert>

int main() {
    StirlingSecondKindSmallPrime s(5);
    assert(s.get(4, 2) == 2);  // 7 通り
    assert(s.get(9, 5) == 1);  // k が法の倍数でもよい
    assert(s.get(1'000'000'000'000'000'000L, 2) == 2);
}
```

<a name="example-sum-of-multiplicative-function-large"></a>

## 乗法的関数の総和を求める（大きな n）

`sum_of_multiplicative_function_large(n, a, b, prime_power)` は [通常版](#example-sum-of-multiplicative-function) と同じ引数で、0 ≤ n ≤ 10¹³ に対応します。f(1) = 1、素数で f(p) = a + bp、指数 e ≥ 2 では f(p^e) = `prime_power(p, e)` とし、f(1) + … + f(n) を返します。n = 0 なら 0 です。

大きな素数 p を処理するとき、小さい商については全件を更新せず、最小素因数が p の合成数だけを列挙して Fenwick 木に加えます。演算と `prime_power` が O(1) なら時間 O(n^(2/3) log(n+2)+1)、追加空間 O(√n+1)。通常版よりメモリを多く使います。途中で b 倍した整数の和も扱うため、型の範囲に注意してください。

```cpp
#include "math/sum_of_multiplicative_function_large.hpp"
#include "math/modint.hpp"
#include <cassert>

int main() {
    // 相異なる素因数の積 rad(i) を足す。指数によらず rad(p^e) = p。
    using Mint = StaticModInt<469762049>;
    auto radical = [](int p, int) { return Mint(p); };
    assert(sum_of_multiplicative_function_large(10, Mint(0), Mint(1), radical) == 41);
}
```

<a name="example-set-power-series-composition"></a>

## 多項式に集合冪級数を代入する
`set_power_series_composition(f, s)` は、[部分集合畳み込み](#example-subset-convolution)を積として `f(s)` を求めます。`f` は定数項から順に並べ、空なら零多項式です。`s` と戻り値の添字は集合のビットマスクで、空集合の係数 `s[0]` は 0 でなくても構いません。

```cpp
#include "math/polynomial/set_power_series_composition.hpp"
#include <cassert>
#include <vector>

int main() {
    // x² = y² = 0 としたときの (2 + x + 3y + 4xy)²。xy の係数は 2×2×4 + 2×1×3。
    std::vector<int> f{0, 0, 1}, s{2, 1, 3, 4};
    auto c = set_power_series_composition(f, s);
    assert((c == std::vector{4, 4, 12, 22}));
}
```

`f` の長さを m、`s` の長さを 2ⁿ とすると、時間 O((n+1)m + (n+1)² 2ⁿ)、追加空間 O((n+1) 2ⁿ) です。除算しないので整数や合成数を法とする ModInt でも使えます。途中の和・差・積も型に収まるようにしてください。

<a name="example-multivariate-convolution-cyclic"></a>

## 各軸の端を折り返して多次元配列を畳み込む
`multivariate_convolution_cyclic(a, b, shape, mod)` は、各軸の添字の和をその軸の長さで割った余りに戻します。法は素数で、各軸の長さは `mod - 1` の正の約数、長さの積は 2¹⁸ 以下です。最初の軸が最下位なので、`{2, 3}` なら `x^i y^j` の係数は添字 `i + 2*j` です。

```cpp
#include "math/convolution/multivariate_convolution_cyclic.hpp"
#include <cassert>
#include <vector>

int main() {
    // (1 + x + y)² を x² = 1, y³ = 1 として計算。打ち切りの場合と違い x² が定数項に加わる。
    std::vector<int> a{1, 1, 1, 0, 0, 0};
    auto c = multivariate_convolution_cyclic(a, a, {2, 3}, 7);
    assert((c == std::vector{2, 2, 2, 2, 1, 0}));
}
```

<a name="example-set-power-series-projection"></a>

## 集合冪級数の各べきと重みの内積を求める
`set_power_series_projection(s, w, m)` は、[部分集合畳み込み](#example-subset-convolution)を積として、`s` の 0 乗から `m-1` 乗までの係数と `w` の内積を順に返します。`s` と `w` はともに長さ 2ⁿ のビットマスク順の配列で、`s[0]` は任意です。`m = 0` なら空、`m > 0` なら先頭は `w[0]` です。

```cpp
#include "math/polynomial/set_power_series_projection.hpp"
#include <cassert>
#include <vector>

int main() {
    // x² = y² = 0 として、(2 + x + 3y + 4xy) の各べきから xy の係数だけを取り出す。
    std::vector<int> s{2, 1, 3, 4}, w{0, 0, 0, 1};
    auto c = set_power_series_projection(s, w, 3);
    assert((c == std::vector{0, 4, 22}));
}
```

重みをすべて 1 にすれば、各べきの係数の総和が得られます。時間 O((n+1)² 2ⁿ + (n+1)m)、出力を除く追加空間 O((n+1) 2ⁿ) です。除算しないので整数や合成数を法とする ModInt でも使えます。途中の和・差・積も型に収まるようにしてください。

<a name="example-convolution-gf-2-64"></a>
## 2⁶⁴ 元体での畳み込み

`convolution_gf_2_64(a, b)` は添字の和ごとに、GF(2⁶⁴) 上の積を XOR します。各係数は `std::uint64_t` で、ビット i は x^i を表します。積は桁上がりなしで計算し、x⁶⁴ を x⁴ + x³ + x + 1（`0x1b`）に置き換えます。[整数を 2⁶⁴ で割った余り](#example-convolution-mod-2-64)や [Nim 積](#example-nim-product)とは異なります。

片方が空なら空配列を返します。結果の長さ n は 2³⁰ 以下で、時間 O(n log²(n+1))、追加空間 O(n) です。

```cpp
#include "math/convolution/convolution_gf_2_64.hpp"
#include <cassert>
#include <cstdint>
#include <vector>

int main() {
    using U = std::uint64_t;
    assert((convolution_gf_2_64({1, 1}, {1, 1}) == std::vector<U>{1, 0, 1}));
    assert(convolution_gf_2_64({U(1) << 63}, {2})[0] == 0x1b);
}
```

<a name="example-big-integer"></a>

## 多倍長整数で四則演算する

`BigInt` は符号付きの多倍長整数です。整数や 10 進文字列から作れます。比較・四則演算・剰余、`<<`、`>>`、`to_string()` に対応します。

```cpp
#include "math/big_integer.hpp"
#include <cassert>

int main() {
    BigInt a("100000000000000000000");
    assert((a * 3 + 1).to_string() == "300000000000000000001");
    auto [q, r] = BigInt(-17).divmod(5);
    assert(q == -3 && r == -2);
}
```

商は 0 方向に丸め、余りは 0 または被除数と同じ符号です。商と余りが両方必要なら `divmod` を使います。値は絶対値で 300 万桁まで。結果の桁数超過は `std::length_error`、0 除算は `std::domain_error` です。非負の文字列や 16 進の除算には既存の [big_integer_divmod](#example-big-integer-division) が使えます。

[ABC233 E の使用例](../tests/atcoder/abc233_e.cpp)では、`(10 * X - X の桁和) / 9` で切り捨てた商の総和を求めます。

<a name="example-big-integer-division"></a>

## 多倍長整数を割る
`big_integer_divmod(a, b)` は非負整数を正整数で割り、商と余りを先頭の 0 を除いた文字列で返します。10 進なら各 300 万桁まで、`<16>` を指定すると 16 進（英字は大文字）で各 250 万桁まで扱えます。

```cpp
#include "math/big_integer_division.hpp"
#include <cassert>

int main() {
    auto [q, r] = big_integer_divmod("100000000000000000000", "9999999999");
    assert(q == "10000000001" && r == "1");
    auto [x, y] = big_integer_divmod<16>("FFFFFFFF", "1000");
    assert(x == "FFFFF" && y == "FFF");
}
```

短い入力は筆算で、長い入力は Newton 法で求めた逆数を使って処理します。長い方の桁数を n として時間 O(n log(n+1))、追加空間 O(n) です。

<a name="example-count-nondecreasing-sequences"></a>

## 位置ごとに上下限がある広義単調増加列を数える

`count_nondecreasing_sequences(lower, upper)` は各位置の値を半開区間 `[lower[i], upper[i])` から選び、全体が非減少になる整数列を数えます。答えは 998244353 を法とする `mint` です。上下限はそれぞれ単調でなくてもよく、負の値も使えます。空列は 1 通りです。

```cpp
#include "math/count_nondecreasing_sequences.hpp"
#include <cassert>

int main() {
    // 先頭は 0 または 1、後ろ 2 項は (1,1), (1,2), (2,2) のいずれか。
    assert(count_nondecreasing_sequences({0, 1, 1}, {2, 3, 3}) == 6);
    assert(count_nondecreasing_sequences({2, 0}, {3, 2}) == 0);
}
```

空でないとき、長さと `upper.back() - lower.front()` の大きい方を s として、s は 2²² 以下。格子経路の DP を正方形に分割し、制約にかからない部分を畳み込みでまとめます。時間 O(s log²(s+1))、追加空間 O(s) です。

<a name="example-convolution-large"></a>

## 変換長の上限を超える多項式の積
法 998244353 で出力が 2²³ 項を超える場合は、通常の [畳み込み](#example-convolution) の代わりに `convolution_large(a, b)` を使えます。各入力は 2²⁴ 項以下、係数は任意の `int` です。片方が空なら結果も空です。

係数の添字を 2 または 4 で割った余りごとに分け、1 列の長さを変換長の上限に収めます。n = |a| + |b| として時間 O(n log(n+2))、追加空間 O(n)。両入力が最大の場合は入力込みで約 400 MiB を使います。

```cpp
#include "math/convolution/convolution_large.hpp"
#include <cassert>
#include <vector>

int main() {
    auto c = convolution_large({1, -1, 2}, {1, 1});
    assert((c == std::vector{1, 0, 1, 2}));
}
```

<a name="example-divisor-lattice"></a>

## M の約数だけでゼータ・メビウス変換する

[DivisorLattice](../math/divisor_lattice.hpp) は、正整数 M の約数にだけ配列を割り当て、約数方向・倍数方向のゼータ変換と逆変換を行います。メモリは M ではなく約数の個数 τ(M) に比例し、変換は O(τ(M) ω(M))（ω(M) は相異なる素因数の個数）。`divisors()` の順番は素因数の指数に従うため、昇順とは限りません。`index(d)` で添字を取得でき、約数でない値には `-1` を返します。

```cpp
#include "math/divisor_lattice.hpp"
#include <cassert>
#include <vector>

int main() {
    DivisorLattice lattice(12);
    std::vector<long> count(lattice.size());
    count[lattice.index(2)] = 3;
    count[lattice.index(3)] = 5;
    auto original = count;
    lattice.divisor_zeta_transform(count);
    assert(count[lattice.index(6)] == 8 && count[lattice.index(4)] == 3);
    lattice.divisor_zeta_transform(count, true);
    assert(count == original);
}
```

[ABC349 F の使用例](../tests/atcoder/abc349_f.cpp)では、各約数 d について d の約数である入力値を数え、そこから作れる非空部分列の個数を逆変換すると、LCM がちょうど M の個数が得られます。

[ABC304 F](../tests/atcoder/abc304_f.cpp) は文字列の周期を N の約数に限定します。周期 d で強制されない剰余類の選び方を数え、`DivisorLattice::divisor_zeta_transform(f, true)` で最小周期ごとに分類します。

<a name="example-factorize-range"></a>

## 区間内の各整数をまとめて素因数分解する

`prime::primes_in_range(l, r)` は区間内の素数だけを列挙します。`prime::factorize_range(l, r, f)` は正整数の半開区間 `[l, r)` に対し、合成数も含めた各 `x` の素因数 `p` ごとに `f(x, p, e)` を呼びます。1 と空区間では何も通知しません。各 `x` の素因数は昇順ですが、異なる `x` の通知は入り交じります。 非空のときは `floor(sqrt(r - 1)) + 1` が `int` に収まることが前提です。

```cpp
#include "math/prime.hpp"
#include <cassert>

int main() {
    int exponent_sum = 0;
    prime::factorize_range(12, 15, [&](long x, long p, int e) {
        if (p == 2) exponent_sum += e;  // 12 と 14 の 2 の指数を足す
        assert(12 <= x && x < 15);
    });
    assert(exponent_sum == 3);
}
```

実戦例：[ABC227 G のコード](../tests/atcoder/abc227_g.cpp)。二項係数の分子をまとめて分解し、分母の階乗の指数を引きます。

<a name="example-online-convolution"></a>

## 積の係数から次の項を決める（オンライン畳み込み）

`RelaxedConvolution` に係数の組 `(a_i, b_i)` を先頭から順に `push` すると、その場で積の `i` 次係数を法 998244353 で返します。高次の係数はまだ決まっていなくても使えます。例えば、漸化式で積の係数から次の入力を決めたいときに使います。長さをあらかじめ指定する必要はありません。

```cpp
#include "math/convolution/relaxed_convolution.hpp"
#include <cassert>

int main() {
    RelaxedConvolution conv;
    assert(conv.push(2, 3) == 6);
    assert(conv.push(4, 5) == 22);
    assert(conv.push(6, 7) == 52);
}
```

`n` 組の追加にかかる時間は合計 O(n log²(n + 1))、空間は O(n) です。入力が最初から全部揃っている場合は、従来の一括 `convolution` を使います。

実戦例：[ABC315 Ex のコード](../tests/atcoder/abc315_h.cpp)。積の係数を低次から足した累積和で、次の係数を決めます。
