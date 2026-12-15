# AtCoder の使用例

各プログラムは公開ヘッダを直接読み込み、問題の標準入出力で動きます。以下のコマンドは独自に作った小ケースで、実際の入出力まで確認します。AtCoder に提出する処理はありません。用途やヘッダ名から探すなら[ヘッダ・機能一覧](../../docs/library-index.md)から直接コードを開けます。

```sh
bash tests/atcoder/run_examples.sh
```

## 基本・発展の入り口

- 基本の操作： [一点更新と区間和（ABC442 D）](abc442_d.cpp) · [集合の前後検索（ABC217 D）](abc217_d.cpp) · [最短路（ABC340 D）](abc340_d.cpp)
- 発展の使い方： [区間ソート（ABC237 G）](abc237_g.cpp) · [動的な木のパス（ABC350 G）](abc350_g.cpp) · [複数パターンの出現を追う DP（ABC419 F）](abc419_f.cpp)

## 最近のABC（新しい回から）

基本的な API は操作そのものが分かる素直な問題を、発展的な API はその機能が必要になる問題を選びます。同じくらい自然な候補では、開催済みの新しい回を優先します。

| 問題 | 使用例 | ポイント |
|---|---|---|
| [ABC488 D](https://atcoder.jp/contests/abc488/tasks/abc488_d) | [abc488_d.cpp](abc488_d.cpp) | FunctionalGraph のジャンプで N 歩後の部屋を求め、同室になる組を数える |
| [ABC488 E](https://atcoder.jp/contests/abc488/tasks/abc488_e) | [abc488_e.cpp](abc488_e.cpp) | 平均がしきい値未満の区間数を累積和の転倒数で数え、答えを整数二分探索する |
| [ABC488 G](https://atcoder.jp/contests/abc488/tasks/abc488_g) | [abc488_g.cpp](abc488_g.cpp) | Stern–Brocot 木で平方根を有理数に近似し、床関数の総和に帰着する |
| [ABC487 E](https://atcoder.jp/contests/abc487/tasks/abc487_e) | [abc487_e.cpp](abc487_e.cpp) | 9が並ぶ整数を 10 の累乗 − 1 とみなし、乗法位数で除外する桁数を飛ばす |
| [ABC487 F](https://atcoder.jp/contests/abc487/tasks/abc487_f) | [abc487_f.cpp](abc487_f.cpp) | 木を葉から処理し、子に任せるより安くなる辺をまとめて塗る木 DP |
| [ABC486 E](https://atcoder.jp/contests/abc486/tasks/abc486_e) | [abc486_e.cpp](abc486_e.cpp) | 重みごとの処理前後を分け、重みが狭義増加する歩道を DAG の最長路にする |
| [ABC486 G](https://atcoder.jp/contests/abc486/tasks/abc486_g) | [abc486_g.cpp](abc486_g.cpp) | BFS で全頂点への到達を確かめ、入出次数の余りを最小費用流で埋めて再通過を減らす |
| [ABC485 D](https://atcoder.jp/contests/abc485/tasks/abc485_d) | [abc485_d.cpp](abc485_d.cpp) | 文字集合の OR をスライド窓で保ち、3区間それぞれが A・B・C を含む分割を数える |
| [ABC485 E](https://atcoder.jp/contests/abc485/tasks/abc485_e) | [abc485_e.cpp](abc485_e.cpp) | 異色の道路へ進む遷移を圧縮し、0-1 BFS で通る道路の最小本数を求める |
| [ABC485 G](https://atcoder.jp/contests/abc485/tasks/abc485_g) | [abc485_g.cpp](abc485_g.cpp) | 最長共通接頭辞で一致範囲を飛ばし、ちょうど1か所だけ異なる隣接区間の組を数える |
| [ABC484 E](https://atcoder.jp/contests/abc484/tasks/abc484_e) | [abc484_e.cpp](abc484_e.cpp) | 負数も含む区間和の上下限を、順序付き多重集合に入れた累積和の順位差で数える |
| [ABC484 F](https://atcoder.jp/contests/abc484/tasks/abc484_f) | [abc484_f.cpp](abc484_f.cpp) | 未定・単色・矛盾をモノイドにし、一点更新しながら区間を単色にできるか判定する |
| [ABC483 D](https://atcoder.jp/contests/abc483/tasks/abc483_d) | [abc483_d.cpp](abc483_d.cpp) | 合計と途中の最小・最大を非可換な集約にし、1手だけ反転したときの座標範囲を求める |
| [ABC483 E](https://atcoder.jp/contests/abc483/tasks/abc483_e) | [abc483_e.cpp](abc483_e.cpp) | 2文字ずつ伏せて近い文字列を集計し、同じ組の重複を補正する |
| [ABC483 G](https://atcoder.jp/contests/abc483/tasks/abc483_g) | [abc483_g.cpp](abc483_g.cpp) | 上位の人が重なる人数で場合分けし、組合せを使って条件付き期待値を合計する |

## 以前のABC

| 問題 | 使用例 | ポイント |
|---|---|---|
| [ABC032 D](https://atcoder.jp/contests/abc032/tasks/abc032_d) | [abc032_d.cpp](abc032_d.cpp) | 品物数・重さ・価値の上限に応じて、半分全列挙と2種類のナップサックDPを使い分ける |
| [ABC075 C](https://atcoder.jp/contests/abc075/tasks/abc075_c) | [abc075_c.cpp](abc075_c.cpp) | 無向グラフの橋を列挙し、1 本取り除くと連結でなくなる辺を数える |
| [ABC135 F](https://atcoder.jp/contests/abc135/tasks/abc135_f) | [abc135_f.cpp](abc135_f.cpp) | 周期列上の一致位置を KMP で探し、Union-Find で連鎖と閉路を区別する |
| [ABC138 E](https://atcoder.jp/contests/abc138/tasks/abc138_e) | [abc138_e.cpp](abc138_e.cpp) | 次の文字の位置を部分列索引で探し、足りなければ元の文字列を次の周まで進める |
| [ABC145 D](https://atcoder.jp/contests/abc145/tasks/abc145_d) | [abc145_d.cpp](abc145_d.cpp) | 2種類の移動回数を座標から逆算し、移動の順序を組合せで数える |
| [ABC150 F](https://atcoder.jp/contests/abc150/tasks/abc150_f) | [abc150_f.cpp](abc150_f.cpp) | 隣接 XOR で全体への XOR を消し、Z アルゴリズムで巡回シフトを照合する |
| [ABC151 F](https://atcoder.jp/contests/abc151/tasks/abc151_f) | [abc151_f.cpp](abc151_f.cpp) | 点集合を覆う最小の円の半径を求める |
| [ABC160 F](https://atcoder.jp/contests/abc160/tasks/abc160_f) | [abc160_f.cpp](abc160_f.cpp) | 子ごとの順序を組合せで混ぜ、全方位木 DP で全頂点を根とする場合の数を求める |
| [ABC162 F](https://atcoder.jp/contests/abc162/tasks/abc162_f) | [abc162_f.cpp](abc162_f.cpp) | 負の値も含む列から、隣接しない位置をちょうど ⌊N/2⌋ 個選んで和を最大化する |
| [ABC172 D](https://atcoder.jp/contests/abc172/tasks/abc172_d) | [abc172_d.cpp](abc172_d.cpp) | 約数の寄与を、整数除算の商が同じ区間ごとにまとめて足す |
| [ABC174 F](https://atcoder.jp/contests/abc174/tasks/abc174_f) | [abc174_f.cpp](abc174_f.cpp) | 1 始まりの閉区間を半開区間に直し、静的な区間内の色の種類数をまとめて数える |
| [ABC186 E](https://atcoder.jp/contests/abc186/tasks/abc186_e) | [abc186_e.cpp](abc186_e.cpp) | 円環上の移動を一次合同式にし、最小の移動回数と解なしを求める |
| [ABC193 E](https://atcoder.jp/contests/abc193/tasks/abc193_e) | [abc193_e.cpp](abc193_e.cpp) | 2 つの周期の区間が初めて重なる時刻を、中国剰余定理（CRT）で求める |
| [ABC203 D](https://atcoder.jp/contests/abc203/tasks/abc203_d) | [abc203_d.cpp](abc203_d.cpp) | しきい値より大きいマスを二次元累積和で数え、正方形の中央値の最小値を二分探索する |
| [ABC205 F](https://atcoder.jp/contests/abc205/tasks/abc205_f) | [abc205_f.cpp](abc205_f.cpp) | 行・駒・列をそれぞれ1回まで使う配置を、頂点分割と最大流で求める |
| [ABC208 C](https://atcoder.jp/contests/abc208/tasks/abc208_c) | [abc208_c.cpp](abc208_c.cpp) | 番号順にお菓子を均等に分配し、各人の個数を入力順に戻す |
| [ABC214 D](https://atcoder.jp/contests/abc214/tasks/abc214_d) | [abc214_d.cpp](abc214_d.cpp) | 辺を軽い順に併合し、木のパス上の最大辺が各頂点対に何回現れるかを数える |
| [ABC217 D](https://atcoder.jp/contests/abc217/tasks/abc217_d) | [abc217_d.cpp](abc217_d.cpp) | 切れ目を順序付き集合に追加し、指定位置のすぐ左右の切れ目から長さを求める |
| [ABC223 F](https://atcoder.jp/contests/abc223/tasks/abc223_f) | [abc223_f.cpp](abc223_f.cpp) | 2点の括弧を交換し、任意の区間が正しい括弧列か判定する |
| [ABC234 B](https://atcoder.jp/contests/abc234/tasks/abc234_b) | [abc234_b.cpp](abc234_b.cpp) | 最遠点対の添字を取得し、距離の二乗の平方根は最後に一度だけ計算する |
| [ABC237 G](https://atcoder.jp/contests/abc237/tasks/abc237_g) | [abc237_g.cpp](abc237_g.cpp) | 昇順・降順の区間ソートをそのまま実行し、指定の値が最後にある位置を読む |
| [ABC241 D](https://atcoder.jp/contests/abc241/tasks/abc241_d) | [abc241_d.cpp](abc241_d.cpp) | 重複を含む多重集合で、境界値以下・以上の k 番目の要素を探す |
| [ABC250 D](https://atcoder.jp/contests/abc250/tasks/abc250_d) | [abc250_d.cpp](abc250_d.cpp) | 整数の立方根で素数の探索範囲を絞り、p < q かつ p q³ ≤ N の組を数える |
| [ABC253 F](https://atcoder.jp/contests/abc253/tasks/abc253_f) | [abc253_f.cpp](abc253_f.cpp) | 列への区間加算を差分の永続セグ木で記録し、最後の行代入以降の加算だけを取得する |
| [ABC254 F](https://atcoder.jp/contests/abc254/tasks/abc254_f) | [abc254_f.cpp](abc254_f.cpp) | 矩形の GCD を左上の値と、縦横の隣接差の区間 GCD に分ける |
| [ABC256 E](https://atcoder.jp/contests/abc256/tasks/abc256_e) | [abc256_e.cpp](abc256_e.cpp) | 強連結成分から閉路を見つけ、各閉路につき最小のコストを払う |
| [ABC259 D](https://atcoder.jp/contests/abc259/tasks/abc259_d) | [abc259_d.cpp](abc259_d.cpp) | 接する円周同士を Union-Find で結び、2 点間を円周だけで移動できるか判定する |
| [ABC267 F](https://atcoder.jp/contests/abc267/tasks/abc267_f) | [abc267_f.cpp](abc267_f.cpp) | 木の直径の両端を候補にして、頂点から距離 k にある点を復元する |
| [ABC268 G](https://atcoder.jp/contests/abc268/tasks/abc268_g) | [abc268_g.cpp](abc268_g.cpp) | Trie で順位関係が確定する接頭辞を数え、残りは確率 1/2 として期待順位を求める |
| [ABC270 G](https://atcoder.jp/contests/abc270/tasks/abc270_g) | [abc270_g.cpp](abc270_g.cpp) | 一次漸化式を等比数列に帰着し、離散対数で初めて目標に到達する回数を求める |
| [ABC271 D](https://atcoder.jp/contests/abc271/tasks/abc271_d) | [abc271_d.cpp](abc271_d.cpp) | 各カードの小さい面を基準にし、差分の部分和から表裏の選び方を復元する |
| [ABC272 F](https://atcoder.jp/contests/abc272/tasks/abc272_f) | [abc272_f.cpp](abc272_f.cpp) | 2つの文字列の巡回シフトを接尾辞配列で比較し、辞書順で小さいか等しい組を数える |
| [ABC280 D](https://atcoder.jp/contests/abc280/tasks/abc280_d) | [abc280_d.cpp](abc280_d.cpp) | 素因数分解し、階乗に必要な各素数の指数がそろう最小の n を求める |
| [ABC281 E](https://atcoder.jp/contests/abc281/tasks/abc281_e) | [abc281_e.cpp](abc281_e.cpp) | 長さを固定した窓を1つずつずらし、小さい方から k 個の和を更新する |
| [ABC284 F](https://atcoder.jp/contests/abc284/tasks/abc284_f) | [abc284_f.cpp](abc284_f.cpp) | ローリングハッシュで中間を切り取った文字列と、その区間を反転した文字列を比較する |
| [ABC285 D](https://atcoder.jp/contests/abc285/tasks/abc285_d) | [abc285_d.cpp](abc285_d.cpp) | 名前変更を依存グラフにし、トポロジカルソートで循環がないか調べる |
| [ABC293 E](https://atcoder.jp/contests/abc293/tasks/abc293_e) | [abc293_e.cpp](abc293_e.cpp) | 等比数列の和を行列累乗で求め、合成数の法でも逆元なしで計算する |
| [ABC294 G](https://atcoder.jp/contests/abc294/tasks/abc294_g) | [abc294_g.cpp](abc294_g.cpp) | HLD とセグメント木で辺の重みを更新し、経路和を求める |
| [ABC296 G](https://atcoder.jp/contests/abc296/tasks/abc296_g) | [abc296_g.cpp](abc296_g.cpp) | 凸多角形の内側・辺上・外側を、点ごとに二分探索で判定する |
| [ABC305 G](https://atcoder.jp/contests/abc305/tasks/abc305_g) | [abc305_g.cpp](abc305_g.cpp) | Aho–Corasick の禁止状態を除いた遷移を行列累乗し、長さが巨大な文字列を数える |
| [ABC306 F](https://atcoder.jp/contests/abc306/tasks/abc306_f) | [abc306_f.cpp](abc306_f.cpp) | 行ごとに整列し、行をまたぐ転倒数として順位和の増分をまとめて数える |
| [ABC308 G](https://atcoder.jp/contests/abc308/tasks/abc308_g) | [abc308_g.cpp](abc308_g.cpp) | 多重集合の追加・削除に合わせて隣接する値の XOR を管理し、最小を読む |
| [ABC321 F](https://atcoder.jp/contests/abc321/tasks/abc321_f) | [abc321_f.cpp](abc321_f.cpp) | 追加・削除できる部分和の数え上げ |
| [ABC322 D](https://atcoder.jp/contests/abc322/tasks/abc322_d) | [abc322_d.cpp](abc322_d.cpp) | 各ピースを回転・移動して盤面を埋められるか判定する。裏返しは許さない |
| [ABC328 F](https://atcoder.jp/contests/abc328/tasks/abc328_f) | [abc328_f.cpp](abc328_f.cpp) | 差分制約を順に追加し、既存の制約と矛盾しないものだけを採用する |
| [ABC331 D](https://atcoder.jp/contests/abc331/tasks/abc331_d) | [abc331_d.cpp](abc331_d.cpp) | 周期的な盤面の矩形を、1 周期だけの二次元累積和で数える |
| [ABC334 B](https://atcoder.jp/contests/abc334/tasks/abc334_b) | [abc334_b.cpp](abc334_b.cpp) | 閉区間に入る等間隔の木を、負の商にも対応する切り上げ・切り捨てで数える |
| [ABC339 G](https://atcoder.jp/contests/abc339/tasks/abc339_g) | [abc339_g.cpp](abc339_g.cpp) | Wavelet Matrix で直前の答えに依存する区間のしきい値以下の総和を求める |
| [ABC340 D](https://atcoder.jp/contests/abc340/tasks/abc340_d) | [abc340_d.cpp](abc340_d.cpp) | 各ステージの二通りの行動を有向辺にし、Dijkstra で最短時間を求める |
| [ABC341 E](https://atcoder.jp/contests/abc341/tasks/abc341_e) | [abc341_e.cpp](abc341_e.cpp) | 区間反転では境界の隣接一致だけを更新し、区間内の一致数で交互列かを判定する |
| [ABC342 G](https://atcoder.jp/contests/abc342/tasks/abc342_g) | [abc342_g.cpp](abc342_g.cpp) | 範囲更新の任意取り消しと一点最大値 |
| [ABC348 D](https://atcoder.jp/contests/abc348/tasks/abc348_d) | [abc348_d.cpp](abc348_d.cpp) | 格子 BFS で各薬から届く場所を探し、薬同士の有向グラフに直して到達可能性を判定する |
| [ABC350 G](https://atcoder.jp/contests/abc350/tasks/abc350_g) | [abc350_g.cpp](abc350_g.cpp) | 動的に辺が増える森を Link-Cut Tree で管理し、長さ2の経路の真ん中の頂点を求める |
| [ABC351 D](https://atcoder.jp/contests/abc351/tasks/abc351_d) | [abc351_d.cpp](abc351_d.cpp) | 自由に動ける連結成分と、磁石に隣り合う終点を分けて数える |
| [ABC351 E](https://atcoder.jp/contests/abc351/tasks/abc351_e) | [abc351_e.cpp](abc351_e.cpp) | 斜め移動の距離を座標変換でマンハッタン距離に直し、偶奇別に点対の総和を求める |
| [ABC353 E](https://atcoder.jp/contests/abc353/tasks/abc353_e) | [abc353_e.cpp](abc353_e.cpp) | Trie で同じ接頭辞を持つペアの数を深さごとに足す |
| [ABC354 F](https://atcoder.jp/contests/abc354/tasks/abc354_f) | [abc354_f.cpp](abc354_f.cpp) | 少なくとも1つの最長増加部分列（LIS）に使える添字を列挙する |
| [ABC356 F](https://atcoder.jp/contests/abc356/tasks/abc356_f) | [abc356_f.cpp](abc356_f.cpp) | 座標集合の更新と近接成分のサイズ |
| [ABC357 E](https://atcoder.jp/contests/abc357/tasks/abc357_e) | [abc357_e.cpp](abc357_e.cpp) | 各頂点から到達できる頂点数を、閉路までの距離と閉路長に分ける |
| [ABC357 F](https://atcoder.jp/contests/abc357/tasks/abc357_f) | [abc357_f.cpp](abc357_f.cpp) | 2列への区間加算を別々に処理し、対応する要素の積の区間和を求める |
| [ABC358 E](https://atcoder.jp/contests/abc358/tasks/abc358_e) | [abc358_e.cpp](abc358_e.cpp) | 各文字の使用回数に上限がある文字列を、逆階乗を係数にした多項式の積で数える |
| [ABC359 G](https://atcoder.jp/contests/abc359/tasks/abc359_g) | [abc359_g.cpp](abc359_g.cpp) | 同じ値の頂点を補助木にまとめ、各辺を通るペアの数から距離和を求める |
| [ABC361 F](https://atcoder.jp/contests/abc361/tasks/abc361_f) | [abc361_f.cpp](abc361_f.cpp) | 同じ完全累乗数を重複なく数え、別扱いの 1 を加える |
| [ABC362 D](https://atcoder.jp/contests/abc362/tasks/abc362_d) | [abc362_d.cpp](abc362_d.cpp) | 移動先の頂点コストを辺に足し、Dijkstra で最小コストを求める |
| [ABC362 G](https://atcoder.jp/contests/abc362/tasks/abc362_g) | [abc362_g.cpp](abc362_g.cpp) | 接尾辞配列からパターンの出現区間を求め、重なる出現も数える |
| [ABC370 D](https://atcoder.jp/contests/abc370/tasks/abc370_d) | [abc370_d.cpp](abc370_d.cpp) | 行・列ごとに消えた壁を `IntervalSet` で管理 |
| [ABC381 D](https://atcoder.jp/contests/abc381/tasks/abc381_d) | [abc381_d.cpp](abc381_d.cpp) | 開始位置の偶奇ごとに同値ペアを1要素とみなし、異なる値が続く最長区間を尺取りで求める |
| [ABC383 C](https://atcoder.jp/contests/abc383/tasks/abc383_c) | [abc383_c.cpp](abc383_c.cpp) | 格子のすべての加湿器を始点に BFS し、距離 D 以下のマスを数える |
| [ABC389 F](https://atcoder.jp/contests/abc389/tasks/abc389_f) | [abc389_f.cpp](abc389_f.cpp) | 単調な配列を遅延セグ木で持ち、値域の両端を `max_right` で探して区間加算する |
| [ABC392 F](https://atcoder.jp/contests/abc392/tasks/abc392_f) | [abc392_f.cpp](abc392_f.cpp) | 挿入を逆からたどり、Fenwick 木の境界探索で左から k 番目の空き位置を埋める |
| [ABC392 G](https://atcoder.jp/contests/abc392/tasks/abc392_g) | [abc392_g.cpp](abc392_g.cpp) | 集合を表す多項式を自己畳み込みし、等差数列になる三つ組の両端を数える |
| [ABC398 F](https://atcoder.jp/contests/abc398/tasks/abc398_f) | [abc398_f.cpp](abc398_f.cpp) | 最長の回文接尾辞を見つけ、末尾に最小限の文字を足して回文を作る |
| [ABC399 C](https://atcoder.jp/contests/abc399/tasks/abc399_c) | [abc399_c.cpp](abc399_c.cpp) | Union-Find の併合が失敗した辺だけを除き、森にするのに必要な削除数を数える |
| [ABC419 F](https://atcoder.jp/contests/abc419/tasks/abc419_f) | [abc419_f.cpp](abc419_f.cpp) | Aho–Corasick で一度に検出した語を集合に加え、全単語を含む文字列を DP で数える |
| [ABC424 C](https://atcoder.jp/contests/abc424/tasks/abc424_c) | [abc424_c.cpp](abc424_c.cpp) | 最初に習得できるスキルをすべて始点にし、多始点 BFS で習得可能なスキルを数える |
| [ABC442 D](https://atcoder.jp/contests/abc442/tasks/abc442_d) | [abc442_d.cpp](abc442_d.cpp) | 隣接交換を Fenwick 木の2回の一点更新にし、区間和を求める |
| [ABC472 G](https://atcoder.jp/contests/abc472/tasks/abc472_g) | [abc472_g.cpp](abc472_g.cpp) | マスを消すと別のマスも消える依存関係を辺にし、最小カットで最適な選択を求める |

ABC294 G の辺更新と経路和の組み立て方は、[グラフの使用例](../../docs/graphs.md#example-hld-edge-path-sum)も参照してください。

ABC370 D では、問い合わせ位置がすでに消えていれば `find` でそれを含む最大の消去区間 `[l, r)` を得ます。区間の直外側の `l-1` と `r` が、範囲内にある場合の最寄りの壁です。壁を消すたびに行・列の両方を更新します。
