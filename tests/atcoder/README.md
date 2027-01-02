# AtCoder の使用例

問題番号が分かるときは、コンテスト名と問題記号を空白で区切ってページ内検索してください。各行の**操作の説明 → 解答コード（.cpp）**、**括弧内の問題番号 → AtCoder の問題文**です。型・関数名やヘッダ名からは[ヘッダ・機能一覧](../../docs/library-index.md)へ。

## 分野から探す

[配列・集合](#examples-data-structures) · [グラフ・木](#examples-graphs) · [グリッド](#examples-grids) · [列・DP](#examples-sequences) · [数学](#examples-math) · [文字列](#examples-strings) · [幾何](#examples-geometry)

## 基本・発展の入り口

- 基本の操作： [一点更新と区間和（ABC442 D）](abc442_d.cpp) · [集合の前後検索（ABC217 D）](abc217_d.cpp) · [最短路（ABC340 D）](abc340_d.cpp)
- 発展の使い方： [区間ソート（ABC237 G）](abc237_g.cpp) · [動的な木のパス（ABC350 G）](abc350_g.cpp) · [複数パターンの出現を追う DP（ABC419 F）](abc419_f.cpp)

- [基本問題から制約・変数を一般化する（比較12組）](../../docs/problem-generalizations.md)

- [Σを減らす・区間を捉える練習（11問）](../../docs/sum-interval-practice.md)

- [DP の発想別練習（28問）](../../docs/dp-practice.md)

## 分野をまたぐ組み合わせ

問題を別の形に変換してから、もう一つのライブラリで解く使用例です。

| 問題 | 組み合わせ | 着眼点 |
|---|---|---|
| [ABC234 G](abc234_g.cpp) | 分割 DP × 単調スタック × 累積和 | 最後の区間の最大値・最小値の変化を分離し、開始位置ごとの寄与をまとめる |
| [ABC217 F](abc217_f.cpp) | 区間 DP × 組合せ | 先頭の相手を固定して内側と右側へ分け、独立した操作列を順序を保って混ぜる |
| [ABC341 F](abc341_f.cpp) | 重み順グラフ DP × 01ナップサック | 駒1個の操作回数を独立に考え、小さい重みから確定させる |
| [ABC387 F](abc387_f.cpp) | SCC × 木 DP × 累積和 | 閉路を同値の成分に縮約し、親以下の子の値を累積和で集計する |
| [ABC235 F](abc235_f.cpp) | 桁 DP × bitmask × 個数と総和 | 必要数字の出現集合を状態にし、末尾に桁を付けたときの総和を計算する |
| [ABC378 E](abc378_e.cpp) | 累積和の剰余 × 転倒数 | 区間剰余和の二重和を線形の寄与と負の差の補正回数に分ける |
| [ABC351 F](abc351_f.cpp) | 個数と総和 × Wavelet Matrix | 右端を固定し、左側で値が小さい要素の個数と和を取得する |
| [ABC356 E](abc356_e.cpp) | 商の区間分解 × 累積和 | 小さい値を固定して商が等しい値域ごとに組数を数える |
| [ABC260 E](abc260_e.cpp) | 尺取り法 × 長さの差分 | 最短の有効区間を探し、同じ左端から作れる長さを一括加算する |
| [ABC364 F](abc364_f.cpp) | 最小全域木 × 区間集合 | 星を追加する辺数を、新たに接続する切れ目の長さに変える |
| [ARC068 E](arc068_c.cpp) | 倍数列挙 × 双対セグ木 | 必ず当たる長い区間を分離し、短い区間だけ停車駅の被覆を足す |
| [EDPC W](dp_w.cpp) | 区間の終点 × DP × 遅延セグ木 | 最後の1の位置を状態にし、区間が終わるたび得点を一括更新する |
| [ABC230 G](abc230_g.cpp) | 数論の包除 × 二軸の疎な頻度集計 | 添字と順列値の共通約数を別々に数え、二次元表を持たず同時に GCD が 1 より大きい組を集計する |
| [ABC225 E](abc225_e.cpp) | 方向の正規化・偏角順 × 区間スケジューリング | 図形を原点から見える角度区間にし、同じ方向で接する境界も許して終了角順に選ぶ |
| [ARC088 E](arc088_c.cpp) | 文字列の回文構成 × 隣接交換距離 | 各文字の前半を元の順で拾って目標回文を一つ構成し、そこまでの最短交換数に変える |
| [ABC478 F](abc478_f.cpp) | 単調スタック × 木の探索順 | 木を作らず、各頂点の親を選べる位置の区間を直前の大きい値で決める |
| [ABC405 F](abc405_f.cpp) | 円の弦 × 括弧列 × 区間最小値 | 弦を開閉括弧にし、両端を共通に囲む弦の数を深さの最小値から求める |
| [ABC461 G](abc461_g.cpp) | 整数重み最適化 × 二部マッチング | 一般グラフの頂点を左右に複製し、重みの最大和を最大独立集合のサイズから求める |
| [ABC366 F](abc366_f.cpp) | 一次関数 × 偏角ソート × DP | 関数の交換順の利得差を外積にして、偏角順に並べた後は個数 DP で選ぶ |
| [ABC248 G](abc248_g.cpp) | Euler の φ 関数 × 木の経路集計 | GCD を約数ごとに分け、倍数の頂点だけ残した森の辺の寄与を合計する |
| [ABC360 F](abc360_f.cpp) | 区間交差 × 二次元走査線 × 遅延セグ木 | 選ぶ区間を点にし、交差条件の二つの長方形が最も重なる座標を求める |
| [AWC0231 E](awc0231_e.cpp) | 括弧の累積深さ × セグ木の境界探索 | 深さの下限・上限に違反する位置と最大深さへ初めて届く位置を探し、同じ深さの終点を数える |
| [AGC038 C](agc038_c.cpp) | GCD 畳み込み × LCM の恒等式 | lcm(x,y) = xy / gcd(x,y) に直し、GCD 別の重み付き和から LCM の総和を求める |
| [ARC197 C](arc197_c.cpp) | 素数篩 × Fenwick 木 | 素数の個数で探索範囲を保証し、倍数を削除した後の k 番目を探す |
| [ABC191 F](abc191_f.cpp) | 疎な約数列挙 × GCD | 各約数の倍数だけで GCD を集約し、値域全体を確保しない |
| [ABC168 E](abc168_e.cpp) | 方向の正規化・90度回転 × 組合せ | 直交する方向を対にして、片方だけから選ぶ通り数を掛け合わせる |
| [AWC0228 E](awc0228_e.cpp) | 区間併合 × 直交線分交差数 | 同方向の重複を消して縦横の交差を引く |
| [AWC0229 E](awc0229_e.cpp) | 区間交差数 × 転倒数 | 円を軸上の区間に射影し、閉区間の交差対数から両端が厳密に包含される対を引く |
| [ABC457 G](abc457_g.cpp) | 座標変換 × LIS | 時刻・位置の到達条件を単調な部分列に変える |
| [ABC379 F](abc379_f.cpp) | 単調スタック × Wavelet Matrix | 遮るビルの添字を区間頻度に変える |
| [ABC257 G](abc257_g.cpp) | Z アルゴリズム × 最小区間被覆 | 接頭辞の連結を区間の被覆に変える |
| [ABC445 E](abc445_e.cpp) | 素因数分解 × 異なるキーの上位2件 | 1 要素を除いた素数指数の最大を求める |
| [ABC213 F](abc213_f.cpp) | 接尾辞配列・LCP × Cartesian 木 | 共通接頭辞長の和を区間最小値の分割で集計する |
| [ABC451 G](abc451_g.cpp) | グラフ × XOR 基底 × Binary Trie | 閉路の XOR を消して点対を数える |
| [ABC452 G](abc452_g.cpp) | ランレングス圧縮 × 接尾辞配列・LCP | 条件を満たす連長を符号化して異なる部分文字列を数える |
| [ABC207 D](abc207_d.cpp) | 偏角ソート × KMP | 回転・平行移動で合同かを巡回列の一致に変える |
| [ABC401 F](abc401_f.cpp) | 木の偏心度 × 重み付き絶対距離和 | 木を結んだときの直径の総和を整数軸へ移す |
| [ABC413 G](abc413_g.cpp) | 近傍点対列挙 × Union-Find | 巨大盤面の到達判定を壁の連結性に変える |
| [ABC461 D](abc461_d.cpp) | 二次元累積和 × 単調境界 | 長方形の和が K 以下となる端点の組を数える |
| [ABC465 G](abc465_g.cpp) | 区間集合 × 剰余の数え上げ | mex の変化を円環上の区間と開始点の頻度に変える |
| [ABC470 F](abc470_f.cpp) | Union-Find × 多項係数 | 連結成分内の文字の並べ方と交換の偶奇を数える |
| [ABC480 G](abc480_g.cpp) | 単調スタック × 遅延セグメント木 | 極値が変わる開始位置を区間更新して分割 DP を進める |
| [ARC201 C](arc201_c.cpp) | Trie × Static Top Tree | 接頭辞での被覆を頂点更新つきの木 DP に変換する |
| [ABC311 G](abc311_g.cpp) | 二次元累積和 × Cartesian 木 | 各列の最小値を木にし、最小値を保つ最大幅の矩形を評価する |
| [ABC479 F](abc479_f.cpp) | 座標圧縮 × 転倒数 | 人同士と空きマスとのすれ違いを分離して最小交換回数を数える |
| [ABC222 E](abc222_e.cpp) | 重軽分解 × 部分和 DP | 木の辺の通過回数を集計し、赤青の差を部分和に変える |
| [ARC115 D](arc115_d.cpp) | Union-Find × 二項係数 × 多項式積 | 各連結成分の奇数次数頂点数を偶数次の母関数にし、全域森の外の辺を自由に選ぶ |
| [ABC331 G](abc331_g.cpp) | 包除原理・期待値 × 多項式積 × 逆数 | 未収集のラベル集合を母関数の係数にして、幾何級数の和をまとめる |
| [ABC274 G](abc274_g.cpp) | Grid の転置 × 二部グラフ最小頂点被覆 | 壁で分かれた横・縦区間を頂点とし、空きマスを辺に変える |
| [ABC438 G](abc438_g.cpp) | 関数グラフ × Wavelet Matrix | 周期列の相手の添字をサイクルにし、min の総和を周回と端数で集計する |
| [ABC218 G](abc218_g.cpp) | 木の走査順 × 永続 Binary Trie | 親の版から分岐して根から葉の中央値を求め、逆順の木 DP で勝負を評価する |
| [ABC479 G](abc479_g.cpp) | 平面幾何 × 有理数 × 重み付き中央値 | 比例条件を原点を通る直線とし、外積の絶対値の和を厳密に最小化する |
| [ABC371 G](abc371_g.cpp) | 関数グラフ × 素因数分解・合同式 | 全ての閉路に共通する回転回数を素数冪ごとの剰余で管理する |
| [ABC266 F](abc266_f.cpp) | LowLink × Union-Find | 橋だけで連結しているかを判定し、単純パスが一意かを答える |
| [典型90 041](typical90_041.cpp) | 凸包 × 格子点数 | 最短の塀を凸包にし、内部・境界格子点の個数から追加の杭を数える |
| [ABC228 F](abc228_f.cpp) | 二次元累積和 × スライド窓の集約（SWAG） | 小長方形の和を盤面に並べ、縦横の窓最大値から相手の最善手を求める |
| [ABC384 G](abc384_g.cpp) | Mo の順序 × Fenwick 木 | 独立な2本の接頭辞を動かし、追加・削除する値の絶対差和を集計する |
| [ABC211 F](abc211_f.cpp) | 多角形の向き × 矩形加算・一点取得 | 縦辺の通過を符号付き矩形加算に変え、各点を含む多角形の個数を求める |
| [ABC258 E](abc258_e.cpp) | 尺取り法 × 関数グラフ | 1箱に詰める最短区間を求め、次の開始位置を関数グラフの辺にする |
| [ABC210 F](abc210_f.cpp) | 素因数分解 × 2-SAT | 互いに素を「各素数を含む面のうち高々1枚の選択」という論理制約に変える |
| [ABC238 G](abc238_g.cpp) | 素因数分解 × Mo 法 | 積を作らず素数指数の3で割った余りを持ち、小さい素数は累積値で処理する |
| [ABC212 H](abc212_h.cpp) | Nim × XOR 変換 × 等比和 | 山の個数ごとの XOR 畳み込みを変換後の等比和にまとめ、XOR が非零の選び方を数える |
| [ABC304 F](abc304_f.cpp) | 文字列の周期 × 約数束のメビウス反転 | 出勤を強制される剰余類を数え、約数ごとの周期を最小周期別に数え直す |
| [ABC198 F](abc198_f.cpp) | 立体の回転 × 母関数・Bostan–Mori 法 | 回転で同じ値になる面の閉路を重み付きの変数にし、固定される整数の配置数を遠い係数から求める |
| [ABC295 F](abc295_f.cpp) | Aho–Corasick × 桁 DP | 桁を文字列として読み、各状態に数の個数と重なりを含む出現回数の総和を持つ |
| [ABC237 Ex](abc237_h.cpp) | 回文木 × 最大反鎖 | 回文の内側と最長の真の回文接尾辞の2辺で包含関係を表し、互いに含まない集合を選ぶ |
| [ABC133 F](abc133_f.cpp) | 木の部分木区間・LCA × 矩形加算・一点取得 | 色付き辺を部分木と色の矩形にし、根からの色別本数と長さを経路の差分で求める |
| [典型90 049](typical90_049.cpp) | 隣接 XOR 差分 × 最小全域木 | 区間反転を境界2頂点の反転に変え、任意のビット列が作れる条件を連結性にする |
| [ABC283 F](abc283_f.cpp) | マンハッタン最小全域木 × 最近点 | 順列の添字と値を平面の点にし、最小全域木の各頂点に接続する最短辺から最近点距離を求める |
| [ABC233 Ex](abc233_h.cpp) | マンハッタン距離の座標変換 × Wavelet Matrix | 距離の k 番目を半径の二分探索にし、ひし形を軸平行矩形に移して点数を数える |
| [ABC193 F](abc193_f.cpp) | 市松反転 × 順序付きラベル最適化 | 白黒を市松模様で反転し、異色辺の最大化を隣接ラベルの不一致費用の最小化に変える |
| [ABC256 F](abc256_f.cpp) | 累積和 × 等差数列の区間加算 | 元の列の一点更新を2重累積和の等差数列加算に変え、3重累積和を区間和で読む |
| [ABC232 G](abc232_g.cpp) | 剰余・円周の座標圧縮 × Dijkstra | 完全グラフの剰余距離を円環の隣接座標間の有向距離にし、線形本数の辺で最短路を求める |
| [ABC335 E](abc335_e.cpp) | Union-Find × DAG の最長路 | 隣接する同値頂点を縮約し、小さい値から大きい値への辺の最長路で異なる値の個数を求める |
| [ABC380 G](abc380_g.cpp) | 期待値 × 窓の転倒数 | 窓をまたぐ転倒の総数は不変なので、窓内の転倒数の平均を引いてシャッフル後の平均を足す |
| [ABC456 F](abc456_f.cpp) | min-plus 行列 × スライド窓集約（SWAG） | 2状態の休日 DP を遷移行列にし、K 日の非可換な合成をスライド窓で求める |
| [ABC160 F](abc160_f.cpp) | 全方位木 DP × 二項係数 | 部分木内の順序を保存して混ぜる通り数を二項係数で数え、根を変えて全頂点分求める |
| [ABC135 F](abc135_f.cpp) | KMP × Union-Find | 周期文字列の一致開始点を辺に変え、成分がパスか閉路かで繰り返し読める回数を求める |
| [ABC336 G](abc336_g.cpp) | 文字列の重なり × 有向オイラー路数・組合せ | 4ビット列を前後3ビット間の辺にし、同じ辺を区別しないオイラー路の数を求める |
| [ABC346 G](abc346_g.cpp) | 前後の出現位置 × 矩形和集合 | 一度だけ現れる値を含む端点対を矩形にし、重複する区間も和集合で一度だけ数える |

<a name="以前のabc"></a>
<a name="最近のabc新しい回から"></a>
<a name="abc-以外の使用例"></a>

## 分野別の使用例

複数の機能を使う問題も、主役となる API の分野にまとめています。

<a name="examples-data-structures"></a>

### 配列・集合

- [右端を固定し、左側で値が小さい要素の個数と総和を取得する](abc351_f.cpp)（[ABC351 F](https://atcoder.jp/contests/abc351/tasks/abc351_f)）
- [最短の有効区間を尺取りし、長さ別の答えを差分で集計する](abc260_e.cpp)（[ABC260 E](https://atcoder.jp/contests/abc260/tasks/abc260_e)）
- [必ず当たる長い区間を分離し、短い区間の停車駅での被覆を足す](arc068_c.cpp)（[ARC068 E](https://atcoder.jp/contests/arc068/tasks/arc068_c)）
- [深さの下限・上限に違反する位置と最大深さへ初めて届く位置を探し、同じ深さの終点を数える](awc0231_e.cpp)（[AWC0231 E](https://atcoder.jp/contests/awc0231/tasks/awc0231_e)）
- [元の列の一点更新を2重累積和の等差数列加算に変え、3重累積和を区間和で読む](abc256_f.cpp)（[ABC256 F](https://atcoder.jp/contests/abc256/tasks/abc256_f)）
- [窓をまたぐ転倒の総数は不変なので、窓内の転倒数の平均を引いてシャッフル後の平均を足す](abc380_g.cpp)（[ABC380 G](https://atcoder.jp/contests/abc380/tasks/abc380_g)）
- [2本の接頭辞をMoの帯順で動かし、Fenwick木で値の個数と総和を管理して絶対差和を更新する](abc384_g.cpp)（[ABC384 G](https://atcoder.jp/contests/abc384/tasks/abc384_g)）
- [長さの異なる周期列で片側を固定し、相手の添字のサイクル上の区間を Wavelet Matrix で集計する](abc438_g.cpp)（[ABC438 G](https://atcoder.jp/contests/abc438/tasks/abc438_g)）
- [円環の存在値を区間集合で管理し、開始点の剰余の頻度から mex の総和を更新する](abc465_g.cpp)（[ABC465 G](https://atcoder.jp/contests/abc465/tasks/abc465_g)）
- [直前の高いビルの添字を Wavelet Matrix に載せ、2地点から見えるビルを数える](abc379_f.cpp)（[ABC379 F](https://atcoder.jp/contests/abc379/tasks/abc379_f)）
- [白マスの区間集合から塗った区間を除き、残った長さを求める](abc435_e.cpp)（[ABC435 E](https://atcoder.jp/contests/abc435/tasks/abc435_e)）
- [値ごとの個数と総和を二つの Fenwick 木に持たせ、上下限で丸めた後の和を求める](abc432_e.cpp)（[ABC432 E](https://atcoder.jp/contests/abc432/tasks/abc432_e)）
- [値の近い組がない区間を、順序付き集合を出し入れする尺取りで数える](abc444_e.cpp)（[ABC444 E](https://atcoder.jp/contests/abc444/tasks/abc444_e)）
- [文字の個数差を累積和に変換し、その列の転倒数から条件を満たす部分文字列を数える](abc441_e.cpp)（[ABC441 E](https://atcoder.jp/contests/abc441/tasks/abc441_e)）
- [各値の左右にある小さい値の個数を Fenwick 木で数え、条件を満たす部分列を集計する](abc439_f.cpp)（[ABC439 F](https://atcoder.jp/contests/abc439/tasks/abc439_f)）
- [布を左端順に並べ、右端の前駆値と重複数から区間を覆えるか判定する](abc457_e.cpp)（[ABC457 E](https://atcoder.jp/contests/abc457/tasks/abc457_e)）
- [値を出現頻度の順に並べ、増えていく候補集合から辞書順の k 番目を取り出す](abc449_e.cpp)（[ABC449 E](https://atcoder.jp/contests/abc449/tasks/abc449_e)）
- [尺取りで `InversionWindow` を使い、転倒数がちょうど K の区間を数える](abc452_f.cpp)（[ABC452 F](https://atcoder.jp/contests/abc452/tasks/abc452_f)）
- [内積木に同じ列を二つ持たせ、区間加算しながら二乗和を求める](abc455_f.cpp)（[ABC455 F](https://atcoder.jp/contests/abc455/tasks/abc455_f)）
- [加算と下限付きの写像を合成し、更新ごとに最後の返信時刻を求める](abc467_f.cpp)（[ABC467 F](https://atcoder.jp/contests/abc467/tasks/abc467_f)）
- [加算・下限・上限の操作列を一つの写像にして、すべての入力値に適用する](abc196_e.cpp)（[ABC196 E](https://atcoder.jp/contests/abc196/tasks/abc196_e)）
- [行・列の最終更新時刻だけを Fenwick 木に残し、黒マス数の増減を数える](abc461_e.cpp)（[ABC461 E](https://atcoder.jp/contests/abc461/tasks/abc461_e)）
- [区間の最小値・最大値の位置を求め、交換を二つのセグ木に反映する](abc476_e.cpp)（[ABC476 E](https://atcoder.jp/contests/abc476/tasks/abc476_e)）
- [文字集合の OR をスライド窓で保ち、3区間それぞれが A・B・C を含む分割を数える](abc485_d.cpp)（[ABC485 D](https://atcoder.jp/contests/abc485/tasks/abc485_d)）
- [負数も含む区間和の上下限を、順序付き多重集合に入れた累積和の順位差で数える](abc484_e.cpp)（[ABC484 E](https://atcoder.jp/contests/abc484/tasks/abc484_e)）
- [未定・単色・矛盾をモノイドにし、一点更新しながら区間を単色にできるか判定する](abc484_f.cpp)（[ABC484 F](https://atcoder.jp/contests/abc484/tasks/abc484_f)）
- [合計と途中の最小・最大を非可換な集約にし、1手だけ反転したときの座標範囲を求める](abc483_d.cpp)（[ABC483 D](https://atcoder.jp/contests/abc483/tasks/abc483_d)）
- [疎な二次元 Fenwick 木で、区間の大きい値から何個足せば指定の和に届くかを求める](abc467_g.cpp)（[ABC467 G](https://atcoder.jp/contests/abc467/tasks/abc467_g)）
- [永続セグ木の版番号をコピーし、別名の配列を O(1) で複製してから独立に更新する](abc453_g.cpp)（[ABC453 G](https://atcoder.jp/contests/abc453/tasks/abc453_g)）
- [ジャンルごとに最良の1件を残し、除外するジャンルがあるときの上位候補を選ぶ](abc447_g.cpp)（[ABC447 G](https://atcoder.jp/contests/abc447/tasks/abc447_g)）
- [隣接交換を Fenwick 木の2回の一点更新にし、区間和を求める](abc442_d.cpp)（[ABC442 D](https://atcoder.jp/contests/abc442/tasks/abc442_d)）
- [皿の反転と表向きの皿への加算を遅延セグ木で合成し、区間の最大個数を求める](abc441_g.cpp)（[ABC441 G](https://atcoder.jp/contests/abc441/tasks/abc441_g)）
- [辺の追加の途中で、指定した頂点の連結成分だけを列挙する](past202203_h.cpp)（[第10回PAST H](https://atcoder.jp/contests/past202203-open/tasks/past202203_h)）
- [Union-Find の併合に成功したときだけ、左右の成分の黒頂点数を足す](abc420_e.cpp)（[ABC420 E](https://atcoder.jp/contests/abc420/tasks/abc420_e)）
- [過去の文字列を共有して連結し、展開せずに指定位置の文字を読む](abc417_g.cpp)（[ABC417 G](https://atcoder.jp/contests/abc417/tasks/abc417_g)）
- [マスを1つずつ反転し、連続する黒い区間の個数を求める](abc411_c.cpp)（[ABC411 C](https://atcoder.jp/contests/abc411/tasks/abc411_c)）
- [Cartesian 木で区間最大値を担当する位置を決め、等差数列加算で長さ別の最大値の総和を求める](abc407_f.cpp)（[ABC407 F](https://atcoder.jp/contests/abc407/tasks/abc407_f)）
- [直前の答えから決まる数を動的セグ木に追加し、昇順の奇数番目だけを合計する](abc403_g.cpp)（[ABC403 G](https://atcoder.jp/contests/abc403/tasks/abc403_g)）
- [Union-Find の併合が失敗した辺だけを除き、森にするのに必要な削除数を数える](abc399_c.cpp)（[ABC399 C](https://atcoder.jp/contests/abc399/tasks/abc399_c)）
- [挿入を逆からたどり、Fenwick 木の境界探索で左から k 番目の空き位置を埋める](abc392_f.cpp)（[ABC392 F](https://atcoder.jp/contests/abc392/tasks/abc392_f)）
- [単調な配列を遅延セグ木で持ち、値域の両端を `max_right` で探して区間加算する](abc389_f.cpp)（[ABC389 F](https://atcoder.jp/contests/abc389/tasks/abc389_f)）
- [下のバーから順に、区間最小値で着地する行を求め、バーの幅全体に新しい高さを代入する](abc382_f.cpp)（[ABC382 F](https://atcoder.jp/contests/abc382/tasks/abc382_f)）
- [同色の連続区間を塗り替え、左右の同じ色の区間を Union-Find で併合する](abc380_e.cpp)（[ABC380 E](https://atcoder.jp/contests/abc380/tasks/abc380_e)）
- [加算だけの区間を区間和で飛ばし、乗算の候補だけをセグ木の境界探索で拾う](abc368_g.cpp)（[ABC368 G](https://atcoder.jp/contests/abc368/tasks/abc368_g)）
- [村の座標を圧縮せず、動的セグ木で指定範囲の人口を合計する](abc371_d.cpp)（[ABC371 D](https://atcoder.jp/contests/abc371/tasks/abc371_d)）
- [二つの区間を並べ替えて一致するかを区間多重集合ハッシュで判定する](abc367_f.cpp)（[ABC367 F](https://atcoder.jp/contests/abc367/tasks/abc367_f)）
- [2列への区間加算を別々に処理し、対応する要素の積の区間和を求める](abc357_f.cpp)（[ABC357 F](https://atcoder.jp/contests/abc357/tasks/abc357_f)）
- [座標集合の更新と近接成分のサイズ](abc356_f.cpp)（[ABC356 F](https://atcoder.jp/contests/abc356/tasks/abc356_f)）
- [問い合わせの半開区間と交差する予約を数え、常に空いている部屋数を求める](abc489_c.cpp)（[ABC489 C](https://atcoder.jp/contests/abc489/tasks/abc489_c)）
- [閉区間の右端を1だけ延ばし、端点だけで接する場合も含めて交差する組を数える](abc355_d.cpp)（[ABC355 D](https://atcoder.jp/contests/abc355/tasks/abc355_d)）
- [逆順列の区間最小値と最大値から、連続する K 個の値の位置の差を最小化する](abc352_d.cpp)（[ABC352 D](https://atcoder.jp/contests/abc352/tasks/abc352_d)）
- [範囲更新の任意取り消しと一点最大値](abc342_g.cpp)（[ABC342 G](https://atcoder.jp/contests/abc342/tasks/abc342_g)）
- [区間反転では境界の隣接一致だけを更新し、区間内の一致数で交互列かを判定する](abc341_e.cpp)（[ABC341 E](https://atcoder.jp/contests/abc341/tasks/abc341_e)）
- [双対セグ木で1箱を空にし、全周分と余りの区間加算でボールを配る](abc340_e.cpp)（[ABC340 E](https://atcoder.jp/contests/abc340/tasks/abc340_e)）
- [Wavelet Matrix で直前の答えに依存する区間のしきい値以下の総和を求める](abc339_g.cpp)（[ABC339 G](https://atcoder.jp/contests/abc339/tasks/abc339_g)）
- [区間内の1要素をランダムに書き換える操作を、期待値への区間アフィン変換として扱う](abc332_f.cpp)（[ABC332 F](https://atcoder.jp/contests/abc332/tasks/abc332_f)）
- [出現回数が正の値を区間集合に入れ、一点更新のたびに mex を求める](abc330_e.cpp)（[ABC330 E](https://atcoder.jp/contests/abc330/tasks/abc330_e)）
- [差分制約を順に追加し、既存の制約と矛盾しないものだけを採用する](abc328_f.cpp)（[ABC328 F](https://atcoder.jp/contests/abc328/tasks/abc328_f)）
- [印字できる時間帯に別々の時刻を割り当て、処理できる製品の最大数を求める](abc325_d.cpp)（[ABC325 D](https://atcoder.jp/contests/abc325/tasks/abc325_d)）
- [同じ日に減る錠数を順序付き連想配列にまとめ、合計が K 以下になる最初の日を求める](abc309_c.cpp)（[ABC309 C](https://atcoder.jp/contests/abc309/tasks/abc309_c)）
- [多重集合の追加・削除に合わせて隣接する値の XOR を管理し、最小を読む](abc308_g.cpp)（[ABC308 G](https://atcoder.jp/contests/abc308/tasks/abc308_g)）
- [無効化する攻撃の種類数を必要なときだけ増やし、各個数で何体倒せるかを求める](abc314_g.cpp)（[ABC314 G](https://atcoder.jp/contests/abc314/tasks/abc314_g)）
- [得点を1つずつ更新し、大きい方から K 個の和を求める](abc306_e.cpp)（[ABC306 E](https://atcoder.jp/contests/abc306/tasks/abc306_e)）
- [客数ごとの売上を直線として登録し、商品価値ごとの最大売上を Li Chao 木で求める](abc289_g.cpp)（[ABC289 G](https://atcoder.jp/contests/abc289/tasks/abc289_g)）
- [個数をまとめて更新し、点数の高い方から指定枚数を取った合計を求める](abc287_g.cpp)（[ABC287 G](https://atcoder.jp/contests/abc287/tasks/abc287_g)）
- [長さを固定した窓を1つずつずらし、小さい方から k 個の和を更新する](abc281_e.cpp)（[ABC281 E](https://atcoder.jp/contests/abc281/tasks/abc281_e)）
- [固定長の各区間について左端から順に 1, 2, … と重みを付け、重み付き和の最大値を求める](abc267_c.cpp)（[ABC267 C](https://atcoder.jp/contests/abc267/tasks/abc267_c)）
- [移動できる範囲を座標変換し、疎な二次元セグ木の矩形最大値で DP を進める](abc266_h.cpp)（[ABC266 Ex](https://atcoder.jp/contests/abc266/tasks/abc266_h)）
- [前回の収穫日が同じ区間を列挙し、経過日数と木の番号の和で収穫数を求める](abc255_h.cpp)（[ABC255 Ex](https://atcoder.jp/contests/abc255/tasks/abc255_h)）
- [矩形の GCD を左上の値と、縦横の隣接差の区間 GCD に分ける](abc254_f.cpp)（[ABC254 F](https://atcoder.jp/contests/abc254/tasks/abc254_f)）
- [列への区間加算を差分の永続セグ木で記録し、最後の行代入以降の加算だけを取得する](abc253_f.cpp)（[ABC253 F](https://atcoder.jp/contests/abc253/tasks/abc253_f)）
- [指定した区間内で、値が X に等しい要素の個数を Wavelet Matrix の rank で求める](abc248_d.cpp)（[ABC248 D](https://atcoder.jp/contests/abc248/tasks/abc248_d)）
- [色ごとの出現回数 c に対する c/2 の和を `range_frequency_sum` で求める](abc242_g.cpp)（[ABC242 G](https://atcoder.jp/contests/abc242/tasks/abc242_g)）
- [重複を含む多重集合で、境界値以下・以上の k 番目の要素を探す](abc241_d.cpp)（[ABC241 D](https://atcoder.jp/contests/abc241/tasks/abc241_d)）
- [昇順・降順の区間ソートをそのまま実行し、指定の値が最後にある位置を読む](abc237_g.cpp)（[ABC237 G](https://atcoder.jp/contests/abc237/tasks/abc237_g)）
- [2点の括弧を交換し、任意の区間が正しい括弧列か判定する](abc223_f.cpp)（[ABC223 F](https://atcoder.jp/contests/abc223/tasks/abc223_f)）
- [切れ目を順序付き集合に追加し、指定位置のすぐ左右の切れ目から長さを求める](abc217_d.cpp)（[ABC217 D](https://atcoder.jp/contests/abc217/tasks/abc217_d)）
- [整数の空き枠を区間に割り当て、すべてのボールを別々の箱に入れられるか判定する](abc214_e.cpp)（[ABC214 E](https://atcoder.jp/contests/abc214/tasks/abc214_e)）
- [1 始まりの閉区間を半開区間に直し、静的な区間内の色の種類数をまとめて数える](abc174_f.cpp)（[ABC174 F](https://atcoder.jp/contests/abc174/tasks/abc174_f)）

<a name="examples-graphs"></a>

### グラフ・木

- [コマ1個の最大操作回数を重み順に確定しナップサックで子の選択を行う](abc341_f.cpp)（[ABC341 F](https://atcoder.jp/contests/abc341/tasks/abc341_f)）
- [大小関係の閉路をSCCに縮約し、親以下の子の値を累積和で集計する](abc387_f.cpp)（[ABC387 F](https://atcoder.jp/contests/abc387/tasks/abc387_f)）
- [全方位木DPで辺を渡る時だけ観光費を含め、自分自身を除外する](abc222_f.cpp)（[ABC222 F](https://atcoder.jp/contests/abc222/tasks/abc222_f)）
- [安い星を順に追加して元頂点の切れ目の新規被覆長から最小全域木を求める](abc364_f.cpp)（[ABC364 F](https://atcoder.jp/contests/abc364/tasks/abc364_f)）
- [木を作らず、各頂点の親を選べる位置の区間を直前の大きい値で決める](abc478_f.cpp)（[ABC478 F](https://atcoder.jp/contests/abc478/tasks/abc478_f)）
- [一般グラフの頂点を左右に複製し、重みの最大和を最大独立集合のサイズから求める](abc461_g.cpp)（[ABC461 G](https://atcoder.jp/contests/abc461/tasks/abc461_g)）
- [部分木への加算をまとめ、根からの和を求める](abc138_d.cpp)（[ABC138 D](https://atcoder.jp/contests/abc138/tasks/abc138_d)）
- [辺を切った親側への加算を全体加算と部分木減算に直す](abc187_e.cpp)（[ABC187 E](https://atcoder.jp/contests/abc187/tasks/abc187_e)）
- [色付き辺を部分木と色の矩形にし、根からの色別本数と長さを経路の差分で求める](abc133_f.cpp)（[ABC133 F](https://atcoder.jp/contests/abc133/tasks/abc133_f)）
- [区間反転を境界2頂点の反転に変え、任意のビット列が作れる条件を連結性にする](typical90_049.cpp)（[典型90 049](https://atcoder.jp/contests/typical90/tasks/typical90_aw)）
- [完全グラフの剰余距離を円環の隣接座標間の有向距離にし、線形本数の辺で最短路を求める](abc232_g.cpp)（[ABC232 G](https://atcoder.jp/contests/abc232/tasks/abc232_g)）
- [隣接する同値頂点を縮約し、小さい値から大きい値への辺の最長路で異なる値の個数を求める](abc335_e.cpp)（[ABC335 E](https://atcoder.jp/contests/abc335/tasks/abc335_e)）
- [各面を素因数分解し、素数ごとの高々1選択を補助変数つきの2-SATに変換する](abc210_f.cpp)（[ABC210 F](https://atcoder.jp/contests/abc210/tasks/abc210_f)）
- [周期列で目標重量に達する最短区間を尺取りで求め、詰めた後の位置への遷移を関数グラフにする](abc258_e.cpp)（[ABC258 E](https://atcoder.jp/contests/abc258/tasks/abc258_e)）
- [橋だけを Union-Find で結び、2頂点間の単純パスが一意かを判定する](abc266_f.cpp)（[ABC266 F](https://atcoder.jp/contests/abc266/tasks/abc266_f)）
- [置換を関数グラフの閉路に分け、回転回数の合同条件を素数冪で管理して辞書順最小化する](abc371_g.cpp)（[ABC371 G](https://atcoder.jp/contests/abc371/tasks/abc371_g)）
- [木の親から子へ Binary Trie の版を分岐し、葉で経路の中央値を求めて minimax を計算する](abc218_g.cpp)（[ABC218 G](https://atcoder.jp/contests/abc218/tasks/abc218_g)）
- [連結成分ごとの奇数次数の頂点数を多項式で表し、全成分の総積で辺の選び方を数える](arc115_d.cpp)（[ARC115 D](https://atcoder.jp/contests/arc115/tasks/arc115_d)）
- [木の経路を区間に分解して通過回数を集計し、部分和 DP で辺の赤青の塗り方を数える](abc222_e.cpp)（[ABC222 E](https://atcoder.jp/contests/abc222/tasks/abc222_e)）
- [2本の木の偏心度を求め、重み付き絶対距離和に変換して結んだ木の直径の総和を求める](abc401_f.cpp)（[ABC401 F](https://atcoder.jp/contests/abc401/tasks/abc401_f)）
- [連結成分の文字多重集合の並べ方を掛け、交換回数の偶奇を考慮する](abc470_f.cpp)（[ABC470 F](https://atcoder.jp/contests/abc470/tasks/abc470_f)）
- [グラフの閉路 XOR を基底にし、正規化した頂点間 XOR がしきい値以下になる組を数える](abc451_g.cpp)（[ABC451 G](https://atcoder.jp/contests/abc451/tasks/abc451_g)）
- [頂点番号の小さい順に必要な木のパスを伸ばし、mex が下限以上になる組の数を足す](abc438_f.cpp)（[ABC438 F](https://atcoder.jp/contests/abc438/tasks/abc438_f)）
- [バケツの移動と途中で加わる水量をダブリングで集約する](abc438_e.cpp)（[ABC438 E](https://atcoder.jp/contests/abc438/tasks/abc438_e)）
- [高さの負値からカルテジアン木を作り、猫が移動できる距離の最大値を木 DP で求める](abc435_f.cpp)（[ABC435 F](https://atcoder.jp/contests/abc435/tasks/abc435_f)）
- [木 DP で次数条件を満たす枝を伸ばし、ムカデ形の最大サイズを求める](abc447_f.cpp)（[ABC447 F](https://atcoder.jp/contests/abc447/tasks/abc447_f)）
- [辺を追加するたびに新しく到達した頂点だけを処理する](abc446_f.cpp)（[ABC446 F](https://atcoder.jp/contests/abc446/tasks/abc446_f)）
- [余りの状態の逆向きグラフで多始点 BFS を行い、禁止状態に到達する初期値を除く](abc446_e.cpp)（[ABC446 E](https://atcoder.jp/contests/abc446/tasks/abc446_e)）
- [min-plus 行列を累乗し、ちょうど K 歩で出発点に戻る最小コストを求める](abc445_f.cpp)（[ABC445 F](https://atcoder.jp/contests/abc445/tasks/abc445_f)）
- [距離行列から木の候補を復元し、全頂点からの距離が一致するか確かめる](abc451_e.cpp)（[ABC451 E](https://atcoder.jp/contests/abc451/tasks/abc451_e)）
- [都市と曜日を組にして状態を作り、休日を続けられる有向閉路を探す](abc456_e.cpp)（[ABC456 E](https://atcoder.jp/contests/abc456/tasks/abc456_e)）
- [辺を追加するたびに二部性と各連結成分の色の個数を管理する](abc451_f.cpp)（[ABC451 F](https://atcoder.jp/contests/abc451/tasks/abc451_f)）
- [葉から部分木の残数を集め、巨大な候補数から少数を選ぶ組合せを掛ける](abc459_e.cpp)（[ABC459 E](https://atcoder.jp/contests/abc459/tasks/abc459_e)）
- [FunctionalGraph のジャンプで N 歩後の部屋を求め、同室になる組を数える](abc488_d.cpp)（[ABC488 D](https://atcoder.jp/contests/abc488/tasks/abc488_d)）
- [木を葉から処理し、子に任せるより安くなる辺をまとめて塗る木 DP](abc487_f.cpp)（[ABC487 F](https://atcoder.jp/contests/abc487/tasks/abc487_f)）
- [重みごとの処理前後を分け、重みが狭義増加する歩道を DAG の最長路にする](abc486_e.cpp)（[ABC486 E](https://atcoder.jp/contests/abc486/tasks/abc486_e)）
- [BFS で全頂点への到達を確かめ、入出次数の余りを最小費用流で埋めて再通過を減らす](abc486_g.cpp)（[ABC486 G](https://atcoder.jp/contests/abc486/tasks/abc486_g)）
- [異色の道路へ進む遷移を圧縮し、0-1 BFS で通る道路の最小本数を求める](abc485_e.cpp)（[ABC485 E](https://atcoder.jp/contests/abc485/tasks/abc485_e)）
- [木の中心から枝を分け、同じ色で距離が直径に等しい頂点の組を数える](abc482_e.cpp)（[ABC482 E](https://atcoder.jp/contests/abc482/tasks/abc482_e)）
- [辺数最小の経路に絞り、辺ラベル列が辞書順最小の経路を復元する](abc481_f.cpp)（[ABC481 F](https://atcoder.jp/contests/abc481/tasks/abc481_f)）
- [木の走査順を逆にたどって部分木サイズを数え、順方向に加算を伝える](abc479_e.cpp)（[ABC479 E](https://atcoder.jp/contests/abc479/tasks/abc479_e)）
- [不等式を有向辺にし、強連結成分とその順序で条件を満たす値を作る](abc478_e.cpp)（[ABC478 E](https://atcoder.jp/contests/abc478/tasks/abc478_e)）
- [木のパスを Mo 法で切り替え、指定範囲の頻度をもつ値の個数を数える](abc477_g.cpp)（[ABC477 G](https://atcoder.jp/contests/abc477/tasks/abc477_g)）
- [奇閉路を復元して二部グラフでない証拠を頂点列で示す](abc472_e.cpp)（[ABC472 E](https://atcoder.jp/contests/abc472/tasks/abc472_e)）
- [マスを消すと別のマスも消える依存関係を辺にし、最小カットで最適な選択を求める](abc472_g.cpp)（[ABC472 G](https://atcoder.jp/contests/abc472/tasks/abc472_g)）
- [黒い頂点を切り替えるたび、選択中の頂点集合の直径を求める](abc460_f.cpp)（[ABC460 F](https://atcoder.jp/contests/abc460/tasks/abc460_f)）
- [同時にコマを置けないマスを二部グラフにし、最大独立集合から配置を復元する](abc445_g.cpp)（[ABC445 G](https://atcoder.jp/contests/abc445/tasks/abc445_g)）
- [最初に習得できるスキルをすべて始点にし、多始点 BFS で習得可能なスキルを数える](abc424_c.cpp)（[ABC424 C](https://atcoder.jp/contests/abc424/tasks/abc424_c)）
- [固定端点に問い合わせの片端を足し、もう片端を結ぶ費用を全頂点分まとめて求める](abc395_g.cpp)（[ABC395 G](https://atcoder.jp/contests/abc395/tasks/abc395_g)）
- [空港を共通のハブにつなぎ、道路や空港の追加後に全都市間の最短距離を更新する](abc416_e.cpp)（[ABC416 E](https://atcoder.jp/contests/abc416/tasks/abc416_e)）
- [必要次数の分だけ頂点を複製し、辺数を優先する重み付きマッチングで最小費用を求める](abc412_g.cpp)（[ABC412 G](https://atcoder.jp/contests/abc412/tasks/abc412_g)）
- [次数がすべて2でも、無向グラフ全体が1つの閉路かを判定する](abc404_c.cpp)（[ABC404 C](https://atcoder.jp/contests/abc404/tasks/abc404_c)）
- [階数でビルを有効化して Union-Find でつなぎ、渡れる最高階を並列二分探索する](abc394_g.cpp)（[ABC394 G](https://atcoder.jp/contests/abc394/tasks/abc394_g)）
- [親を先に処理する制約の下で、重み付き転倒数を最小にする順序から期待値を求める](abc376_g.cpp)（[ABC376 G](https://atcoder.jp/contests/abc376/tasks/abc376_g)）
- [文字ペアのグラフを強連結成分にまとめ、到達可能な成分同士をつないで最小パス被覆を求める](abc374_g.cpp)（[ABC374 G](https://atcoder.jp/contests/abc374/tasks/abc374_g)）
- [重み付き Union-Find で差分制約をまとめ、各成分の根を0として頂点の値を復元する](abc373_d.cpp)（[ABC373 D](https://atcoder.jp/contests/abc373/tasks/abc373_d)）
- [補助木の各辺の長さを合計し、指定頂点を全て含む最小の部分木の頂点数を求める](abc368_d.cpp)（[ABC368 D](https://atcoder.jp/contests/abc368/tasks/abc368_d)）
- [配列の参照先を辺にし、各位置から K 回たどった先の値を求める](abc367_e.cpp)（[ABC367 E](https://atcoder.jp/contests/abc367/tasks/abc367_e)）
- [移動先の頂点コストを辺に足し、Dijkstra で最小コストを求める](abc362_d.cpp)（[ABC362 D](https://atcoder.jp/contests/abc362/tasks/abc362_d)）
- [全辺を往復する距離から木の直径を引き、全ての街を訪れる最短距離を求める](abc361_e.cpp)（[ABC361 E](https://atcoder.jp/contests/abc361/tasks/abc361_e)）
- [同じ値の頂点を補助木にまとめ、各辺を通るペアの数から距離和を求める](abc359_g.cpp)（[ABC359 G](https://atcoder.jp/contests/abc359/tasks/abc359_g)）
- [各頂点から到達できる頂点数を、閉路までの距離と閉路長に分ける](abc357_e.cpp)（[ABC357 E](https://atcoder.jp/contests/abc357/tasks/abc357_e)）
- [部分文字列関係を DAG にし、互いに到達できない文字列の重みの総和を最大にする](abc354_g.cpp)（[ABC354 G](https://atcoder.jp/contests/abc354/tasks/abc354_g)）
- [同じ重みのクリークを星形に置き換え、最小全域木の重みを求める](abc352_e.cpp)（[ABC352 E](https://atcoder.jp/contests/abc352/tasks/abc352_e)）
- [子の値の積を集約し、重い子から親への遷移を一次関数として合成する](abc351_g.cpp)（[ABC351 G](https://atcoder.jp/contests/abc351/tasks/abc351_g)）
- [連結成分ごとに全員が友達になるまでに追加できる友達関係の数を求める](abc350_d.cpp)（[ABC350 D](https://atcoder.jp/contests/abc350/tasks/abc350_d)）
- [動的に辺が増える森を Link-Cut Tree で管理し、長さ2の経路の真ん中の頂点を求める](abc350_g.cpp)（[ABC350 G](https://atcoder.jp/contests/abc350/tasks/abc350_g)）
- [全方位木 DP で各頂点からの重み付き距離和を求め、その最小値を出力する](abc348_e.cpp)（[ABC348 E](https://atcoder.jp/contests/abc348/tasks/abc348_e)）
- [既存の主要都市に候補都市を1つ足す費用を、シュタイナー木の DP 1回で列挙する](abc364_g.cpp)（[ABC364 G](https://atcoder.jp/contests/abc364/tasks/abc364_g)）
- [固定値のある盤面を、隣り合う値の差の二乗和が最小になるように埋める](abc347_g.cpp)（[ABC347 G](https://atcoder.jp/contests/abc347/tasks/abc347_g)）
- [色ごとに補助木を作り、葉が同じ色になる部分木の数をDPで求める](abc340_g.cpp)（[ABC340 G](https://atcoder.jp/contests/abc340/tasks/abc340_g)）
- [各ステージの二通りの行動を有向辺にし、Dijkstra で最短時間を求める](abc340_d.cpp)（[ABC340 D](https://atcoder.jp/contests/abc340/tasks/abc340_d)）
- [部分木内の小さい頂点番号を数え、根を移したときの転倒数の増減をまとめる](abc337_g.cpp)（[ABC337 G](https://atcoder.jp/contests/abc337/tasks/abc337_g)）
- [盤面をブロックカット森に変換し、各マスを取り除いたあとの連結成分数を求める](abc334_g.cpp)（[ABC334 G](https://atcoder.jp/contests/abc334/tasks/abc334_g)）
- [色と箱の番号の積で容量が決まる最大流を、全ての辺を作らずに求める](abc332_g.cpp)（[ABC332 G](https://atcoder.jp/contests/abc332/tasks/abc332_g)）
- [異なる値を割り当てたい位置同士を結び、二部彩色で0と1を割り当てられるか判定する](abc327_d.cpp)（[ABC327 D](https://atcoder.jp/contests/abc327/tasks/abc327_d)）
- [実績と必要なスキルを依存関係にし、報酬から習得費用を引いた利益を最大化する](abc326_g.cpp)（[ABC326 G](https://atcoder.jp/contests/abc326/tasks/abc326_g)）
- [補グラフを作らずに BFS で距離を求め、各層の経路数から通れない辺の寄与を引く](abc319_g.cpp)（[ABC319 G](https://atcoder.jp/contests/abc319/tasks/abc319_g)）
- [同じ頂点を2回使わずに選べる辺の重みの総和を、一般グラフの最大重みマッチングで求める](abc318_d.cpp)（[ABC318 D](https://atcoder.jp/contests/abc318/tasks/abc318_d)）
- [各マスを行と値の組として辺彩色し、色を移動先の列に使う](abc317_g.cpp)（[ABC317 G](https://atcoder.jp/contests/abc317/tasks/abc317_g)）
- [併合のたびに親を作り、勝率を木の根から葉へ足して期待勝利数を求める](abc314_f.cpp)（[ABC314 F](https://atcoder.jp/contests/abc314/tasks/abc314_f)）
- [各頂点から出る辺を登録し、有向閉路を1つ頂点列として復元する](abc311_c.cpp)（[ABC311 C](https://atcoder.jp/contests/abc311/tasks/abc311_c)）
- [関数グラフでボールを渡し、全時刻・全到着先の個数をまとめて集計する](abc310_g.cpp)（[ABC310 G](https://atcoder.jp/contests/abc310/tasks/abc310_g)）
- [強連結成分の周期から、10の累乗の長さで出発点に戻れるかを判定する](abc306_g.cpp)（[ABC306 G](https://atcoder.jp/contests/abc306/tasks/abc306_g)）
- [HLD とセグメント木で辺の重みを更新し、経路和を求める](abc294_g.cpp)（[ABC294 G](https://atcoder.jp/contests/abc294/tasks/abc294_g)）
- [何度でも通れる辺を縮約し、指定された辺を一度ずつ通る道を判定する](abc286_g.cpp)（[ABC286 G](https://atcoder.jp/contests/abc286/tasks/abc286_g)）
- [名前変更を依存グラフにし、トポロジカルソートで循環がないか調べる](abc285_d.cpp)（[ABC285 D](https://atcoder.jp/contests/abc285/tasks/abc285_d)）
- [筒の上下関係を `DirectedGraph::add_edge` で登録し、色を取り除ける順序があるか判定する](abc216_d.cpp)（[ABC216 D](https://atcoder.jp/contests/abc216/tasks/abc216_d)）
- [木の直径の両端を候補にして、頂点から距離 k にある点を復元する](abc267_f.cpp)（[ABC267 F](https://atcoder.jp/contests/abc267/tasks/abc267_f)）
- [無向グラフの三角形を1回ずつ列挙し、3組の辺が全て存在する頂点の組を数える](abc262_b.cpp)（[ABC262 B](https://atcoder.jp/contests/abc262/tasks/abc262_b)）
- [強連結成分から閉路を見つけ、各閉路につき最小のコストを払う](abc256_e.cpp)（[ABC256 E](https://atcoder.jp/contests/abc256/tasks/abc256_e)）
- [自分とは異なる国籍の人気者からの最短距離を、分類付き多始点ダイクストラで求める](abc245_g.cpp)（[ABC245 G](https://atcoder.jp/contests/abc245/tasks/abc245_g)）
- [ボールを頂点、ひもを辺とみなし、2つのおもちゃが同型か判定する](abc232_c.cpp)（[ABC232 C](https://atcoder.jp/contests/abc232/tasks/abc232_c)）
- [出現順の条件を有向辺にし、辞書順最小のトポロジカル順を求める](abc223_d.cpp)（[ABC223 D](https://atcoder.jp/contests/abc223/tasks/abc223_d)）
- [辺を軽い順に併合し、木のパス上の最大辺が各頂点対に何回現れるかを数える](abc214_d.cpp)（[ABC214 D](https://atcoder.jp/contests/abc214/tasks/abc214_d)）
- [行・駒・列をそれぞれ1回まで使う配置を、頂点分割と最大流で求める](abc205_f.cpp)（[ABC205 F](https://atcoder.jp/contests/abc205/tasks/abc205_f)）
- [出発を遅らせるほど所要時間が変わる辺で、待機も含めた最短到着時刻を求める](abc204_e.cpp)（[ABC204 E](https://atcoder.jp/contests/abc204/tasks/abc204_e)）
- [列車の次の出発時刻を計算し、乗り継ぎにかかる最短時間を求める](abc192_e.cpp)（[ABC192 E](https://atcoder.jp/contests/abc192/tasks/abc192_e)）
- [子ごとの順序を組合せで混ぜ、全方位木 DP で全頂点を根とする場合の数を求める](abc160_f.cpp)（[ABC160 F](https://atcoder.jp/contests/abc160/tasks/abc160_f)）
- [ゴールに影響する負閉路を Bellman-Ford で調べ、コインの利益に上限があるか判定する](abc137_e.cpp)（[ABC137 E](https://atcoder.jp/contests/abc137/tasks/abc137_e)）
- [無向グラフの橋を列挙し、1 本取り除くと連結でなくなる辺を数える](abc075_c.cpp)（[ABC075 C](https://atcoder.jp/contests/abc075/tasks/abc075_c)）
- [各区間の中の点同士を結ぶ辺をまとめて追加し、Dijkstra で最短路を求める](nikkei2019_2_qual_d.cpp)（[日経2019-2 予選 D](https://atcoder.jp/contests/nikkei2019-2-qual/tasks/nikkei2019_2_qual_d)）
- [有向グラフの到達判定を64ビット単位でまとめて処理する](typical90_059.cpp)（[典型90 059](https://atcoder.jp/contests/typical90/tasks/typical90_bg)）

<a name="examples-grids"></a>

### グリッド

- [1 マスずつ移動する迷路の最短手数を求める](abc007_c.cpp)（[ABC007 C](https://atcoder.jp/contests/abc007/tasks/abc007_3)）
- [1 手で最大 K マスの直進を許す迷路の最短手数を求める](abc170_f.cpp)（[ABC170 F](https://atcoder.jp/contests/abc170/tasks/abc170_f)）
- [斜め方向への直進だけを許すビショップの最短手数を求める](abc246_e.cpp)（[ABC246 E](https://atcoder.jp/contests/abc246/tasks/abc246_e)）
- [白黒を市松模様で反転し、異色辺の最大化を隣接ラベルの不一致費用の最小化に変える](abc193_f.cpp)（[ABC193 F](https://atcoder.jp/contests/abc193/tasks/abc193_f)）
- [小長方形の和を二次元累積和で得て、スライド窓の最大値を縦横に計算してゲームの最適値を求める](abc228_f.cpp)（[ABC228 F](https://atcoder.jp/contests/abc228/tasks/abc228_f)）
- [横と縦の連続空き区間に番号を振り、各マスを二部グラフの辺として最小頂点被覆を求める](abc274_g.cpp)（[ABC274 G](https://atcoder.jp/contests/abc274/tasks/abc274_g)）
- [上下端を固定し、Cartesian 木で最小値を保てる最大幅を求め、二次元累積和で矩形を評価する](abc311_g.cpp)（[ABC311 G](https://atcoder.jp/contests/abc311/tasks/abc311_g)）
- [斜めも含む近傍の壁を幾何の点対列挙で結び、左上から右下への経路を遮るか判定する](abc413_g.cpp)（[ABC413 G](https://atcoder.jp/contests/abc413/tasks/abc413_g)）
- [上下端を固定し、二次元累積和と単調境界から和が K の長方形を数える](abc461_d.cpp)（[ABC461 D](https://atcoder.jp/contests/abc461/tasks/abc461_d)）
- [鏡を変えるかどうかを 0 / 1 の辺にし、反射経路の最少変更回数を求める](abc431_e.cpp)（[ABC431 E](https://atcoder.jp/contests/abc431/tasks/abc431_e)）
- [盤面の各列を min-plus 行列にし、マスを切り替えるたびに最短距離を求める](abc429_f.cpp)（[ABC429 F](https://atcoder.jp/contests/abc429/tasks/abc429_f)）
- [6 桁の ID を 6 次元座標に見立て、各桁の範囲を満たす個数を数える](abc465_f.cpp)（[ABC465 F](https://atcoder.jp/contests/abc465/tasks/abc465_f)）
- [二次元いもす法と矩形和を組み合わせ、雲を1つ取り除いたときに晴れるマスを数える](abc434_d.cpp)（[ABC434 D](https://atcoder.jp/contests/abc434/tasks/abc434_d)）
- [黒マスの上下左右を列挙し、隣り合う黒マスが2個または4個か判定する](abc422_b.cpp)（[ABC422 B](https://atcoder.jp/contests/abc422/tasks/abc422_b)）
- [全非常口から多始点 BFS を行い、各マスの矢印を距離が1小さい隣へ向ける](abc405_d.cpp)（[ABC405 D](https://atcoder.jp/contests/abc405/tasks/abc405_d)）
- [盤面を右に90度ずつ回し、回した回数と塗り替えるマス数の和を最小化する](abc404_b.cpp)（[ABC404 B](https://atcoder.jp/contests/abc404/tasks/abc404_b)）
- [盤面から正方形を切り出し、見本と一致する左上の座標を求める](abc391_b.cpp)（[ABC391 B](https://atcoder.jp/contests/abc391/tasks/abc391_b)）
- [黒マスを囲む最小長方形を切り出し、内側に白マスがないか調べる](abc390_c.cpp)（[ABC390 C](https://atcoder.jp/contests/abc390/tasks/abc390_c)）
- [移動文字を上下左右の差分に変換し、訪れた家を重複なく数える](abc385_b.cpp)（[ABC385 B](https://atcoder.jp/contests/abc385/tasks/abc385_b)）
- [格子のすべての加湿器を始点に BFS し、距離 D 以下のマスを数える](abc383_c.cpp)（[ABC383 C](https://atcoder.jp/contests/abc383/tasks/abc383_c)）
- [行・列ごとに消えた壁を `IntervalSet` で管理](abc370_d.cpp)（[ABC370 D](https://atcoder.jp/contests/abc370/tasks/abc370_d)）
- [石のある行と空いた行を帯にまとめ、盤面の外側につながらないマスを数える](abc361_g.cpp)（[ABC361 G](https://atcoder.jp/contests/abc361/tasks/abc361_g)）
- [単位マスの黒い面積を重みにして、負座標を含む壁紙の矩形和を求める](abc354_d.cpp)（[ABC354 D](https://atcoder.jp/contests/abc354/tasks/abc354_d)）
- [自由に動ける連結成分と、磁石に隣り合う終点を分けて数える](abc351_d.cpp)（[ABC351 D](https://atcoder.jp/contests/abc351/tasks/abc351_d)）
- [格子 BFS で各薬から届く場所を探し、薬同士の有向グラフに直して到達可能性を判定する](abc348_d.cpp)（[ABC348 D](https://atcoder.jp/contests/abc348/tasks/abc348_d)）
- [使う長方形の集合を選び、回転を許して盤面をちょうど敷き詰められるか判定する](abc345_d.cpp)（[ABC345 D](https://atcoder.jp/contests/abc345/tasks/abc345_d)）
- [隣接する緑の連結成分を重複なく数え、赤いマスを1つ緑にした後の連結成分数の期待値を求める](abc334_e.cpp)（[ABC334 E](https://atcoder.jp/contests/abc334/tasks/abc334_e)）
- [周期的な盤面の矩形を、1 周期だけの二次元累積和で数える](abc331_d.cpp)（[ABC331 D](https://atcoder.jp/contests/abc331/tasks/abc331_d)）
- [斜めを含む8近傍でつながるセンサのグループ数を求める](abc325_c.cpp)（[ABC325 C](https://atcoder.jp/contests/abc325/tasks/abc325_c)）
- [各ピースを回転・移動して盤面を埋められるか判定する。裏返しは許さない](abc322_d.cpp)（[ABC322 D](https://atcoder.jp/contests/abc322/tasks/abc322_d)）
- [人の視線が届くマスを通行禁止にし、格子 BFS でゴールまでの最短距離を求める](abc317_e.cpp)（[ABC317 E](https://atcoder.jp/contests/abc317/tasks/abc317_e)）
- [長方形の行列を転置し、行と列を入れ替えて出力する](abc237_b.cpp)（[ABC237 B](https://atcoder.jp/contests/abc237/tasks/abc237_b)）
- [外側の余白を取り除き、90度ずつ回転して2つの図形が一致するか調べる](abc218_c.cpp)（[ABC218 C](https://atcoder.jp/contests/abc218/tasks/abc218_c)）
- [しきい値より大きいマスを二次元累積和で数え、正方形の中央値の最小値を二分探索する](abc203_d.cpp)（[ABC203 D](https://atcoder.jp/contests/abc203/tasks/abc203_d)）
- [移動先のコストを指定する格子 Dijkstra で、制限時間に間に合う最大の壁コストを二分探索する](abc020_c.cpp)（[ABC020 C](https://atcoder.jp/contests/abc020/tasks/abc020_c)）

<a name="examples-sequences"></a>

### 列・DP

- [前の列で上・下・どちらにも置かない3状態で隣接を避ける](abc490_c.cpp)（[ABC490 C](https://atcoder.jp/contests/abc490/tasks/abc490_c)）
- [今まで選んだ個数の偶奇だけを保持して次の得点を決める](abc369_d.cpp)（[ABC369 D](https://atcoder.jp/contests/abc369/tasks/abc369_d)）
- [選択数と余りで状態をまとめ、最大の総和を求める](abc281_d.cpp)（[ABC281 D](https://atcoder.jp/contests/abc281/tasks/abc281_d)）
- [各パラメータを上限で丸めて基数表現の多次元DPにする](abc322_e.cpp)（[ABC322 E](https://atcoder.jp/contests/abc322/tasks/abc322_e)）
- [部分和DPに直前の要素の削除状態を加え、削除区間数を最小化する](abc275_f.cpp)（[ABC275 F](https://atcoder.jp/contests/abc275/tasks/abc275_f)）
- [移動長の区間への遷移を差分で一括加算する](abc179_d.cpp)（[ABC179 D](https://atcoder.jp/contests/abc179/tasks/abc179_d)）
- [許容される直前の値の総和を全体から禁止区間を引いて求める](abc253_e.cpp)（[ABC253 E](https://atcoder.jp/contests/abc253/tasks/abc253_e)）
- [分割DPで最後の区間の最大・最小の寄与を単調スタックと累積和でまとめる](abc234_g.cpp)（[ABC234 G](https://atcoder.jp/contests/abc234/tasks/abc234_g)）
- [最後の合体位置で区間を分割して最小コストを求める](dp_n.cpp)（[EDPC N](https://atcoder.jp/contests/dp/tasks/dp_n)）
- [先頭の相手を固定した区間DPに、操作順を混ぜる組合せを掛ける](abc217_f.cpp)（[ABC217 F](https://atcoder.jp/contests/abc217/tasks/abc217_f)）
- [区間の最初の同値要素に種類数の寄与を担当させる](abc371_e.cpp)（[ABC371 E](https://atcoder.jp/contests/abc371/tasks/abc371_e)）
- [値の連続塊の先頭を担当する位置を前後の値から数える](abc390_f.cpp)（[ABC390 F](https://atcoder.jp/contests/abc390/tasks/abc390_f)）
- [右端を固定し禁止区間を含まない左端の境界を追う](abc377_d.cpp)（[ABC377 D](https://atcoder.jp/contests/abc377/tasks/abc377_d)）
- [区間剰余和を差の総和と転倒数に分ける](abc378_e.cpp)（[ABC378 E](https://atcoder.jp/contests/abc378/tasks/abc378_e)）
- [最後の1の位置を状態にして区間の得点を右端で精算する](dp_w.cpp)（[EDPC W](https://atcoder.jp/contests/dp/tasks/dp_w)）
- [先頭を末尾に移すたびに変化する転倒数を、その値の大小の個数から差分更新する](abc190_f.cpp)（[ABC190 F](https://atcoder.jp/contests/abc190/tasks/abc190_f)）
- [値を周期的に増やすとき同時に境界をまたぐ位置の寄与を値別にまとめ、初期の転倒数から差分更新する](abc396_f.cpp)（[ABC396 F](https://atcoder.jp/contests/abc396/tasks/abc396_f)）
- [関数の交換順の利得差を外積にして、偏角順に並べた後は個数 DP で選ぶ](abc366_f.cpp)（[ABC366 F](https://atcoder.jp/contests/abc366/tasks/abc366_f)）
- [平均が K 以上の区間数を全区間数から累積和の転倒数を引いて求める](arc075_c.cpp)（[ARC075 E](https://atcoder.jp/contests/arc075/tasks/arc075_c)）
- [半径の二分探索と閉区間内の個数で K 番目の距離を求める](abc364_d.cpp)（[ABC364 D](https://atcoder.jp/contests/abc364/tasks/abc364_d)）
- [T シャツのまとめ買いを長さ制限つき区間減算に直し、全て 0 にする最小回数を求める](abc490_e.cpp)（[ABC490 E](https://atcoder.jp/contests/abc490/tasks/abc490_e)）
- [区間積が立方数かを素因数の指数の剰余に変え、小さい素数は累積値、大きい素数はMo法で管理する](abc238_g.cpp)（[ABC238 G](https://atcoder.jp/contests/abc238/tasks/abc238_g)）
- [座標圧縮で人の順位と左の空きマス数を分け、転倒数と空きマスの移動量から最小交換回数を求める](abc479_f.cpp)（[ABC479 F](https://atcoder.jp/contests/abc479/tasks/abc479_f)）
- [単調スタックで最大値・最小値が変わる区間を求め、遅延セグ木で分割 DP の候補を更新する](abc480_g.cpp)（[ABC480 G](https://atcoder.jp/contests/abc480/tasks/abc480_g)）
- [円に収まる正方形の各列の個数を足し、90 度回転の対称性で全体に戻す](abc389_d.cpp)（[ABC389 D](https://atcoder.jp/contests/abc389/tasks/abc389_d)）
- [整列した主菜・副菜の価格に上限がかかる境界で分け、定食の総額を求める](abc321_d.cpp)（[ABC321 D](https://atcoder.jp/contests/abc321/tasks/abc321_d)）
- [二変数関数がしきい値以上になる各行の最初の値を比べる](abc246_d.cpp)（[ABC246 D](https://atcoder.jp/contests/abc246/tasks/abc246_d)）

- [平面上の点を縦の帯ごとに蛇行して、移動距離を抑えた巡回順を作る](abc448_f.cpp)（[ABC448 F](https://atcoder.jp/contests/abc448/tasks/abc448_f)）
- [目標個数との差を相殺し、最少のやり取りを復元する](abc432_f.cpp)（[ABC432 F](https://atcoder.jp/contests/abc432/tasks/abc432_f)）
- [品物を必ず選ぶ場合と外す場合の最大価値を比べ、最適解での採否を分類する](abc441_f.cpp)（[ABC441 F](https://atcoder.jp/contests/abc441/tasks/abc441_f)）
- [一方を昇順・同値の中はもう一方を降順に並べ、最長増加部分列を求める](abc439_e.cpp)（[ABC439 E](https://atcoder.jp/contests/abc439/tasks/abc439_e)）
- [到達範囲を状態にした DP を、点更新・区間和・区間乗算で進める](abc450_f.cpp)（[ABC450 F](https://atcoder.jp/contests/abc450/tasks/abc450_f)）
- [休日の DP 遷移を min-plus 行列で表し、スライド窓で合成する](abc456_f.cpp)（[ABC456 F](https://atcoder.jp/contests/abc456/tasks/abc456_f)）
- [要素を右隣へ移す最少回数を、非減少列への平坦化に帰着する](abc459_f.cpp)（[ABC459 F](https://atcoder.jp/contests/abc459/tasks/abc459_f)）
- [表から裏へ変えたときの差を並べ、高々 K 個の重ならない区間の最大和を求める](abc466_e.cpp)（[ABC466 E](https://atcoder.jp/contests/abc466/tasks/abc466_e)）
- [平均がしきい値未満の区間数を累積和の転倒数で数え、答えを整数二分探索する](abc488_e.cpp)（[ABC488 E](https://atcoder.jp/contests/abc488/tasks/abc488_e)）
- [選んだ金庫の個数ごとに、閾値未満の部分集合の個数と総和を半分全列挙で求める](abc464_f.cpp)（[ABC464 F](https://atcoder.jp/contests/abc464/tasks/abc464_f)）
- [容量が20億でも、重さが1〜3に限られることを利用して個数制限付きナップサックを解く](abc442_g.cpp)（[ABC442 G](https://atcoder.jp/contests/abc442/tasks/abc442_g)）
- [単調スタックで左側の最も近い、自分より高い要素を見つける](abc433_b.cpp)（[ABC433 B](https://atcoder.jp/contests/abc433/tasks/abc433_b)）
- [左右のナップサック DP を使い回し、区間ごとの容量に対する最大価値を一括で求める](abc426_g.cpp)（[ABC426 G](https://atcoder.jp/contests/abc426/tasks/abc426_g)）
- [等しい値の最短の添字差から、重複を含む最短区間の長さを求める](abc395_c.cpp)（[ABC395 C](https://atcoder.jp/contests/abc395/tasks/abc395_c)）
- [先頭の数字を桁 DP の状態に持ち、それ以降の桁がすべて小さい整数を数える](abc387_c.cpp)（[ABC387 C](https://atcoder.jp/contests/abc387/tasks/abc387_c)）
- [バーの始点間に必要な間隔を空け、選ぶバーの個数ごとの最大被覆和を求める](abc383_g.cpp)（[ABC383 G](https://atcoder.jp/contests/abc383/tasks/abc383_g)）
- [開始位置の偶奇ごとに同値ペアを1要素とみなし、異なる値が続く最長区間を尺取りで求める](abc381_d.cpp)（[ABC381 D](https://atcoder.jp/contests/abc381/tasks/abc381_d)）
- [部署の部分集合ごとの人数を全列挙し、2組のうち多い方の人数を最小化する](abc374_c.cpp)（[ABC374 C](https://atcoder.jp/contests/abc374/tasks/abc374_c)）
- [コインを行順に並べ、列の最長非減少部分列を復元して最適な移動経路を作る](abc369_f.cpp)（[ABC369 F](https://atcoder.jp/contests/abc369/tasks/abc369_f)）
- [3次元累積和で、指定された直方体の中の値を合計する](abc366_d.cpp)（[ABC366 D](https://atcoder.jp/contests/abc366/tasks/abc366_d)）
- [直前の高い位置までの計算結果を使い、水槽が外にあふれる時刻を求める](abc359_e.cpp)（[ABC359 E](https://atcoder.jp/contests/abc359/tasks/abc359_e)）
- [少なくとも1つの最長増加部分列（LIS）に使える添字を列挙する](abc354_f.cpp)（[ABC354 F](https://atcoder.jp/contests/abc354/tasks/abc354_f)）
- [元の順列と逆順列を両方持ち、各値を正しい位置へ交換する](abc350_c.cpp)（[ABC350 C](https://atcoder.jp/contests/abc350/tasks/abc350_c)）
- [左右の選択を凸列と任意列の min-plus 畳み込みで合成し、個数別の最適値を求める](abc348_g.cpp)（[ABC348 G](https://atcoder.jp/contests/abc348/tasks/abc348_g)）
- [色別の上位2件を持つ DP で、直前と異色の候補だけを遷移に使う](abc345_e.cpp)（[ABC345 E](https://atcoder.jp/contests/abc345/tasks/abc345_e)）
- [末尾の値ごとの最大長をセグ木で管理し、隣接する値の差が D 以下の最長部分列を求める](abc339_e.cpp)（[ABC339 E](https://atcoder.jp/contests/abc339/tasks/abc339_e)）
- [逆順列を Wavelet Matrix で管理し、残す個数または値を境に列を分割する](abc324_g.cpp)（[ABC324 G](https://atcoder.jp/contests/abc324/tasks/abc324_g)）
- [追加・削除できる部分和の数え上げ](abc321_f.cpp)（[ABC321 F](https://atcoder.jp/contests/abc321/tasks/abc321_f)）
- [Slope Trick で区間の端をまたぐ移動量を最小化し、値を均等にする](abc307_g.cpp)（[ABC307 G](https://atcoder.jp/contests/abc307/tasks/abc307_g)）
- [行ごとに整列し、行をまたぐ転倒数として順位和の増分をまとめて数える](abc306_f.cpp)（[ABC306 F](https://atcoder.jp/contests/abc306/tasks/abc306_f)）
- [ランレングス圧縮した2列を展開せず、値が等しい区間の長さを足す](abc294_e.cpp)（[ABC294 E](https://atcoder.jp/contests/abc294/tasks/abc294_e)）
- [各値の出現回数 c に対する cC3 の和を `range_frequency_sum` で求める](abc293_g.cpp)（[ABC293 G](https://atcoder.jp/contests/abc293/tasks/abc293_g)）
- [全交換後の逆順列から、交換を1回省略した場合の球の最終位置を求める](abc279_e.cpp)（[ABC279 E](https://atcoder.jp/contests/abc279/tasks/abc279_e)）
- [各カードの小さい面を基準にし、差分の部分和から表裏の選び方を復元する](abc271_d.cpp)（[ABC271 D](https://atcoder.jp/contests/abc271/tasks/abc271_d)）
- [各文字を目標の位置に置き換え、転倒数で最小の隣接交換回数を求める](abc264_d.cpp)（[ABC264 D](https://atcoder.jp/contests/abc264/tasks/abc264_d)）
- [値に添字を足し、重複のある二つの列を一致させる最小の隣接交換回数を求める](arc120_c.cpp)（[ARC120 C](https://atcoder.jp/contests/arc120/tasks/arc120_c)）
- [左端を L、右端を R に置き換えたときの最小和を、空区間を許す接頭辞 DP で求める](abc263_d.cpp)（[ABC263 D](https://atcoder.jp/contests/abc263/tasks/abc263_d)）
- [重なる区間や端点が接する区間をまとめ、和集合を最小個数の半開区間で表す](abc256_d.cpp)（[ABC256 D](https://atcoder.jp/contests/abc256/tasks/abc256_d)）
- [アメの個数の余りを状態にして、重み付きダブリングで K 回分の増加量を合計する](abc241_e.cpp)（[ABC241 E](https://atcoder.jp/contests/abc241/tasks/abc241_e)）
- [負の数や0を含む列で、和がちょうど K の空でない連続部分列を数える](abc233_d.cpp)（[ABC233 D](https://atcoder.jp/contests/abc233/tasks/abc233_d)）
- [2人の評価を座標にし、どちらも相手を羨まないプレゼントの組を矩形和で数える](abc231_f.cpp)（[ABC231 F](https://atcoder.jp/contests/abc231/tasks/abc231_f)）
- [円環を2本のテープで一周覆う組を数える（残り区間の包含を矩形和に帰着）](abc489_e.cpp)（[ABC489 E](https://atcoder.jp/contests/abc489/tasks/abc489_e)）
- [行と列を別々に座標圧縮し、空の行・列を削除したあとの位置を求める](abc213_c.cpp)（[ABC213 C](https://atcoder.jp/contests/abc213/tasks/abc213_c)）
- [番号順にお菓子を均等に分配し、各人の個数を入力順に戻す](abc208_c.cpp)（[ABC208 C](https://atcoder.jp/contests/abc208/tasks/abc208_c)）
- [部分和をビット集合で求め、2台のオーブンの調理時間をなるべく均等に分ける](abc204_d.cpp)（[ABC204 D](https://atcoder.jp/contests/abc204/tasks/abc204_d)）
- [長さ M の各区間で mex を求め、最小値を取り出す](abc194_e.cpp)（[ABC194 E](https://atcoder.jp/contests/abc194/tasks/abc194_e)）
- [負の値も含む列から、隣接しない位置をちょうど ⌊N/2⌋ 個選んで和を最大化する](abc162_f.cpp)（[ABC162 F](https://atcoder.jp/contests/abc162/tasks/abc162_f)）
- [上限を文字列で渡し、0でない桁がちょうど K 個の整数を桁 DP で数える](abc154_e.cpp)（[ABC154 E](https://atcoder.jp/contests/abc154/tasks/abc154_e)）
- [正整数列で、和が K 以上の連続部分列を尺取り法で数える](abc130_d.cpp)（[ABC130 D](https://atcoder.jp/contests/abc130/tasks/abc130_d)）
- [品物数・重さ・価値の上限に応じて、半分全列挙と2種類のナップサックDPを使い分ける](abc032_d.cpp)（[ABC032 D](https://atcoder.jp/contests/abc032/tasks/abc032_d)）

<a name="examples-math"></a>

### 数学

- [一次分数の床値について隣接差が1以上の範囲と1未満の範囲を分け、全種類数を求める](abc491_f.cpp)（[ABC491 F](https://atcoder.jp/contests/abc491/tasks/abc491_f)）
- [必要数字の集合を状態にして、桁DPで値の個数と総和を同時に求める](abc235_f.cpp)（[ABC235 F](https://atcoder.jp/contests/abc235/tasks/abc235_f)）
- [レア枚数の確率分布をDPで求め、自己ループを移項して期待値を計算する](abc382_e.cpp)（[ABC382 E](https://atcoder.jp/contests/abc382/tasks/abc382_e)）
- [各ルーレットの0点自己ループを除いた期待費用を比較する](abc314_e.cpp)（[ABC314 E](https://atcoder.jp/contests/abc314/tasks/abc314_e)）
- [面積の四重和を横幅と縦幅の総和の積に分解する](arc071_b.cpp)（[ABC058 D](https://atcoder.jp/contests/abc058/tasks/arc071_b)）
- [商が一定の値域を頻度の累積和で集計する](abc356_e.cpp)（[ABC356 E](https://atcoder.jp/contests/abc356/tasks/abc356_e)）
- [添字と順列値の共通約数を別々に数え、二次元表を持たず同時に GCD が 1 より大きい組を集計する](abc230_g.cpp)（[ABC230 G](https://atcoder.jp/contests/abc230/tasks/abc230_g)）
- [GCD を約数ごとに分け、倍数の頂点だけ残した森の辺の寄与を合計する](abc248_g.cpp)（[ABC248 G](https://atcoder.jp/contests/abc248/tasks/abc248_g)）
- [素数ごとの階乗の指数から約数の個数を求める](abc052_c.cpp)（[ABC052 C](https://atcoder.jp/contests/abc052/tasks/arc067_a)）
- [二重階乗の末尾ゼロを階乗中の 5 の指数から求める](abc148_e.cpp)（[ABC148 E](https://atcoder.jp/contests/abc148/tasks/abc148_e)）
- [上限を超えずに LCM を計算する](typical90_038.cpp)（[典型90 038](https://atcoder.jp/contests/typical90/tasks/typical90_al)）
- [2 の指数を揃え、半分にした数の LCM を上限まで累積する](abc150_d.cpp)（[ABC150 D](https://atcoder.jp/contests/abc150/tasks/abc150_d)）
- [約数ごとに入力中の倍数の GCD を疎な辞書で集計する](abc191_f.cpp)（[ABC191 F](https://atcoder.jp/contests/abc191/tasks/abc191_f)）
- [GCD 別の積の和を畳み込みで求め、LCM の総和に変換する](agc038_c.cpp)（[AGC038 C](https://atcoder.jp/contests/agc038/tasks/agc038_c)）
- [残る素数の個数で範囲を保証し、倍数を削除して k 番目を Fenwick 木で求める](arc197_c.cpp)（[ARC197 C](https://atcoder.jp/contests/arc197/tasks/arc197_c)）
- [障害物のない盤面で右・下への経路数を二項係数で求める](abc034_c.cpp)（[ABC034 C](https://atcoder.jp/contests/abc034/tasks/abc034_c)）
- [疎な壁を最初に踏む経路数を引いて単調経路数を求める](dp_y.cpp)（[EDPC Y](https://atcoder.jp/contests/dp/tasks/dp_y)）
- [N 個の GCD の総和を倍数方向の Möbius 反転で求める](abc162_e.cpp)（[ABC162 E](https://atcoder.jp/contests/abc162/tasks/abc162_e)）
- [山の個数ごとの XOR 畳み込みを変換後の等比和にまとめ、XOR が非零の選び方を数える](abc212_h.cpp)（[ABC212 H](https://atcoder.jp/contests/abc212/tasks/abc212_h)）
- [出勤を強制される剰余類を数え、約数ごとの周期を最小周期別に数え直す](abc304_f.cpp)（[ABC304 F](https://atcoder.jp/contests/abc304/tasks/abc304_f)）
- [回転で同じ値になる面の閉路を重み付きの変数にし、固定される整数の配置数を遠い係数から求める](abc198_f.cpp)（[ABC198 F](https://atcoder.jp/contests/abc198/tasks/abc198_f)）
- [全種類のカードが揃うまでの期待回数を包除し、ラベル集合の総枚数ごとの係数と逆数で求める](abc331_g.cpp)（[ABC331 G](https://atcoder.jp/contests/abc331/tasks/abc331_g)）
- [素因数分解して素数ごとに異なる添字の上位2指数を持ち、一つ除いた LCM を求める](abc445_e.cpp)（[ABC445 E](https://atcoder.jp/contests/abc445/tasks/abc445_e)）
- [巨大な整数を 10 の累乗で割った商の和を、多倍長整数の一式で求める](abc233_e.cpp)（[ABC233 E](https://atcoder.jp/contests/abc233/tasks/abc233_e)）
- [部分列の折り返し位置を固定し、ヴァンデルモンドの恒等式で組合せを数える](abc433_f.cpp)（[ABC433 F](https://atcoder.jp/contests/abc433/tasks/abc433_f)）
- [繰り返す数字を等比和でまとめ、合成数の法でも割り算せず巨大な数の余りを求める](abc448_e.cpp)（[ABC448 E](https://atcoder.jp/contests/abc448/tasks/abc448_e)）
- [すき間の選択と重複組合せで、数字の個数が指定された列を数える](abc458_e.cpp)（[ABC458 E](https://atcoder.jp/contests/abc458/tasks/abc458_e)）
- [人数の条件をいもす法で重ね、成立する各チーム人数での選び方を数える](abc453_e.cpp)（[ABC453 E](https://atcoder.jp/contests/abc453/tasks/abc453_e)）
- [使った数字の集合と 3 で割った余りを桁 DP の状態に載せる](abc465_e.cpp)（[ABC465 E](https://atcoder.jp/contests/abc465/tasks/abc465_e)）
- [Stern–Brocot 木で平方根を有理数に近似し、床関数の総和に帰着する](abc488_g.cpp)（[ABC488 G](https://atcoder.jp/contests/abc488/tasks/abc488_g)）
- [9が並ぶ整数を 10 の累乗 − 1 とみなし、乗法位数で除外する桁数を飛ばす](abc487_e.cpp)（[ABC487 E](https://atcoder.jp/contests/abc487/tasks/abc487_e)）
- [上位の人が重なる人数で場合分けし、組合せを使って条件付き期待値を合計する](abc483_g.cpp)（[ABC483 G](https://atcoder.jp/contests/abc483/tasks/abc483_g)）
- [倍数ゼータの逆変換で、目標値から各操作の回数を逆算する](abc474_f.cpp)（[ABC474 F](https://atcoder.jp/contests/abc474/tasks/abc474_f)）
- [成功・失敗の確率を一次式にし、総積の係数から指定回数で終わる確率を求める](abc473_g.cpp)（[ABC473 G](https://atcoder.jp/contests/abc473/tasks/abc473_g)）
- [色ごとの一致の組合せを多項式にし、総積から包除原理で一度も一致しない確率を求める](abc462_g.cpp)（[ABC462 G](https://atcoder.jp/contests/abc462/tasks/abc462_g)）
- [剰余と添字の大小比較を床関数2つの差に直し、調べる範囲全体を一括で数える](abc443_g.cpp)（[ABC443 G](https://atcoder.jp/contests/abc443/tasks/abc443_g)）
- [確率母関数の冪から到達前の確率を一括で求め、それぞれの勝率を計算する](abc439_g.cpp)（[ABC439 G](https://atcoder.jp/contests/abc439/tasks/abc439_g)）
- [重み1の余りを加え、巨大な目標の和を作る非負整数ベクトルの個数を数える](abc436_g.cpp)（[ABC436 G](https://atcoder.jp/contests/abc436/tasks/abc436_g)）
- [区別できるボールと区別しないボールの数え上げを、指数型・通常型の母関数で対比する](abc422_g.cpp)（[ABC422 G](https://atcoder.jp/contests/abc422/tasks/abc422_g)）
- [整数 k 乗根と区間篩で素数べきを数え、最小公倍数の種類数を求める](abc412_e.cpp)（[ABC412 E](https://atcoder.jp/contests/abc412/tasks/abc412_e)）
- [2つの剰余の積を、床関数の和・添字との積の和・二乗和に帰着する](abc402_g.cpp)（[ABC402 G](https://atcoder.jp/contests/abc402/tasks/abc402_g)）
- [素因数がちょうど2種類の整数を篩で選び、その平方から指定値以下の最大値を探す](abc400_e.cpp)（[ABC400 E](https://atcoder.jp/contests/abc400/tasks/abc400_e)）
- [倍数ゼータ変換で倍数の個数を数え、約数方向の max 集約で各要素を含む K 個の GCD を最大化する](abc393_e.cpp)（[ABC393 E](https://atcoder.jp/contests/abc393/tasks/abc393_e)）
- [集合を表す多項式を自己畳み込みし、等差数列になる三つ組の両端を数える](abc392_g.cpp)（[ABC392 G](https://atcoder.jp/contests/abc392/tasks/abc392_g)）
- [XOR 変換で部分列の集計を変換先ごとの独立な計算に分ける](abc367_g.cpp)（[ABC367 G](https://atcoder.jp/contests/abc367/tasks/abc367_g)）
- [GF(2) の解空間の基底を各ビットに割り当て、隣接頂点の XOR が0になる正整数を構成する](abc366_g.cpp)（[ABC366 G](https://atcoder.jp/contests/abc366/tasks/abc366_g)）
- [同じ完全累乗数を重複なく数え、別扱いの 1 を加える](abc361_f.cpp)（[ABC361 F](https://atcoder.jp/contests/abc361/tasks/abc361_f)）
- [黒いボールが先頭かどうかの2状態にまとめ、遷移行列の K 乗で位置の期待値を求める](abc360_e.cpp)（[ABC360 E](https://atcoder.jp/contests/abc360/tasks/abc360_e)）
- [各文字の使用回数に上限がある文字列を、逆階乗を係数にした多項式の積で数える](abc358_e.cpp)（[ABC358 E](https://atcoder.jp/contests/abc358/tasks/abc358_e)）
- [N を N 個連結した整数を等比数列の和で表し、剰余を求める](abc357_d.cpp)（[ABC357 D](https://atcoder.jp/contests/abc357/tasks/abc357_d)）
- [ビットが立つ条件を剰余の範囲に直し、マスク後のビット数の総和を求める](abc356_d.cpp)（[ABC356 D](https://atcoder.jp/contests/abc356/tasks/abc356_d)）
- [M の約数だけで、最小公倍数が各約数を割り切る部分列数を集計し、メビウス変換で LCM がちょうど M の個数を求める](abc349_f.cpp)（[ABC349 F](https://atcoder.jp/contests/abc349/tasks/abc349_f)）
- [出目分布のFPSから、各ターンで初めてゴールする確率を求める](abc345_g.cpp)（[ABC345 G](https://atcoder.jp/contests/abc345/tasks/abc345_g)）
- [初項・末項・公差を指定し、両端を含む等差数列を順に列挙する](abc340_a.cpp)（[ABC340 A](https://atcoder.jp/contests/abc340/tasks/abc340_a)）
- [面積が1の三角形の頂点を、拡張 GCD で一次不定方程式を解いて求める](abc340_f.cpp)（[ABC340 F](https://atcoder.jp/contests/abc340/tasks/abc340_f)）
- [4ビットの並びを有向辺で表し、オイラー路の数から元の列を数える](abc336_g.cpp)（[ABC336 G](https://atcoder.jp/contests/abc336/tasks/abc336_g)）
- [閉区間に入る等間隔の木を、負の商にも対応する切り上げ・切り捨てで数える](abc334_b.cpp)（[ABC334 B](https://atcoder.jp/contests/abc334/tasks/abc334_b)）
- [十進小数を分母の上限内で上下から近似し、同じ誤差なら小さい方の分数を選ぶ](abc333_g.cpp)（[ABC333 G](https://atcoder.jp/contests/abc333/tasks/abc333_g)）
- [変数を1つ固定し、残る2変数の一次不定方程式の解を長方形内で数える](abc315_g.cpp)（[ABC315 G](https://atcoder.jp/contests/abc315/tasks/abc315_g)）
- [積の係数から次の項を決める漸化式をオンライン畳み込みで計算する](abc315_h.cpp)（[ABC315 Ex](https://atcoder.jp/contests/abc315/tasks/abc315_h)）
- [巡回相互相関で位置のずらし方ごとのビット OR の総和を求める](abc291_g.cpp)（[ABC291 G](https://atcoder.jp/contests/abc291/tasks/abc291_g)）
- [辺に変数の重みを付け、行列式の係数から全域木を転倒数別に数える](abc323_g.cpp)（[ABC323 G](https://atcoder.jp/contests/abc323/tasks/abc323_g)）
- [小さな素数だけを素因数に持つ数を、2グループの積に分けて数える](abc300_g.cpp)（[ABC300 G](https://atcoder.jp/contests/abc300/tasks/abc300_g)）
- [等比数列の和を行列累乗で求め、合成数の法でも逆元なしで計算する](abc293_e.cpp)（[ABC293 E](https://atcoder.jp/contests/abc293/tasks/abc293_e)）
- [素因数分解の指数を見て、整数を p²q と表す2つの素数を求める](abc284_d.cpp)（[ABC284 D](https://atcoder.jp/contests/abc284/tasks/abc284_d)）
- [XOR 基底を使い、部分列の XOR として作れる値を小さい順に指定範囲だけ列挙する](abc283_g.cpp)（[ABC283 G](https://atcoder.jp/contests/abc283/tasks/abc283_g)）
- [素因数分解し、階乗に必要な各素数の指数がそろう最小の n を求める](abc280_d.cpp)（[ABC280 D](https://atcoder.jp/contests/abc280/tasks/abc280_d)）
- [魚が範囲に入る時刻と出る時刻を正確な分数で比較し、同時刻の境界を処理する](abc274_f.cpp)（[ABC274 F](https://atcoder.jp/contests/abc274/tasks/abc274_f)）
- [一次漸化式を等比数列に帰着し、離散対数で初めて目標に到達する回数を求める](abc270_g.cpp)（[ABC270 G](https://atcoder.jp/contests/abc270/tasks/abc270_g)）
- [整数の立方根で素数の探索範囲を絞り、p < q かつ p q³ ≤ N の組を数える](abc250_d.cpp)（[ABC250 D](https://atcoder.jp/contests/abc250/tasks/abc250_d)）
- [整数除算の商が一定の区間ごとに、商と区間の長さの積を足す](abc230_e.cpp)（[ABC230 E](https://atcoder.jp/contests/abc230/tasks/abc230_e)）
- [二項係数の分子を区間素因数分解し、分母の指数を引いて約数を数える](abc227_g.cpp)（[ABC227 G](https://atcoder.jp/contests/abc227/tasks/abc227_g)）
- [各位置の上限を半開区間に直し、上下限を満たす広義単調増加列の個数を求める](abc222_d.cpp)（[ABC222 D](https://atcoder.jp/contests/abc222/tasks/abc222_d)）
- [2 つの周期の区間が初めて重なる時刻を、中国剰余定理（CRT）で求める](abc193_e.cpp)（[ABC193 E](https://atcoder.jp/contests/abc193/tasks/abc193_e)）
- [円環上の移動を一次合同式にし、最小の移動回数と解なしを求める](abc186_e.cpp)（[ABC186 E](https://atcoder.jp/contests/abc186/tasks/abc186_e)）
- [約数の寄与を、整数除算の商が同じ区間ごとにまとめて足す](abc172_d.cpp)（[ABC172 D](https://atcoder.jp/contests/abc172/tasks/abc172_d)）
- [2種類の移動回数を座標から逆算し、移動の順序を組合せで数える](abc145_d.cpp)（[ABC145 D](https://atcoder.jp/contests/abc145/tasks/abc145_d)）

<a name="examples-strings"></a>

### 文字列

- [各文字の前半を元の順で拾って目標回文を一つ構成し、そこまでの最短交換数に変える](arc088_c.cpp)（[ARC088 E](https://atcoder.jp/contests/arc088/tasks/arc088_c)）
- [連続する 1・/・2 のランに注目し、中央の / が 1 個のとき左右の短いランに合わせる](abc381_c.cpp)（[ABC381 C](https://atcoder.jp/contests/abc381/tasks/abc381_c)）
- [部分列を選べる区間で、中央の / の左右の文字数を累積和で読み、大小が逆転する境界を二分探索する](abc381_e.cpp)（[ABC381 E](https://atcoder.jp/contests/abc381/tasks/abc381_e)）
- [周期文字列から指定回数ずつ拾えるかを判定し回数を二分探索する](abc346_f.cpp)（[ABC346 F](https://atcoder.jp/contests/abc346/tasks/abc346_f)）
- [整数列の削除と不一致の最小費用を編集距離に帰着する](abc185_e.cpp)（[ABC185 E](https://atcoder.jp/contests/abc185/tasks/abc185_e)）
- [桁を文字列として読み、各状態に数の個数と重なりを含む出現回数の総和を持つ](abc295_f.cpp)（[ABC295 F](https://atcoder.jp/contests/abc295/tasks/abc295_f)）
- [回文の内側と最長の真の回文接尾辞の2辺で包含関係を表し、互いに含まない集合を選ぶ](abc237_h.cpp)（[ABC237 Ex](https://atcoder.jp/contests/abc237/tasks/abc237_h)）
- [全単語の Trie を固定木にし、接頭辞が選ばれる確率の木 DP を頂点更新で管理する](arc201_c.cpp)（[ARC201 C](https://atcoder.jp/contests/arc201/tasks/arc201_c)）
- [連長圧縮を利用して正しい連長の区間を符号化し、接尾辞配列から異なる部分文字列を数える](abc452_g.cpp)（[ABC452 G](https://atcoder.jp/contests/abc452/tasks/abc452_g)）
- [Z アルゴリズムで各位置から使える接頭辞の長さを求め、最小区間被覆にする](abc257_g.cpp)（[ABC257 G](https://atcoder.jp/contests/abc257/tasks/abc257_g)）
- [接尾辞配列の隣接 LCP を Cartesian 木で分割し、全接尾辞との LCP の和を求める](abc213_f.cpp)（[ABC213 F](https://atcoder.jp/contests/abc213/tasks/abc213_f)）
- [最長共通接頭辞で一致範囲を飛ばし、ちょうど1か所だけ異なる隣接区間の組を数える](abc485_g.cpp)（[ABC485 G](https://atcoder.jp/contests/abc485/tasks/abc485_g)）
- [2文字ずつ伏せて近い文字列を集計し、同じ組の重複を補正する](abc483_e.cpp)（[ABC483 E](https://atcoder.jp/contests/abc483/tasks/abc483_e)）
- [Trie で正誤列を削除・再挿入し、辞書順の通過ラインで同点も含めて判定する](abc475_e.cpp)（[ABC475 E](https://atcoder.jp/contests/abc475/tasks/abc475_e)）
- [全区間から T を部分列として含む区間を引き、含まない部分文字列を数える](abc452_d.cpp)（[ABC452 D](https://atcoder.jp/contests/abc452/tasks/abc452_d)）
- [周期列で最初の一致位置を探して左シフトの最小回数を求める](abc430_e.cpp)（[ABC430 E](https://atcoder.jp/contests/abc430/tasks/abc430_e)）
- [Aho–Corasick で一度に検出した語を集合に加え、全単語を含む文字列を DP で数える](abc419_f.cpp)（[ABC419 F](https://atcoder.jp/contests/abc419/tasks/abc419_f)）
- [最長の回文接尾辞を見つけ、末尾に最小限の文字を足して回文を作る](abc398_f.cpp)（[ABC398 F](https://atcoder.jp/contests/abc398/tasks/abc398_f)）
- [LCS の差分をビット状態にして、1文字ごとに更新しながら長さ別の個数を求める](abc391_g.cpp)（[ABC391 G](https://atcoder.jp/contests/abc391/tasks/abc391_g)）
- [挿入・削除・置換の回数が K 以下か、編集距離の閾値判定で調べる](abc386_f.cpp)（[ABC386 F](https://atcoder.jp/contests/abc386/tasks/abc386_f)）
- [Trie の各接頭辞に過去の最短の残り長を持ち、末尾の削除・追加の最小回数を求める](abc377_g.cpp)（[ABC377 G](https://atcoder.jp/contests/abc377/tasks/abc377_g)）
- [接尾辞配列からパターンの出現区間を求め、重なる出現も数える](abc362_g.cpp)（[ABC362 G](https://atcoder.jp/contests/abc362/tasks/abc362_g)）
- [Trie で同じ接頭辞を持つペアの数を深さごとに足す](abc353_e.cpp)（[ABC353 E](https://atcoder.jp/contests/abc353/tasks/abc353_e)）
- [回文の両側に対応する位置を一括併合し、最長半径を満たす辞書順最小の列を作る](abc349_g.cpp)（[ABC349 G](https://atcoder.jp/contests/abc349/tasks/abc349_g)）
- [空港コードが元の文字列の部分列かを判定し、末尾が X の場合はそれを除いた候補も調べる](abc349_c.cpp)（[ABC349 C](https://atcoder.jp/contests/abc349/tasks/abc349_c)）
- [接尾辞オートマトンで、空でない部分文字列の種類数を求める](abc347_b.cpp)（[ABC347 B](https://atcoder.jp/contests/abc347/tasks/abc347_b)）
- [KMP で包含と接尾辞・接頭辞の重なりを調べ、部分集合 DP で全ての単語を含む最短文字列の長さを求める](abc343_g.cpp)（[ABC343 G](https://atcoder.jp/contests/abc343/tasks/abc343_g)）
- [セグメント木で正順・逆順のハッシュを管理し、一文字ずつ更新しながら回文を判定する](abc331_f.cpp)（[ABC331 F](https://atcoder.jp/contests/abc331/tasks/abc331_f)）
- [最長の回文となる連続部分文字列の区間を求め、その長さを出力する](abc320_b.cpp)（[ABC320 B](https://atcoder.jp/contests/abc320/tasks/abc320_b)）
- [Aho–Corasick の禁止状態を除いた遷移を行列累乗し、長さが巨大な文字列を数える](abc305_g.cpp)（[ABC305 G](https://atcoder.jp/contests/abc305/tasks/abc305_g)）
- [Trie の各頂点を通る単語数から、各単語が他の語と共有する最長の接頭辞長を求める](abc287_e.cpp)（[ABC287 E](https://atcoder.jp/contests/abc287/tasks/abc287_e)）
- [ローリングハッシュで中間を切り取った文字列と、その区間を反転した文字列を比較する](abc284_f.cpp)（[ABC284 F](https://atcoder.jp/contests/abc284/tasks/abc284_f)）
- [2つの文字列の巡回シフトを接尾辞配列で比較し、辞書順で小さいか等しい組を数える](abc272_f.cpp)（[ABC272 F](https://atcoder.jp/contests/abc272/tasks/abc272_f)）
- [Trie で順位関係が確定する接頭辞を数え、残りは確率 1/2 として期待順位を求める](abc268_g.cpp)（[ABC268 G](https://atcoder.jp/contests/abc268/tasks/abc268_g)）
- [文字の大小関係を反転し、巡回シフトの辞書順最小と最大を同じ手順で求める](abc223_b.cpp)（[ABC223 B](https://atcoder.jp/contests/abc223/tasks/abc223_b)）
- [畳み込みで両方が1になる位置を数え、二進文字列をずらしたときの最小ハミング距離を求める](abc196_f.cpp)（[ABC196 F](https://atcoder.jp/contests/abc196/tasks/abc196_f)）
- [KMP で ABC が始まる位置を列挙し、出現回数を数える](abc150_b.cpp)（[ABC150 B](https://atcoder.jp/contests/abc150/tasks/abc150_b)）
- [隣接 XOR で全体への XOR を消し、周期列の一致位置から巡回シフトを求める](abc150_f.cpp)（[ABC150 F](https://atcoder.jp/contests/abc150/tasks/abc150_f)）
- [各接尾辞の Z 配列から、重ならずに2回現れる最長の部分文字列の長さを求める](abc141_e.cpp)（[ABC141 E](https://atcoder.jp/contests/abc141/tasks/abc141_e)）
- [周期文字列から次の文字を1個ずつ拾った最短カーソルを求める](abc138_e.cpp)（[ABC138 E](https://atcoder.jp/contests/abc138/tasks/abc138_e)）
- [周期列上の一致位置を KMP で探し、Union-Find で連鎖と閉路を区別する](abc135_f.cpp)（[ABC135 F](https://atcoder.jp/contests/abc135/tasks/abc135_f)）
- [文字の一対一の置き換えで2つの文字列を一致させられるか判定する](abc110_c.cpp)（[ABC110 C](https://atcoder.jp/contests/abc110/tasks/abc110_c)）
- [異なる部分文字列のうち辞書順で K 番目のものを、元の文字列から切り出す](abc097_c.cpp)（[ABC097 C](https://atcoder.jp/contests/abc097/tasks/arc097_a)）

<a name="examples-geometry"></a>

### 幾何

- [図形を原点から見える角度区間にし、同じ方向で接する境界も許して終了角順に選ぶ](abc225_e.cpp)（[ABC225 E](https://atcoder.jp/contests/abc225/tasks/abc225_e)）
- [弦を開閉括弧にし、両端を共通に囲む弦の数を深さの最小値から求める](abc405_f.cpp)（[ABC405 F](https://atcoder.jp/contests/abc405/tasks/abc405_f)）
- [選ぶ区間を点にし、交差条件の二つの長方形が最も重なる座標を求める](abc360_f.cpp)（[ABC360 F](https://atcoder.jp/contests/abc360/tasks/abc360_f)）
- [順列の添字と値を平面の点にし、最小全域木の各頂点に接続する最短辺から最近点距離を求める](abc283_f.cpp)（[ABC283 F](https://atcoder.jp/contests/abc283/tasks/abc283_f)）
- [距離の k 番目を半径の二分探索にし、ひし形を軸平行矩形に移して点数を数える](abc233_h.cpp)（[ABC233 Ex](https://atcoder.jp/contests/abc233/tasks/abc233_h)）
- [直交多角形の向きから縦辺ごとの符号を決め、矩形加算と一点取得で内外判定を一括計算する](abc211_f.cpp)（[ABC211 F](https://atcoder.jp/contests/abc211/tasks/abc211_f)）
- [凸包で最短の塀を作り、内部と境界の格子点数から既設の杭を引く](typical90_041.cpp)（[典型90 041](https://atcoder.jp/contests/typical90/tasks/typical90_ao)）
- [比例する配列を原点を通る直線に帰着し、有理数の傾きと外積から最小移動距離を求める](abc479_g.cpp)（[ABC479 G](https://atcoder.jp/contests/abc479/tasks/abc479_g)）
- [重心を合わせて偏角順に並べ、隣接ベクトルの長さ・内積・外積を巡回列にして合同判定する](abc207_d.cpp)（[ABC207 D](https://atcoder.jp/contests/abc207/tasks/abc207_d)）
- [時刻と位置を2つの座標に変換し、最長狭義減少部分列から必要なロボット台数を求める](abc457_g.cpp)（[ABC457 G](https://atcoder.jp/contests/abc457/tasks/abc457_g)）
- [同じ行・列の区間を併合し、縦横の交差数を引いて黒マスを数える](awc0228_e.cpp)（[AWC0228 E](https://atcoder.jp/contests/awc0228/tasks/awc0228_e)）
- [円を軸上の区間に射影して重なる対を数え、厳密な包含対を転倒数で引く](awc0229_e.cpp)（[AWC0229 E](https://atcoder.jp/contests/awc0229/tasks/awc0229_e)）
- [座標の置き換えでマンハッタン距離を軸ごとの最大差にし、更新つきで区間の最遠距離を求める](abc437_f.cpp)（[ABC437 F](https://atcoder.jp/contests/abc437/tasks/abc437_f)）
- [黒マスに重なる窓の左上座標を長方形にし、和集合の面積を引く](abc449_f.cpp)（[ABC449 F](https://atcoder.jp/contests/abc449/tasks/abc449_f)）
- [頂点列を弦で閉じた部分多角形の面積と重心を求める](abc472_f.cpp)（[ABC472 F](https://atcoder.jp/contests/abc472/tasks/abc472_f)）
- [偏角順に並べ、180度未満の区間を尺取りで伸ばして片側に入る星の最大数を求める](abc481_e.cpp)（[ABC481 E](https://atcoder.jp/contests/abc481/tasks/abc481_e)）
- [黒マスの連続区間を細長い矩形とみなし、窓との交差面積の和を求める](abc477_f.cpp)（[ABC477 F](https://atcoder.jp/contests/abc477/tasks/abc477_f)）
- [斜めの二方向に人数を集め、絶対距離和から全セルのチェビシェフ距離和を求める](abc476_f.cpp)（[ABC476 F](https://atcoder.jp/contests/abc476/tasks/abc476_f)）
- [マンハッタン距離を縦横に分け、各座標からの絶対距離和で条件を満たす格子点を数える](abc366_e.cpp)（[ABC366 E](https://atcoder.jp/contests/abc366/tasks/abc366_e)）
- [添字の区間を左右に分け、ミンコフスキー和で内分点の凸包を求めて面積を既約分数で出力する](abc478_g.cpp)（[ABC478 G](https://atcoder.jp/contests/abc478/tasks/abc478_g)）
- [2円の円周に共有点があるかを判定する（接する場合と一致する場合も含む）](abc460_b.cpp)（[ABC460 B](https://atcoder.jp/contests/abc460/tasks/abc460_b)）
- [偏角順に同じ向きの点をまとめ、時計回りの区間に含まれる点を数える](abc442_e.cpp)（[ABC442 E](https://atcoder.jp/contests/abc442/tasks/abc442_e)）
- [各頂点から出る2辺の内積で、直角三角形かを判定する](abc362_b.cpp)（[ABC362 B](https://atcoder.jp/contests/abc362/tasks/abc362_b)）
- [斜め移動の距離を座標変換でマンハッタン距離に直し、偶奇別に点対の総和を求める](abc351_e.cpp)（[ABC351 E](https://atcoder.jp/contests/abc351/tasks/abc351_e)）
- [各点からの距離の二乗を比較し、最も遠い点のうち番号が最小のものを求める](abc348_b.cpp)（[ABC348 B](https://atcoder.jp/contests/abc348/tasks/abc348_b)）
- [ある値がちょうど1回出る区間の両端を長方形にし、和集合の面積で数える](abc346_g.cpp)（[ABC346 G](https://atcoder.jp/contests/abc346/tasks/abc346_g)）
- [1枚以上の長方形に覆われる面積を、重なりを二重に数えずに求める](abc318_b.cpp)（[ABC318 B](https://atcoder.jp/contests/abc318/tasks/abc318_b)）
- [凸多角形の内側・辺上・外側を、点ごとに二分探索で判定する](abc296_g.cpp)（[ABC296 G](https://atcoder.jp/contests/abc296/tasks/abc296_g)）
- [辺のベクトルを90度回して残りの2頂点を求め、ポーンが作る正方形を数える](abc275_c.cpp)（[ABC275 C](https://atcoder.jp/contests/abc275/tasks/abc275_c)）
- [頂点を周順のまま渡し、四角形の内角がすべて180度未満かを判定する](abc266_c.cpp)（[ABC266 C](https://atcoder.jp/contests/abc266/tasks/abc266_c)）
- [接する円周同士を Union-Find で結び、2 点間を円周だけで移動できるか判定する](abc259_d.cpp)（[ABC259 D](https://atcoder.jp/contests/abc259/tasks/abc259_d)）
- [平行移動量の凸包から各辺の条件が最も厳しくなる移動を選び、全ての多角形に含まれるか判定する](abc251_g.cpp)（[ABC251 G](https://atcoder.jp/contests/abc251/tasks/abc251_g)）
- [凸多角形の面積を外積で更新し、対角線で切り取れる面積を全体の4分の1に近づける](abc250_f.cpp)（[ABC250 F](https://atcoder.jp/contests/abc250/tasks/abc250_f)）
- [2点を通る直線を正規化し、同じ直線を作る点対の数から K 点以上を通る直線を数える](abc248_e.cpp)（[ABC248 E](https://atcoder.jp/contests/abc248/tasks/abc248_e)）
- [最遠点対の添字を取得し、距離の二乗の平方根は最後に一度だけ計算する](abc234_b.cpp)（[ABC234 B](https://atcoder.jp/contests/abc234/tasks/abc234_b)）
- [距離が K 以下の点対を格子で絞り込み、元の添字の組を列挙する](abc234_h.cpp)（[ABC234 Ex](https://atcoder.jp/contests/abc234/tasks/abc234_h)）
- [街から別の街へのベクトルを向き付きで正規化し、必要な魔法の種類数を求める](abc226_d.cpp)（[ABC226 D](https://atcoder.jp/contests/abc226/tasks/abc226_d)）
- [3点が同一直線上にある場合を除き、面積が正の三角形を数える](abc224_c.cpp)（[ABC224 C](https://atcoder.jp/contests/abc224/tasks/abc224_c)）
- [正多角形の対頂点の中点を中心に回転し、隣の頂点を求める](abc197_d.cpp)（[ABC197 D](https://atcoder.jp/contests/abc197/tasks/abc197_d)）
- [ゴールを x 軸の反対側に映し、直線と x 軸の交点から反射位置を求める](abc183_b.cpp)（[ABC183 B](https://atcoder.jp/contests/abc183/tasks/abc183_b)）
- [点を順に追加し、2点間のマンハッタン距離の最大値を求める](abc178_e.cpp)（[ABC178 E](https://atcoder.jp/contests/abc178/tasks/abc178_e)）
- [逆向きをまとめて直交する方向同士を対にし、同時に選べる組合せを数える](abc168_e.cpp)（[ABC168 E](https://atcoder.jp/contests/abc168/tasks/abc168_e)）
- [点集合を覆う最小の円の半径を求める](abc151_f.cpp)（[ABC151 F](https://atcoder.jp/contests/abc151/tasks/abc151_f)）
- [点から多角形の各辺への距離を計算し、最小値を求める](arc042_b.cpp)（[ARC042 B](https://atcoder.jp/contests/arc042/tasks/arc042_b)）

## 動かし方

各プログラムは公開ヘッダを直接読み込み、問題の標準入出力で動きます。たとえばリポジトリのルートで次を実行し、問題の入力を渡してください。

```sh
g++ -std=c++23 -O2 -I. tests/atcoder/abc442_d.cpp -o main
./main
```

自作の小ケースで確認するには、次のコマンドを使います。どのコマンドも AtCoder に提出しません。

```sh
bash tests/atcoder/run_examples.sh                         # 全例
bash tests/atcoder/run_examples.sh abc478_e typical90_059   # 指定した例のみ
bash tests/atcoder/run_examples.sh --list                  # 実行できる名前の一覧
```

## 補足

ABC294 G の辺更新と経路和の組み立て方は、[グラフの使用例](../../docs/graphs.md#example-hld-edge-path-sum)も参照してください。

ABC370 D では、問い合わせ位置がすでに消えていれば `find` でそれを含む最大の消去区間 `[l, r)` を得ます。区間の直外側の `l-1` と `r` が、範囲内にある場合の最寄りの壁です。壁を消すたびに行・列の両方を更新します。
