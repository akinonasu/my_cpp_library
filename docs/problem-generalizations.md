# 基本問題から制約・変数を一般化する

似た問題を思い出したら、すぐに別のアルゴリズムを探すのではなく、次の 3 点を考える。

1. **残る部分**：何を数えるか、どの不変量や判定を使うかは同じか？
2. **壊れる前提**：基本問題の解法が使えなくなるのは、どの制約が変わったためか？
3. **補う手段**：管理する量を増やす、判定を高速化する、次元を変換するなどして、元の発想を残せないか？

以下はこの観点で選んだ比較 12 組。必ずしも出題順や厳密な包含関係を表しているわけではない。まず公式問題文を読んで変更点から考察し、必要になったら「発想と使用例」を開く。解答へのリンクは本リポジトリの使用例で、基本問題には問題文のみを案内するものもある。

## 原点：区間の寿命を考える

[ABC116 C](https://atcoder.jp/contests/abc116/tasks/abc116_c) → [ABC490 E](https://atcoder.jp/contests/abc490/tasks/abc490_e)：連続区間への一様な操作に、最大長 K が付いたらどうなるか？

<details>
<summary>発想と使用例</summary>

- **残る部分**：各区間を 1 本の高さの層と見て、直前より高さが増えた分だけ区間を開始する。
- **壊れる前提**：長さを無制限に選ぶことはできない。高さが同じでも K に達した区間を終了する必要がある。
- **新しい手**：開始数の累計を持ち、直近 K マスの開始数で現在の高さを満たす条件を加える。古い区間から終了すると、両条件を満たす最小の開始数を選べる。

`[2,1,2,2]` では長さ制限なしなら 3 本、K=3 なら 4 本。差分だけでは寿命が見えない。

関連：[`min_bounded_interval_add_count`](../algorithm/bounded_interval_add.hpp) / [使い方](sequences.md#example-bounded-interval-add) / [ABC490 E の使用例](../tests/atcoder/abc490_e.cpp)

</details>

## 問題比較 12 組

| 基本 → 発展 | 変わった条件 | 考察の問い |
| --- | --- | --- |
| [ABC007 C](https://atcoder.jp/contests/abc007/tasks/abc007_3) → [ABC170 F](https://atcoder.jp/contests/abc170/tasks/abc170_f) | 1 手で 1 マス → 最大 K マス直進 | 移動先を全部列挙しなくてもよいか？ |
| [ABC138 E](https://atcoder.jp/contests/abc138/tasks/abc138_e) → [ABC346 F](https://atcoder.jp/contests/abc346/tasks/abc346_f) | 1 文字ずつ拾う → 各文字を K 個ずつ拾う | 同じ文字をまとめて進めないか？ |
| [ABC034 C](https://atcoder.jp/contests/abc034/tasks/abc034_c) → [EDPC Y](https://atcoder.jp/contests/dp/tasks/dp_y) | 障害物なし → 巨大盤面に少数の壁 | 全マスを持たずに経路数を引けるか？ |
| [ABC233 D](https://atcoder.jp/contests/abc233/tasks/abc233_d) → [ABC484 E](https://atcoder.jp/contests/abc484/tasks/abc484_e) | 区間和が K → 区間和が [L,R] | 累積和の一致をどう広げるか？ |
| [ABC386 C](https://atcoder.jp/contests/abc386/tasks/abc386_c) → [ABC386 F](https://atcoder.jp/contests/abc386/tasks/abc386_f) | 編集 1 回まで → K 回まで | 考える添字差をどこまで絞れるか？ |
| [ABC162 C](https://atcoder.jp/contests/abc162/tasks/abc162_c) → [ABC162 E](https://atcoder.jp/contests/abc162/tasks/abc162_e) | 3 個の GCD → N 個の GCD | 組を列挙せずに GCD ごとの個数を出せるか？ |
| [ABC138 D](https://atcoder.jp/contests/abc138/tasks/abc138_d) → [ABC187 E](https://atcoder.jp/contests/abc187/tasks/abc187_e) | 部分木への加算 → 辺を切った任意の片側への加算 | 根のある側を部分木で表せるか？ |
| [ARC075 E](https://atcoder.jp/contests/arc075/tasks/arc075_c) → [ABC488 E](https://atcoder.jp/contests/abc488/tasks/abc488_e) | 閾値以上の区間平均の個数 → K 番目の区間平均の床 | 数える関数を順位の判定に使えるか？ |
| [ABC364 D](https://atcoder.jp/contests/abc364/tasks/abc364_d) → [ABC233 Ex](https://atcoder.jp/contests/abc233/tasks/abc233_h) | 数直線上の K 番目の距離 → 平面上のマンハッタン距離 | 距離内の領域を数えやすい形にできるか？ |
| [ABC051 B](https://atcoder.jp/contests/abc051/tasks/abc051_b) → [ABC315 G](https://atcoder.jp/contests/abc315/tasks/abc315_g) | 3 変数の係数が 1 → 任意の正整数係数 | 2 変数の整数解を列挙せず数えられるか？ |
| [ABC381 C](https://atcoder.jp/contests/abc381/tasks/abc381_c) → [ABC381 E](https://atcoder.jp/contests/abc381/tasks/abc381_e) | 連続部分文字列 → 指定区間の部分列（複数クエリ） | 中央の / の左右の個数はどう変わるか？ |
| [ABC190 F](https://atcoder.jp/contests/abc190/tasks/abc190_f) ↔ [ABC396 F](https://atcoder.jp/contests/abc396/tasks/abc396_f) | 添字の円環回転 ↔ 値の円環回転 | 1 回ずらすと大小が変わるペアはどれ？ |

### 1. 迷路 BFS の移動距離を広げる

<details>
<summary>発想と使用例</summary>

- **残る部分**：1 手の重みは 1 なので BFS で最短手数を求める。
- **壊れる前提**：各マスからの候補は定数個ではなく、最大 4K 個になる。訪問済みのマスを壁扱いしてはいけない。
- **新しい手**：距離 d のマスから直進中、未訪問なら d+1 として追加し、既に d+1 ならそのマスを通過する。距離 d 以下なら、その先は近い始点からの探索でカバーできるため打ち切る。固定方向数で O(HW)。

斜め 4 方向に変えて K を十分大きくすると [ABC246 E](https://atcoder.jp/contests/abc246/tasks/abc246_e) のビショップにもなる。

関連：[`grid_bfs`](../grid_graph/bfs.hpp) → [`grid_stride_bfs`](../grid_graph/stride_bfs.hpp)（1 手の直進距離を指定）。[ABC007 C](../tests/atcoder/abc007_c.cpp) / [ABC170 F](../tests/atcoder/abc170_f.cpp) / [ABC246 E](../tests/atcoder/abc246_e.cpp) の使用例。

</details>

### 2. 周期文字列の部分列を一気に拾う

<details>
<summary>発想と使用例</summary>

- **残る部分**：次に必要な文字を最も早い位置で拾う貪欲法。
- **壊れる前提**：同じ文字を K 個拾うのに 1 個ずつ調べると、K が巨大な場合に間に合わない。
- **新しい手**：1 周期中の文字ごとの出現位置列を使う。何周進むかは割り算、周内の位置は余りで求め、候補 K が有限長の周期文字列に収まるかを二分探索する。

関連：[`SubsequenceIndex::next` / `advance_periodic`](../string/subsequence.hpp)（後者は同じ文字を指定回数拾った直後のカーソルを返す）。[ABC138 E](../tests/atcoder/abc138_e.cpp) / [ABC346 F](../tests/atcoder/abc346_f.cpp) の使用例。

</details>

### 3. 巨大な盤面で壁を避ける経路数

<details>
<summary>発想と使用例</summary>

- **残る部分**：右・下だけに進む単調経路。同じ 2 点間の壁なし経路数は二項係数。
- **壊れる前提**：二項係数だけでは壁を踏む経路も数えてしまう。[EDPC H](https://atcoder.jp/contests/dp/tasks/dp_h) のように全マス DP をする方法も、巨大盤面では使えない。
- **新しい手**：壁と終点だけを座標順に考え、各点までの全経路から「最初に踏んだ壁」ごとの経路数を引く。壁数 B に対して O(H+W+B²)（組合せ前計算を含み、法に関する計算を除く）。

関連：[`Combination`](../math/combination.hpp) → [`count_monotone_paths_avoiding`](../math/count_monotone_paths_avoiding.hpp)。[ABC034 C](../tests/atcoder/abc034_c.cpp) / [EDPC Y](../tests/atcoder/dp_y.cpp) の使用例。

</details>

### 4. 区間和の一致から範囲集計へ

<details>
<summary>発想と使用例</summary>

- **残る部分**：区間和を累積和 S[r]-S[l] とする。
- **壊れる前提**：過去の累積和から S[r]-K と一致するものを数えるだけでは足りない。
- **新しい手**：S[r]-R ≤ S[l] ≤ S[r]-L に入る過去の累積和の個数を、重複も含めて順位の差で求める。

関連：[`count_subarray_sum` / `count_subarray_sum_in_range`](../algorithm/zero_sum_ranges.hpp)（負数を含んでもよい）。[ABC233 D](../tests/atcoder/abc233_d.cpp) は前者、[ABC484 E](../tests/atcoder/abc484_e.cpp) は [`OrderedMultiset`](../data_structure/ordered_set.hpp) を使った順位集計の使用例。

区間和の個数を求めるだけなら `count_subarray_sum(A,K)` → `count_subarray_sum_in_range(A,L,R)` に替えることもできる。

</details>

### 5. 編集回数の上限を 1 から K にする

<details>
<summary>発想と使用例</summary>

- **残る部分**：一致する文字を読み進め、不一致なら挿入・削除・置換を考える。
- **壊れる前提**：K=1 の場合のように、最初の不一致で 1 回だけ調整する方法では足りない。
- **新しい手**：文字列の先頭どうしの編集距離 DP を考える。K 回以内なら 2 つの添字の差の絶対値は必ず K 以下。この帯だけ計算すれば、全組み合わせを調べる必要はない。

関連：[`edit_distance_at_most`](../string/edit_distance.hpp)。[ABC386 F](../tests/atcoder/abc386_f.cpp) の使用例は K=1 にもそのまま使える。

</details>

### 6. GCD を求める対象を 3 個から N 個にする

<details>
<summary>発想と使用例</summary>

- **残る部分**：欲しいのは GCD の総和なので、GCD が d となる組の個数が分かればよい。
- **壊れる前提**：3 重ループで各組を列挙する方法は N が可変になると使えない。
- **新しい手**：全要素が d の倍数である組は `(K/d)^N` 個（整数除算）。この個数には GCD が d の倍数の組も混ざるので、倍数方向の Möbius 反転で GCD がちょうど d の組数を得る。

関連：[`multiple_zeta_transform(f, true)`](../math/convolution/divisor_convolution.hpp)（倍数 Möbius 反転）。[ABC162 E](../tests/atcoder/abc162_e.cpp) の使用例。

</details>

### 7. 部分木の反対側にも加算する

<details>
<summary>発想と使用例</summary>

- **残る部分**：部分木への一括加算は、部分木の根に差分を置いて最後に根からの和を求める。
- **壊れる前提**：指定された辺の片側が、固定した根に対する部分木とは限らない。
- **新しい手**：子側ならその部分木、親側なら全体から子側の部分木を除いた領域になる。親側への加算は根に +x、除外する子に -x を置く。

関連：[`Tree::parent` / `Tree::root_path_sums`](../graph/parent_tree.hpp)。[ABC138 D](../tests/atcoder/abc138_d.cpp) / [ABC187 E](../tests/atcoder/abc187_e.cpp) の使用例。

</details>

### 8. 平均が閾値以上の個数から K 番目へ

<details>
<summary>発想と使用例</summary>

- **残る部分**：各要素から閾値 x を引けば、区間平均が x 未満であることは変換後の区間和が負であることと同値。
- **壊れる前提**：閾値 x が入力で固定されているわけではない。
- **新しい手**：変換後の累積和の狭義転倒数 C(x) は平均が x 未満の区間数。基本問題は全区間数から C(x) を引き、発展では C(x)<K となる最大の整数 x を二分探索する。平均がちょうど x の区間は C(x) に入れない。

関連：[`inversion_number`](../algorithm/inversion_num.hpp)。[ARC075 E](../tests/atcoder/arc075_c.cpp) / [ABC488 E](../tests/atcoder/abc488_e.cpp) の使用例。

</details>

### 9. K 番目に近い点を 1 次元から 2 次元へ

<details>
<summary>発想と使用例</summary>

- **残る部分**：半径 r 以内に K 個以上点がある最小の r を二分探索する。
- **壊れる前提**：数直線上なら整列した点列で一つの区間を数えればよいが、平面上ではそうならない。
- **新しい手**：マンハッタン距離のひし形を (x+y,x-y) への座標変換で軸平行矩形にする。座標の片方で点を整列し、他方の値域を Wavelet Matrix で数える。外側の二分探索はそのまま。

関連：[`range_closed`](../utility/range_util.hpp) → [`manhattan_disk_to_chebyshev_rect`](../geometry/chebyshev_manhattan_dist.hpp) × [`WaveletMatrix::range_freq`](../data_structure/wavelet_matrix.hpp)。[ABC364 D](../tests/atcoder/abc364_d.cpp) / [ABC233 Ex](../tests/atcoder/abc233_h.cpp) の使用例。

</details>

### 10. 3 変数の和に係数を付ける

<details>
<summary>発想と使用例</summary>

- **残る部分**：1 変数を固定し、残り 2 変数の整数解の個数を数えられないか考える。
- **壊れる前提**：係数がすべて 1 なら残った和を満たす値の範囲は簡単に求まるが、係数が任意だとその範囲の全整数が解になるとは限らない。また発展問題の N は 10^6 なので、2 変数を全列挙することもできない。
- **新しい手**：固定した i に対して B j+C k=X-A i を考える。最大公約数による合同条件と整数解の間隔を使い、許された長方形内の整数解を一括で数える。

関連：[`count_diophantine`](../math/count_diophantine.hpp)。[ABC315 G](../tests/atcoder/abc315_g.cpp) の使用例。

</details>

### 11. 連続の条件を外し、区間ごとに中央を選ぶ

<details>
<summary>発想と使用例</summary>

- **残る部分**：中央の / を決めると、左右の 1 と 2 の少ない側に合わせるだけ。
- **壊れる前提**：部分列では文字を飛ばしてよいので、連続するランの長さだけでは決められない。またクエリごとに / をすべて調べると重い。
- **新しい手**：1・2 の累積和で左右の個数を読み、区間中の / を右へ動かすと左の個数は非減少、右の個数は非増加になることを利用する。大小が逆転する境目とその直前だけを比べる。

同じ文字列 `11//22` でも、連続部分文字列の最長は 1、部分列なら 5。部分列に / が存在しなければ 0。

関連：[`run_length_encoding`](../utility/util.hpp) → [`prefix_sums`](../algorithm/prefix_sums.hpp) × 単調な境界探索。[ABC381 C](../tests/atcoder/abc381_c.cpp) / [ABC381 E](../tests/atcoder/abc381_e.cpp) の使用例。

</details>

### 12. 転倒数を添字の回転から値の回転へ

これは厳密な制約の一般化ではなく、動かす軸を変えた双対的な問題。

<details>
<summary>発想と使用例</summary>

- **残る部分**：初回だけ転倒数を求め、回転の境界をまたいだ要素とのペアの変化を差分更新する。
- **壊れる前提**：添字の回転では先頭 1 個だけが移動する。値の回転では同じ値を持つ要素が複数同時に最大値から 0 へ戻る。
- **新しい手**：添字の回転は先頭の値 x から差分 N−1−2x。値の回転は各位置 i の差分 2i−(N−1)（0 始まり）を値ごとに合計する。同時に境界をまたぐ同値同士の寄与は両端で相殺される。

関連：[`inversion_number`](../algorithm/inversion_num.hpp)。[ABC190 F](../tests/atcoder/abc190_f.cpp) / [ABC396 F](../tests/atcoder/abc396_f.cpp) の使用例。

</details>
