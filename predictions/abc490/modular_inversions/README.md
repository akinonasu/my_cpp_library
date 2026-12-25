# 巨大な剰余列の転倒数

> ABC490 に向けて独自に作った架空の練習問題です。実際の ABC490 の問題文・未公開情報・他者の提出は参照していません。本番で出題されることを保証するものではありません。

## 問題文

整数 $N,M,A,B$ が与えられます。長さ $N$ の数列 $R$ を

$$
R_i=(Ai+B)\bmod M\quad(0\leq i<N)
$$

と定めます。剰余は $0$ 以上 $M$ 未満とします。

この数列の転倒数、すなわち $0\leq i<j<N$ かつ $R_i>R_j$ を満たす整数の組 $(i,j)$ の個数を求めてください。等しい値の組は数えません。

$T$ 個のテストケースが与えられるので、それぞれに答えてください。

### 制約

- $1\leq T\leq 10^4$
- $1\leq N,M\leq 10^9$
- $0\leq A,B<M$
- 入力はすべて整数

### 入力

```text
T
N_1 M_1 A_1 B_1
...
N_T M_T A_T B_T
```

### 出力

入力の順に、各テストケースの転倒数を 1 行ずつ出力せよ。

### 入力例

```text
4
5 7 3 1
6 4 2 1
5 5 4 4
1 1 0 0
```

### 出力例

```text
3
3
10
0
```

1 個目の数列は $(1,4,0,3,6)$ であり、転倒する組は $(0,2),(1,2),(1,3)$ の 3 個です。

2 個目の数列は $(1,3,1,3,1,3)$ です。同じ値同士は転倒に含まれません。

---

## 解説

### 1. 大小比較を床関数に置き換える

普通に数列を生成して転倒数を求めると、$N$ が $10^9$ なので間に合いません。

$R_i,R_j$ はともに $0$ 以上 $M$ 未満なので、差 $R_j-R_i$ を $M$ で割って床関数を取ると、$R_i>R_j$ のときだけ $-1$、それ以外は $0$ になります。

$$
[R_i>R_j]=-\left\lfloor\frac{R_j-R_i}{M}\right\rfloor
$$

ここで $[P]$ は $P$ が真なら $1$、偽なら $0$ です。

商を $q_i=\left\lfloor\frac{Ai+B}{M}\right\rfloor$ とおくと $R_i=Ai+B-Mq_i$ です。代入して次の式が得られます。

$$
[R_i>R_j]=q_j-q_i-\left\lfloor\frac{A(j-i)}{M}\right\rfloor
$$

これで剰余の大小比較を、商の計算に変換できました。

### 2. 各項が現れる回数を数える

すべての $i<j$ について先ほどの式を足します。

まず、ある添字 $k$ の $q_k$ が右側の要素として現れるのは $k$ 回、左側の要素として現れるのは $N-1-k$ 回です。よって

$$
\sum_{i<j}(q_j-q_i)
=\sum_{k=0}^{N-1}(2k-N+1)q_k.
$$

また、添字の差が $d$ の組は $N-d$ 個あります。

$$
\sum_{i<j}\left\lfloor\frac{A(j-i)}{M}\right\rfloor
=\sum_{d=0}^{N-1}(N-d)\left\lfloor\frac{Ad}{M}\right\rfloor.
$$

右辺には $d=0$ も含めましたが、その項は $0$ です。

以上から、答えに必要なのは商の総和と、商に添字を掛けた総和の 2 種類だけです。具体的に

$$
F(C)=\sum_{k=0}^{N-1}\left\lfloor\frac{Ak+C}{M}\right\rfloor,
\qquad
G(C)=\sum_{k=0}^{N-1}k\left\lfloor\frac{Ak+C}{M}\right\rfloor
$$

とおくと、転倒数は

$$
\boxed{2G(B)-(N-1)F(B)-NF(0)+G(0)}
$$

となります。

### 3. ライブラリを使う

[`floor_sum_moments.hpp`](../../../math/floor_sum_moments.hpp) の `floor_sum_moments(N,M,A,C)` は上記の $F(C)$ を `.sum`、$G(C)$ を `.weighted_sum` に返します。

解答の核心は次の 3 行です。

```cpp
auto p = floor_sum_moments(n, m, a, b);
auto d = floor_sum_moments(n, m, a, 0);
__int128_t ans = 2 * p.weighted_sum - (n - 1) * p.sum - n * d.sum + d.weighted_sum;
```

1 テストケース当たりの時間計算量は $O(\log(M+1))$、追加空間計算量は再帰スタックの $O(\log(M+1))$ です。

各商は $0$ 以上 $N$ 未満なので、添字との積の総和や商の二乗和は $10^{27}$ 未満であり、符号付き 128 bit 整数に収まります。最終式の各項も 128 bit に収まりますが、64 bit を超える場合があるので途中で `long` に変換してはいけません。一方、答えは高々 $N(N-1)/2<5\times10^{17}$ なので、最後に `long` に変換して出力できます。

### 解答コード

[main.cpp](main.cpp)（ライブラリ版）を参照してください。リポジトリのルートから次のようにコンパイルできます。

```sh
g++ -std=c++23 -O2 -I. predictions/abc490/modular_inversions/main.cpp -o modular_inversions
```

[単体版 solution.cpp](solution.cpp)（ライブラリ展開済み） · [サンプル入力](sample.in) · [サンプル出力](sample.out)
