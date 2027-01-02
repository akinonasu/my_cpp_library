# DP の発想別練習

DP（動的計画法）は、すでに決めた部分の情報を**次の選択に必要なものだけに絞る**考え方。ライブラリや高速化を選ぶ前に、まず素直な状態を立てる。

## コンテスト中の5ステップ

1. **状態**：`dp[...]` は「どこまで処理して、何を満たしたときの、何の値か」を一文で書く。同じ状態に集約しても、未来の選択肢と評価が変わらないか確認。
2. **初期化**：空の選択は1通り、和や費用は0。到達不能は数え上げなら0、最大化なら負の無限大、最小化なら正の無限大。問題によっては−1で代用できる。
3. **遷移**：小さい例を手書きする。取る/取らない、最後の選択、区間の分割点、子の結果の合成などに分ける。
4. **順番**：遷移元を先に確定させる。01ナップサックは別配列または降順。区間DPは幅の短い順。木は子から親。同じ状態へ戻る期待値は移項する。
5. **計算量**：状態数 × 1状態の遷移数。間に合わないなら、状態の圧縮、Σの累積和、max/minの範囲クエリ、重複計算の再利用を考える。最初からセグ木にしない。

## まず解く6問

[ABC490 C](https://atcoder.jp/contests/abc490/tasks/abc490_c) → [ABC369 D](https://atcoder.jp/contests/abc369/tasks/abc369_d) → [ABC281 D](https://atcoder.jp/contests/abc281/tasks/abc281_d) → [ABC179 D](https://atcoder.jp/contests/abc179/tasks/abc179_d) → [EDPC N](https://atcoder.jp/contests/dp/tasks/dp_n) → [ABC382 E](https://atcoder.jp/contests/abc382/tasks/abc382_e)

全28問（新規16問・既存12問）を、発想で6分類した。まず問題文だけを読み、自分で状態を1行書く。詰まったら問い・折りたたみヒントを順に見る。既に解いた問題も「何を忘れてよかったか」を復習する。

## 1. 状態を決める

| 問題 | 最初の問い |
|---|---|
| [ABC490 C](https://atcoder.jp/contests/abc490/tasks/abc490_c) | 直前の列よりも前のマスを全部覚える必要がある？ |
| [ABC369 D](https://atcoder.jp/contests/abc369/tasks/abc369_d) | 選んだ個数すべてを覚える？ 次に得る点数に必要な情報は？ |
| [ABC281 D](https://atcoder.jp/contests/abc281/tasks/abc281_d) | 同じ個数・余りなら、どちらの総和を残す？ |
| [ABC322 E](https://atcoder.jp/contests/abc322/tasks/abc322_e) | 目標値を超えた分は本当に覚える必要がある？ |
| [ABC275 F](https://atcoder.jp/contests/abc275/tasks/abc275_f) | 同じ残った総和でも、次の削除にかかる費用は同じ？ |
| [ABC345 E](https://atcoder.jp/contests/abc345/tasks/abc345_e) | 今までの最良の候補が次の色と同じなら？ |

<details>
<summary>ABC490 C：3状態（直前の列）</summary>

縦横の隣接だけが禁止。直前の列は「なし・上・下」の3状態で十分。横で同じ行が連続しないように遷移し、ブロックされたマスは選ばない。空列はなし=0、上下=到達不能。O(W)。各位置で新しい3状態を作ってから入れ替える。[コード](../tests/atcoder/abc490_c.cpp)

</details>
<details>
<summary>ABC369 D：2状態（選択数の偶奇）</summary>

今まで倒した個数が偶数/奇数の場合の最大経験値。倒さなければ状態を維持し、倒せば偶奇が入れ替わる。[5,1,10] の最初の2個では偶数の最良7と奇数5、最良7だけを残すと最後に2倍で10を倒す機会を失う。O(N)、O(1)。[コード](../tests/atcoder/abc369_d.cpp)

</details>
<details>
<summary>ABC281 D：選択数 × 余り</summary>

dp[j][r] = ちょうど j 個選んで、和が r mod D になる最大の総和。非負の値なので −1 は到達不能。dp[0][0]=0。各値で j を降順に更新する。同じ余りでより大きい和は常に有利。O(NKD)。[コード](../tests/atcoder/abc281_d.cpp)

</details>
<details>
<summary>ABC322 E：多次元の状態圧縮</summary>

各パラメータを min(P,値) に丸めれば (P+1)^K 状態で十分。P+1 進数で添字にし、dp[状態] は最小費用。何も開発していない状態0だけ0、他は∞。開発を選ぶ・選ばないを別配列に遷移。O(NK(P+1)^K)。[コード](../tests/atcoder/abc322_e.cpp)

</details>
<details>
<summary>ABC275 F：部分和と直前の削除状態</summary>

dp[s][b] = 処理済みの残した和が s、直前を削除したか b の最少操作数。今まで削除していなかった場所から新しい削除区間を始めるときだけ+1。最初は和0・直前は残した扱い。O(NM)。[コード](../tests/atcoder/abc275_f.cpp)

</details>
<details>
<summary>ABC345 E：最後の色を管理する</summary>

削除数ごとに「最後の色、最大得点」が必要。ただし次の1色を除外した最良候補を求めるだけなので、異なる色の上位2件を残せば十分。状態の全色を列挙しない。O(NK)。[コード（DistinctTopK）](../tests/atcoder/abc345_e.cpp)

</details>

## 2. ナップサック・復元・更新

| 問題 | 最初の問い |
|---|---|
| [ABC204 D](https://atcoder.jp/contests/abc204/tasks/abc204_d) | 2台のうち片方に割り当てる合計時間だけ覚えれば？ |
| [ABC271 D](https://atcoder.jp/contests/abc271/tasks/abc271_d) | 和が作れるだけでなく、実際の選び方をどう残す？ |
| [ABC032 D](https://atcoder.jp/contests/abc032/tasks/abc032_d) | 重さが大きすぎるなら、価値を添字にできる？ |
| [ABC321 F](https://atcoder.jp/contests/abc321/tasks/abc321_f) | 1個の品物の追加を逆にたどると、どんな順で削除できる？ |

<details>
<summary>4問の発想・使用例</summary>

- ABC204 D：実現可能な和の集合を更新、合計の半分に近い分割を探す。[コード（部分和ビット集合）](../tests/atcoder/abc204_d.cpp)
- ABC271 D：各カードの小さい面を選ぶことを基準にして差の部分和を作り、復元結果から表裏を決める。[コード（subset_sum_restore）](../tests/atcoder/abc271_d.cpp)
- ABC032 D：重さを添字にして最大価値、価値を添字にして最小重量、または品物数の小ささを使って半分全列挙。制約から選択。[コード](../tests/atcoder/abc032_d.cpp)
- ABC321 F：dp[s] = 和 s の選び方。追加は dp[s]+=dp[s−x] を降順、削除は dp[s]−=dp[s−x] を昇順。更新方向を変えないと同じ品物を複数回使う。[コード](../tests/atcoder/abc321_f.cpp)

</details>

## 3. 遷移の Σ・max/min を減らす

| 問題 | 最初の問い |
|---|---|
| [ABC179 D](https://atcoder.jp/contests/abc179/tasks/abc179_d) | 1か所から次の位置へ同じ値を配るとき、一つずつ足す？ |
| [ABC253 E](https://atcoder.jp/contests/abc253/tasks/abc253_e) | 次の値に来られる直前の値が2区間なら？ |
| [ABC339 E](https://atcoder.jp/contests/abc339/tasks/abc339_e) | 同じ末尾の値なら長い部分列だけ残してよい？ |
| [ABC234 G](https://atcoder.jp/contests/abc234/tasks/abc234_g) | 右端を伸ばすと、すべての左端で最大値・最小値が変わる？ |
| [EDPC W](https://atcoder.jp/contests/dp/tasks/dp_w) | 区間の得点を最後の1の位置だけで精算できる？ |
| [ABC480 G](https://atcoder.jp/contests/abc480/tasks/abc480_g) | 最後の区間の左端候補が多いとき、更新をどうまとめる？ |

<details>
<summary>ABC179 D：配る DP × 差分</summary>

dp[i] = i に到達する通り数。初期 dp[0]=1。移動長 [L,R] なら [i+L,i+R+1) に同じ通り数を配る。差分の2点更新と現在値の累積で O(NK)。素朴には各移動長を列挙して O(N²) になり得る。[コード](../tests/atcoder/abc179_d.cpp)

</details>
<details>
<summary>ABC253 E：もらう DP × 累積和</summary>

dp[v] = 末尾が v の通り数。各 v に対して禁止範囲 [v−K+1,v+K) の和を全体から引く（0-indexed）。K=0 は全体が許容。遷移元の総和を累積和で計算し、O(NM²)→O(NM)。[コード](../tests/atcoder/abc253_e.cpp)

</details>
<details>
<summary>ABC234 G：分割 DP × 単調スタック</summary>

dp[r] = [0,r) の各分割について、各区間(max−min) の積を足した値。最後の区間を [l,r) に固定すると Σ dp[l](max−min)。max 側と min 側に分離し、直前の自分より大きい位置（小さい位置）で、極値が変わる範囲を区切る。その範囲の dp の和だけを累積して更新する。素朴 O(N²)→O(N)。[コード](../tests/atcoder/abc234_g.cpp)

</details>
<details>
<summary>ABC339 E・EDPC W・ABC480 G：範囲 max/min と範囲更新</summary>

- ABC339 E：dp[x] = 値 x を末尾にする最長長。許される前の値区間の最大+1。O(N log V)（V は値域）。[コード（RangeMax）](../tests/atcoder/abc339_e.cpp)
- EDPC W：最後に1を置いた位置を状態にして、区間の右端でその区間に1を置いた全状態へ加算する。O((N+M)log N)。[コード（RangeAddMax）](../tests/atcoder/dp_w.cpp)
- ABC480 G：最後の区間の左端 l の候補をセグ木で持つ。右端が進むと最大・最小の変化する左端範囲を単調スタックで出して加算。長さ制限もクエリ範囲に反映。O(N log N)。[コード（RangeAddMin）](../tests/atcoder/abc480_g.cpp)

同じ区間の極値が登場する ABC234 G と ABC480 G でも、Σ と min の違いで持つべき量が変わる。

</details>

## 4. 区間・集合の分解

| 問題 | 最初の問い |
|---|---|
| [EDPC N](https://atcoder.jp/contests/dp/tasks/dp_n) | 最初の合体ではなく、最後の合体を固定すると？ |
| [ABC217 F](https://atcoder.jp/contests/abc217/tasks/abc217_f) | 先頭の相手を固定したとき、内側と右側の消去順は？ |
| [ABC343 G](https://atcoder.jp/contests/abc343/tasks/abc343_g) | 同じ文字列集合でも末尾が違うと、次に必要な長さは違う？ |

<details>
<summary>EDPC N：最後の操作で2区間に分ける</summary>

dp[l][r] = [l,r) を1個にする最小費用。最後の合体の直前は [l,k) と [k,r) が1個ずつ。dp[l][r] = min_k(dp[l][k]+dp[k][r])+sum(l,r)。長さ1の費用は0、小さい幅から順に。最小の隣接和を先に合体する貪欲は [6,4,4,6] で42、最適は40。O(N³)。[コード](../tests/atcoder/dp_n.cpp)

</details>
<details>
<summary>ABC217 F：区間 DP × 組合せ</summary>

dp[l][r] = [l,r) を全部消す操作順の個数。先頭 l の相手 k を固定すると、内側 [l+1,k) を消してから (l,k) を消す系列と、右側 [k+1,r) の系列に分けられる。系列を混ぜる組合せを掛ける（(l,k) も1操作に含める）。空区間は1通り、偶数幅で計算。O(N³)。[コード（Combination）](../tests/atcoder/abc217_f.cpp)

</details>
<details>
<summary>ABC343 G：部分集合 DP</summary>

包含される文字列を除いた後、dp[S][last] = 集合 S の文字列を含み last で終わる最短長。追加する長さは suffix-prefix の重なりで決まる。同じ S でも last が異なれば遷移費用が違う。O(2^N N²)（前処理を除く）。[コード](../tests/atcoder/abc343_g.cpp)

</details>

## 5. 木・グラフの DP と計算順

| 問題 | 最初の問い |
|---|---|
| [ABC341 F](https://atcoder.jp/contests/abc341/tasks/abc341_f) | 駒1個から生まれる操作回数は、他の駒に依存する？ |
| [ABC387 F](https://atcoder.jp/contests/abc387/tasks/abc387_f) | x₁≤x₂≤x₃≤x₁ なら何が確定する？ |
| [ABC348 E](https://atcoder.jp/contests/abc348/tasks/abc348_e) | 木の根を隣に移すと、どの点が近づきどの点が遠ざかる？ |
| [ABC222 F](https://atcoder.jp/contests/abc222/tasks/abc222_f) | 全頂点から距離を計算し直す？ 自分自身を候補から外すには？ |

<details>
<summary>ABC341 F：グラフの依存順 × ナップサック</summary>

dp[u] = 頂点 u の駒1個から派生する最大操作回数。各駒の操作は独立。移動先の重みの合計が W[u] 未満なので、各移動先は W[u] より小さい。重みの昇順に確定させ、隣接先を重さ W[v]、価値 dp[v] とする01ナップサックの最大+1。O(N log N+(N+M)max W)。[コード](../tests/atcoder/abc341_f.cpp)

</details>
<details>
<summary>ABC387 F：SCC × 木 DP × 累積和</summary>

閉路の大小関係から閉路内の値は同じ。SCC 縮約で出次数1以下の森になり、dp[u][j] = 成分 u の値を j+1 としたとき部分木を割り当てる通り数。子の値は親以下なので子の累積和を掛け、根の通り数を掛け合わせる。成分IDの昇順（子から親）で O(NM+N log N)。[コード](../tests/atcoder/abc387_f.cpp)

</details>
<details>
<summary>ABC348 E・ABC222 F：根ごとの答えを使い回す</summary>

- ABC348 E：部分木の重み和と距離和を合成し、根ごとの距離和を全方位木DPで得る。O(N)。[コード](../tests/atcoder/abc348_e.cpp)
- ABC222 F：根自身を含めない最大費用を、枝ごとに得る。辺を渡るときにその先の頂点の観光費を候補に含め、距離を足す。自分の観光費は最後に足さない。O(N)。[コード](../tests/atcoder/abc222_f.cpp)

</details>

## 6. 桁・確率・期待値

| 問題 | 最初の問い |
|---|---|
| [ABC154 E](https://atcoder.jp/contests/abc154/tasks/abc154_e) | 桁を左から付けるとき、上限との関係と非0の個数だけでよい？ |
| [ABC465 E](https://atcoder.jp/contests/abc465/tasks/abc465_e) | 数字の使用集合と余りは何種類の状態になる？ |
| [ABC235 F](https://atcoder.jp/contests/abc235/tasks/abc235_f) | 条件を満たす数の個数だけから総和は求まる？ |
| [ABC382 E](https://atcoder.jp/contests/abc382/tasks/abc382_e) | レア0枚なら残り必要枚数が減らない。その遷移をどう扱う？ |
| [ABC314 E](https://atcoder.jp/contests/abc314/tasks/abc314_e) | 0点で戻る確率がルーレットごとに異なるとき、どの式を比較する？ |

<details>
<summary>ABC154 E・ABC465 E：桁 DP の状態</summary>

- ABC154 E：非0の桁数を状態として1桁ずつ進める。上限との大小関係は桁DP API に任せる。上端を含むか注意。[コード](../tests/atcoder/abc154_e.cpp)
- ABC465 E：使用数字集合の bitmask と3で割った余りを状態にする。桁埋めの0と数の実際の桁の0を区別。[コード](../tests/atcoder/abc465_e.cpp)

</details>
<details>
<summary>ABC235 F：個数と総和を同時に持つ桁 DP</summary>

必要な数字の使用集合ごとに ways, sum を保つ。桁 d を付けた寄与は (ways,10×sum+d×ways)。leading zero の0を本物の0と数えない。mod 上で ways=0 でも sum=0 とは限らない。O(10D2^M)。[コード（digit_dp_fold）](../tests/atcoder/abc235_f.cpp)

</details>
<details>
<summary>ABC382 E：確率分布 DP → 期待値 DP</summary>

まずパックからレア j 枚が出る確率 p[j] を、各カードがレアかどうかの分布DPで求める。E[t] = あと t 枚必要な期待開封回数。E[0]=0、E[t]=1 + Σ p[j] E[max(0,t−j)]。j=0 の E[t] を左辺へ移し、残り枚数の小さい順に計算。O(N²+NX)。[コード](../tests/atcoder/abc382_e.cpp)

</details>
<details>
<summary>ABC314 E：自己ループありの行動選択 DP</summary>

E[t] = あと t 点必要な最小期待費用。ルーレット i の0以外の出目の個数を q とすれば候補 = (C_i P_i + Σ_{s>0} E[max(0,t−s)])/q。各ルーレットで戻る確率が違うので、移項・除算して候補を作った後で min を取る。O(MΣP_i)。[コード](../tests/atcoder/abc314_e.cpp)

</details>

## つながる練習

- [Σを減らす・区間を捉える練習](sum-interval-practice.md)：DP の遷移を速くする前に、Σの変形と区間の境界を練習する。
- [基本問題の一般化・制限版比較](problem-generalizations.md)：状態や制約が一つ増えたとき、元の考察をどう変えるか。
