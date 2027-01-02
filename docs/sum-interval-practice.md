# Σを減らす・区間を捉える練習

全探索の式を作れたのに間に合わないとき、いきなりデータ構造を選ばず、まず次の順で考える。

1. **何を固定するか**：左端・右端・値・寄与する要素のどれを外側にするか。
2. **何回現れるか**：同じ量を何度足すのか。担当する位置を一意に決められるか。
3. **どこまで連続するか**：有効な相手の範囲は一つの区間か。前後の境界だけで決められるか。
4. **何を持つか**：個数と和だけで十分か。全部調べず、変化したところだけ更新できるか。

以下の11問は、まず問題文だけ読んで10分考え、必要なときにヒントを一段ずつ開く。解法/APIを覚えるだけでなく、元の全探索から何を消したかを説明できれば合格。

## 1. Σのループを減らす

| 問題 | 考察の問い |
|---|---|
| [ABC058 D](https://atcoder.jp/contests/abc058/tasks/arc071_b) | 長方形をすべて列挙せず、直線1本の寄与で考えると？ |
| [ABC351 F](https://atcoder.jp/contests/abc351/tasks/abc351_f) | 右端の値を固定したら、左側のどんな値が必要？ |
| [ABC371 E](https://atcoder.jp/contests/abc371/tasks/abc371_e) | 値が重複しても、一つの区間で一回だけ数えるには？ |
| [ABC356 E](https://atcoder.jp/contests/abc356/tasks/abc356_e) | 小さい値を固定したとき、同じ商になる相手はいくつある？ |

<details>
<summary>ABC058 D：ヒント1</summary>

横の2本と縦の2本を選ぶ操作は独立している。まず横幅だけを全部足してみる。

<details>
<summary>ヒント2・使用例</summary>

面積の四重和は横幅の総和と縦幅の総和の積。一方の軸の昇順座標 z[i] は右端に i 回、左端に n−1−i 回使われるので、差の総和は Σ(2i+1−n)z[i]。四重和を O(N+M) に落とす。[コード（ModInt）](../tests/atcoder/arc071_b.cpp)

</details>
</details>

<details>
<summary>ABC351 F：ヒント1</summary>

右端を3に固定する。左側の5は寄与するか？ 寄与する値をすべて記憶して列挙する必要があるか？

<details>
<summary>ヒント2・使用例</summary>

j 固定で A[i]<A[j] を満たす i<j の個数を c、値の和を s とすると、寄与は A[j]c−s。添字の接頭区間 × 値の条件を `WaveletMatrix::count_sum_less(0,j,A[j])` に任せる。全体を値順に並べ替えると i<j が壊れる点に注意。O(N log N)。[コード](../tests/atcoder/abc351_f.cpp)

</details>
</details>

<details>
<summary>ABC371 E：ヒント1</summary>

値2が区間に何個含まれていても1点だけ足す。その1点をどの出現位置に担当させればよい？

<details>
<summary>ヒント2・使用例</summary>

区間内で最初に同じ値が出る位置 i に1点を担当させる。直前の同じ値の位置を p（なければ−1）とすると、左端は p+1..i、右端は i..N−1。寄与は (i−p)(N−i)。全区間の二重ループが1回の走査になる。O(N)。[コード](../tests/atcoder/abc371_e.cpp)

</details>
</details>

<details>
<summary>ABC356 E：ヒント1</summary>

小さい値が3のとき、大きい値3,4,5の商は1、6,7,8は2。全部の値を一つずつ調べる必要があるか？

<details>
<summary>ヒント2・使用例</summary>

小さい値 x を固定し、商 q ごとの相手を [qx,(q+1)x) として頻度の累積和で一括取得。x 同士の組だけは `choose2(freq[x])` で別に数える。M=max(A) として O(N+M log M)。調和級数 Σ M/x が二重ループでも間に合う理由。[コード](../tests/atcoder/abc356_e.cpp)

</details>
</details>

## 2. 全区間・長さ別の集計

| 問題 | 考察の問い |
|---|---|
| [ABC377 D](https://atcoder.jp/contests/abc377/tasks/abc377_d) | 右端を固定したとき、ダメな左端はどこまで？ |
| [ABC260 E](https://atcoder.jp/contests/abc260/tasks/abc260_e) | 短い区間が有効なら、同じ左端を持つ長い区間も有効？ |
| [ABC378 E](https://atcoder.jp/contests/abc378/tasks/abc378_e) | 区間和を両端の差にしても、剰余はそのまま引ける？ |
| [ABC390 F](https://atcoder.jp/contests/abc390/tasks/abc390_f) | ABC371 E と同じ考え方で、値の連続した塊を1個ずつ数えられる？ |

<details>
<summary>ABC377 D：ヒント1</summary>

禁止区間が [1,2]、右端が3なら、左端の候補1,2,3のどれが使えない？

<details>
<summary>ヒント2・使用例</summary>

右端 r までに終わった禁止区間の左端の最大を b とする。有効な左端は b+1..r（1-indexed）。b が減らないことを利用して右端を1回走査。O(N+M)。[コード](../tests/atcoder/abc377_d.cpp)

</details>
</details>

<details>
<summary>ABC260 E：ヒント1</summary>

左端を固定し、最短で条件を満たす区間の右端が見つかった。その右端をさらに右にずらしたら条件は壊れる？

<details>
<summary>ヒント2・使用例</summary>

最短の半開区間を [l,r) とすると、長さ r−l から M−l まで全部有効。最短右端は尺取り法（`shakutori_min`）で求め、長さの軸への差分加算と累積和でまとめる。右端が存在しない左端以降は打ち切れる。O(N+M)。[コード](../tests/atcoder/abc260_e.cpp)

</details>
</details>

<details>
<summary>ABC378 E：ヒント1</summary>

M=4 のとき、累積和の剰余が左端で3、右端で1なら、その差−2を何に直せばよい？

<details>
<summary>ヒント2・使用例</summary>

p[j] を累積和の剰余とすると、区間 [i,j) の剰余は p[j]−p[i]+M×[p[i]>p[j]]。差の二重和は Σ(2j−N)p[j]、補正の個数は転倒数。等しい剰余は補正不要。O(N log N)。[コード（prefix_sums × inversion_number）](../tests/atcoder/abc378_e.cpp)

</details>
</details>

<details>
<summary>ABC390 F：ヒント1</summary>

[1,3,2] を考える。区間に2を加えたら値の種類数は増えるが、消去すべき値の連続した塊はどう変化する？

<details>
<summary>ヒント2・使用例</summary>

値の連続した塊は各1回で消せ、間にない値をまたいで一度に消すことはできない。したがって塊の先頭 x に1点を担当させる条件は「x があり x−1 がない」。ABC371 E と同じく最初の x の位置 i を選ぶ。左端は直前の x と x−1 のうち遅い方より後、右端は次の x−1 より前。寄与は (i−max(prev_x,prev_{x−1}))×(next_{x−1}−i)。両端の境界だけで O(N) にできる。例 [1,3,2] では種類数の全区間和10に対し、塊の全区間和7。[コード](../tests/atcoder/abc390_f.cpp)

</details>
</details>

## 3. 区間を別の問題に変換する

| 問題 | 考察の問い |
|---|---|
| [ABC364 F](https://atcoder.jp/contests/abc364/tasks/abc364_f) | 区間の中で、まだつながっていない元頂点の隙間はいくつ？ |
| [ARC068 E](https://atcoder.jp/contests/arc068/tasks/arc068_c) | 停車駅に複数回当たる区間と高々1回当たる区間を分けるには？ |
| [EDPC W](https://atcoder.jp/contests/dp/tasks/dp_w) | 区間に1があるか知るために、過去の1を全部覚える必要はある？ |

<details>
<summary>ABC364 F：ヒント1</summary>

頂点2と3がすでにつながっているとき、[2,4] に新しい星の中心を加えるには何本の辺が必要だろう？

<details>
<summary>ヒント2・使用例</summary>

星を安い順に加えると、中心自身用1辺と、新たに覆う元頂点間の切れ目の数だけ辺が必要。区間 [L,R] の切れ目は半開 [L,R)。`IntervalSet::insert` は新規被覆長を返すので、その長さと1を足してコストを掛ける。全ての N−1 個の切れ目が覆われなければ連結不可能。O(Q log Q)。[コード](../tests/atcoder/abc364_f.cpp)

</details>
</details>

<details>
<summary>ARC068 E：ヒント1</summary>

d=3 のとき [1,6] は駅3と6の両方に当たる。長さが3未満なら、同じように複数の駅に当たることはある？

<details>
<summary>ヒント2・使用例</summary>

長さ d 以上の区間は必ず d の倍数を含む。短い区間だけなら倍数を高々1つ含むため、停車駅での被覆数をそのまま合計できる。d を昇順に進めるたびに短い区間を双対セグ木に追加し、d,2d,... の点取得を足す。O(N log M+M log² M)。[コード（DualRangeAdd）](../tests/atcoder/arc068_c.cpp)

</details>
</details>

<details>
<summary>EDPC W：ヒント1</summary>

右端 r まで決め終えた時点で [l,r] に1が含まれるか、最後に置いた1の位置だけで判定できないか？

<details>
<summary>ヒント2・使用例</summary>

最後の1が j である状態の最大得点を DP に持つ。位置 r を1にするなら過去の最大値を dp[r] に置く。その後、右端 r の区間 [l,r] の得点を j∈[l,r] に一度だけ加える。状態の最大値取得と区間加算を `RangeAddMax` に任せる。負の得点も含むので更新順（set が apply より先）と未登場の状態を読まないことに注意。O((N+M)log N)。[コード](../tests/atcoder/dp_w.cpp)

</details>
</details>

## 次の一歩（既存の使用例）

- [ABC355 D](https://atcoder.jp/contests/abc355/tasks/abc355_d) と [ABC489 C](https://atcoder.jp/contests/abc489/tasks/abc489_c)：同じ端点に触れる場合を交差とみなすか？ 閉区間・半開区間を区別する。
- [ABC233 D → ABC484 E](problem-generalizations.md)：区間和の等式を範囲に広げる。負数がある場合は単純な尺取り法が成立しない。
- [ABC407 F](https://atcoder.jp/contests/abc407/tasks/abc407_f)：区間の最大値を担当する位置を一意にし、今度は長さ別に寄与を配る。
- [ABC116 C → ABC490 E](problem-generalizations.md#原点区間の寿命を考える)：長さ制限つき区間操作。通常の差分だけでは寿命が見えない。
