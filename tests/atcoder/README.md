# AtCoder の使用例

各プログラムは公開ヘッダを直接読み込み、問題の標準入出力で動きます。以下のコマンドは独自に作った小ケースで、実際の入出力まで確認します。AtCoder に提出する処理はありません。用途やヘッダ名から探すなら[ヘッダ・機能一覧](../../docs/library-index.md)から直接コードを開けます。

```sh
bash tests/atcoder/run_examples.sh
```

## 基本・発展の入り口

- 基本の操作： [一点更新と区間和（ABC442 D）](abc442_d.cpp) · [集合の前後検索（ABC217 D）](abc217_d.cpp) · [最短路（ABC340 D）](abc340_d.cpp)
- 発展の使い方： [区間ソート（ABC237 G）](abc237_g.cpp) · [動的な木のパス（ABC350 G）](abc350_g.cpp) · [複数パターンの出現を追う DP（ABC419 F）](abc419_f.cpp)

## 分野から探す

[配列・集合](#examples-data-structures) · [グラフ・木](#examples-graphs) · [グリッド](#examples-grids) · [列・DP](#examples-sequences) · [数学](#examples-math) · [文字列](#examples-strings) · [幾何](#examples-geometry)

問題番号が分かる場合は、このページで `ABC442 D` のように検索してください。関数名やヘッダ名から探すときは[ヘッダ・機能一覧](../../docs/library-index.md)が便利です。

## 最近のABC（新しい回から）

[ABC488 D](abc488_d.cpp) · [ABC488 E](abc488_e.cpp) · [ABC488 G](abc488_g.cpp) · [ABC487 E](abc487_e.cpp) · [ABC487 F](abc487_f.cpp) · [ABC486 E](abc486_e.cpp)

基本的な API は操作そのものが分かる素直な問題を、発展的な API はその機能が必要になる問題を選びます。同じくらい自然な候補では、開催済みの新しい回を優先します。

<a name="以前のabc"></a>

## 分野別の使用例

各分野は新しい回順です。複数分野にまたがる問題は主役の API の分野に1回だけ掲載しています。操作の説明を押すとコード、問題番号を押すと AtCoder の問題が開きます。

<a name="examples-data-structures"></a>

### 配列・集合

- [文字集合の OR をスライド窓で保ち、3区間それぞれが A・B・C を含む分割を数える](abc485_d.cpp)（[ABC485 D](https://atcoder.jp/contests/abc485/tasks/abc485_d)）
- [負数も含む区間和の上下限を、順序付き多重集合に入れた累積和の順位差で数える](abc484_e.cpp)（[ABC484 E](https://atcoder.jp/contests/abc484/tasks/abc484_e)）
- [未定・単色・矛盾をモノイドにし、一点更新しながら区間を単色にできるか判定する](abc484_f.cpp)（[ABC484 F](https://atcoder.jp/contests/abc484/tasks/abc484_f)）
- [合計と途中の最小・最大を非可換な集約にし、1手だけ反転したときの座標範囲を求める](abc483_d.cpp)（[ABC483 D](https://atcoder.jp/contests/abc483/tasks/abc483_d)）
- [隣接交換を Fenwick 木の2回の一点更新にし、区間和を求める](abc442_d.cpp)（[ABC442 D](https://atcoder.jp/contests/abc442/tasks/abc442_d)）
- [皿の反転と表向きの皿への加算を遅延セグ木で合成し、区間の最大個数を求める](abc441_g.cpp)（[ABC441 G](https://atcoder.jp/contests/abc441/tasks/abc441_g)）
- [マスを1つずつ反転し、連続する黒い区間の個数を求める](abc411_c.cpp)（[ABC411 C](https://atcoder.jp/contests/abc411/tasks/abc411_c)）
- [Cartesian 木で区間最大値を担当する位置を決め、等差数列加算で長さ別の最大値の総和を求める](abc407_f.cpp)（[ABC407 F](https://atcoder.jp/contests/abc407/tasks/abc407_f)）
- [Union-Find の併合が失敗した辺だけを除き、森にするのに必要な削除数を数える](abc399_c.cpp)（[ABC399 C](https://atcoder.jp/contests/abc399/tasks/abc399_c)）
- [挿入を逆からたどり、Fenwick 木の境界探索で左から k 番目の空き位置を埋める](abc392_f.cpp)（[ABC392 F](https://atcoder.jp/contests/abc392/tasks/abc392_f)）
- [単調な配列を遅延セグ木で持ち、値域の両端を `max_right` で探して区間加算する](abc389_f.cpp)（[ABC389 F](https://atcoder.jp/contests/abc389/tasks/abc389_f)）
- [下のバーから順に、区間最小値で着地する行を求め、バーの幅全体に新しい高さを代入する](abc382_f.cpp)（[ABC382 F](https://atcoder.jp/contests/abc382/tasks/abc382_f)）
- [2列への区間加算を別々に処理し、対応する要素の積の区間和を求める](abc357_f.cpp)（[ABC357 F](https://atcoder.jp/contests/abc357/tasks/abc357_f)）
- [座標集合の更新と近接成分のサイズ](abc356_f.cpp)（[ABC356 F](https://atcoder.jp/contests/abc356/tasks/abc356_f)）
- [閉区間の右端を1だけ延ばし、端点だけで接する場合も含めて交差する組を数える](abc355_d.cpp)（[ABC355 D](https://atcoder.jp/contests/abc355/tasks/abc355_d)）
- [範囲更新の任意取り消しと一点最大値](abc342_g.cpp)（[ABC342 G](https://atcoder.jp/contests/abc342/tasks/abc342_g)）
- [区間反転では境界の隣接一致だけを更新し、区間内の一致数で交互列かを判定する](abc341_e.cpp)（[ABC341 E](https://atcoder.jp/contests/abc341/tasks/abc341_e)）
- [双対セグ木で1箱を空にし、全周分と余りの区間加算でボールを配る](abc340_e.cpp)（[ABC340 E](https://atcoder.jp/contests/abc340/tasks/abc340_e)）
- [Wavelet Matrix で直前の答えに依存する区間のしきい値以下の総和を求める](abc339_g.cpp)（[ABC339 G](https://atcoder.jp/contests/abc339/tasks/abc339_g)）
- [出現回数が正の値を区間集合に入れ、一点更新のたびに mex を求める](abc330_e.cpp)（[ABC330 E](https://atcoder.jp/contests/abc330/tasks/abc330_e)）
- [差分制約を順に追加し、既存の制約と矛盾しないものだけを採用する](abc328_f.cpp)（[ABC328 F](https://atcoder.jp/contests/abc328/tasks/abc328_f)）
- [多重集合の追加・削除に合わせて隣接する値の XOR を管理し、最小を読む](abc308_g.cpp)（[ABC308 G](https://atcoder.jp/contests/abc308/tasks/abc308_g)）
- [得点を1つずつ更新し、大きい方から K 個の和を求める](abc306_e.cpp)（[ABC306 E](https://atcoder.jp/contests/abc306/tasks/abc306_e)）
- [長さを固定した窓を1つずつずらし、小さい方から k 個の和を更新する](abc281_e.cpp)（[ABC281 E](https://atcoder.jp/contests/abc281/tasks/abc281_e)）
- [矩形の GCD を左上の値と、縦横の隣接差の区間 GCD に分ける](abc254_f.cpp)（[ABC254 F](https://atcoder.jp/contests/abc254/tasks/abc254_f)）
- [列への区間加算を差分の永続セグ木で記録し、最後の行代入以降の加算だけを取得する](abc253_f.cpp)（[ABC253 F](https://atcoder.jp/contests/abc253/tasks/abc253_f)）
- [重複を含む多重集合で、境界値以下・以上の k 番目の要素を探す](abc241_d.cpp)（[ABC241 D](https://atcoder.jp/contests/abc241/tasks/abc241_d)）
- [昇順・降順の区間ソートをそのまま実行し、指定の値が最後にある位置を読む](abc237_g.cpp)（[ABC237 G](https://atcoder.jp/contests/abc237/tasks/abc237_g)）
- [2点の括弧を交換し、任意の区間が正しい括弧列か判定する](abc223_f.cpp)（[ABC223 F](https://atcoder.jp/contests/abc223/tasks/abc223_f)）
- [切れ目を順序付き集合に追加し、指定位置のすぐ左右の切れ目から長さを求める](abc217_d.cpp)（[ABC217 D](https://atcoder.jp/contests/abc217/tasks/abc217_d)）
- [1 始まりの閉区間を半開区間に直し、静的な区間内の色の種類数をまとめて数える](abc174_f.cpp)（[ABC174 F](https://atcoder.jp/contests/abc174/tasks/abc174_f)）

<a name="examples-graphs"></a>

### グラフ・木

- [FunctionalGraph のジャンプで N 歩後の部屋を求め、同室になる組を数える](abc488_d.cpp)（[ABC488 D](https://atcoder.jp/contests/abc488/tasks/abc488_d)）
- [木を葉から処理し、子に任せるより安くなる辺をまとめて塗る木 DP](abc487_f.cpp)（[ABC487 F](https://atcoder.jp/contests/abc487/tasks/abc487_f)）
- [重みごとの処理前後を分け、重みが狭義増加する歩道を DAG の最長路にする](abc486_e.cpp)（[ABC486 E](https://atcoder.jp/contests/abc486/tasks/abc486_e)）
- [BFS で全頂点への到達を確かめ、入出次数の余りを最小費用流で埋めて再通過を減らす](abc486_g.cpp)（[ABC486 G](https://atcoder.jp/contests/abc486/tasks/abc486_g)）
- [異色の道路へ進む遷移を圧縮し、0-1 BFS で通る道路の最小本数を求める](abc485_e.cpp)（[ABC485 E](https://atcoder.jp/contests/abc485/tasks/abc485_e)）
- [マスを消すと別のマスも消える依存関係を辺にし、最小カットで最適な選択を求める](abc472_g.cpp)（[ABC472 G](https://atcoder.jp/contests/abc472/tasks/abc472_g)）
- [最初に習得できるスキルをすべて始点にし、多始点 BFS で習得可能なスキルを数える](abc424_c.cpp)（[ABC424 C](https://atcoder.jp/contests/abc424/tasks/abc424_c)）
- [空港を共通のハブにつなぎ、道路や空港の追加後に全都市間の最短距離を更新する](abc416_e.cpp)（[ABC416 E](https://atcoder.jp/contests/abc416/tasks/abc416_e)）
- [次数がすべて2でも、無向グラフ全体が1つの閉路かを判定する](abc404_c.cpp)（[ABC404 C](https://atcoder.jp/contests/abc404/tasks/abc404_c)）
- [階数でビルを有効化して Union-Find でつなぎ、渡れる最高階を並列二分探索する](abc394_g.cpp)（[ABC394 G](https://atcoder.jp/contests/abc394/tasks/abc394_g)）
- [配列の参照先を辺にし、各位置から K 回たどった先の値を求める](abc367_e.cpp)（[ABC367 E](https://atcoder.jp/contests/abc367/tasks/abc367_e)）
- [移動先の頂点コストを辺に足し、Dijkstra で最小コストを求める](abc362_d.cpp)（[ABC362 D](https://atcoder.jp/contests/abc362/tasks/abc362_d)）
- [全辺を往復する距離から木の直径を引き、全ての街を訪れる最短距離を求める](abc361_e.cpp)（[ABC361 E](https://atcoder.jp/contests/abc361/tasks/abc361_e)）
- [同じ値の頂点を補助木にまとめ、各辺を通るペアの数から距離和を求める](abc359_g.cpp)（[ABC359 G](https://atcoder.jp/contests/abc359/tasks/abc359_g)）
- [各頂点から到達できる頂点数を、閉路までの距離と閉路長に分ける](abc357_e.cpp)（[ABC357 E](https://atcoder.jp/contests/abc357/tasks/abc357_e)）
- [同じ重みのクリークを星形に置き換え、最小全域木の重みを求める](abc352_e.cpp)（[ABC352 E](https://atcoder.jp/contests/abc352/tasks/abc352_e)）
- [連結成分ごとに全員が友達になるまでに追加できる友達関係の数を求める](abc350_d.cpp)（[ABC350 D](https://atcoder.jp/contests/abc350/tasks/abc350_d)）
- [動的に辺が増える森を Link-Cut Tree で管理し、長さ2の経路の真ん中の頂点を求める](abc350_g.cpp)（[ABC350 G](https://atcoder.jp/contests/abc350/tasks/abc350_g)）
- [各ステージの二通りの行動を有向辺にし、Dijkstra で最短時間を求める](abc340_d.cpp)（[ABC340 D](https://atcoder.jp/contests/abc340/tasks/abc340_d)）
- [盤面をブロックカット森に変換し、各マスを取り除いたあとの連結成分数を求める](abc334_g.cpp)（[ABC334 G](https://atcoder.jp/contests/abc334/tasks/abc334_g)）
- [異なる値を割り当てたい位置同士を結び、二部彩色で0と1を割り当てられるか判定する](abc327_d.cpp)（[ABC327 D](https://atcoder.jp/contests/abc327/tasks/abc327_d)）
- [各頂点から出る辺を登録し、有向閉路を1つ頂点列として復元する](abc311_c.cpp)（[ABC311 C](https://atcoder.jp/contests/abc311/tasks/abc311_c)）
- [HLD とセグメント木で辺の重みを更新し、経路和を求める](abc294_g.cpp)（[ABC294 G](https://atcoder.jp/contests/abc294/tasks/abc294_g)）
- [名前変更を依存グラフにし、トポロジカルソートで循環がないか調べる](abc285_d.cpp)（[ABC285 D](https://atcoder.jp/contests/abc285/tasks/abc285_d)）
- [木の直径の両端を候補にして、頂点から距離 k にある点を復元する](abc267_f.cpp)（[ABC267 F](https://atcoder.jp/contests/abc267/tasks/abc267_f)）
- [強連結成分から閉路を見つけ、各閉路につき最小のコストを払う](abc256_e.cpp)（[ABC256 E](https://atcoder.jp/contests/abc256/tasks/abc256_e)）
- [辺を軽い順に併合し、木のパス上の最大辺が各頂点対に何回現れるかを数える](abc214_d.cpp)（[ABC214 D](https://atcoder.jp/contests/abc214/tasks/abc214_d)）
- [行・駒・列をそれぞれ1回まで使う配置を、頂点分割と最大流で求める](abc205_f.cpp)（[ABC205 F](https://atcoder.jp/contests/abc205/tasks/abc205_f)）
- [子ごとの順序を組合せで混ぜ、全方位木 DP で全頂点を根とする場合の数を求める](abc160_f.cpp)（[ABC160 F](https://atcoder.jp/contests/abc160/tasks/abc160_f)）
- [無向グラフの橋を列挙し、1 本取り除くと連結でなくなる辺を数える](abc075_c.cpp)（[ABC075 C](https://atcoder.jp/contests/abc075/tasks/abc075_c)）

<a name="examples-grids"></a>

### グリッド

- [二次元いもす法と矩形和を組み合わせ、雲を1つ取り除いたときに晴れるマスを数える](abc434_d.cpp)（[ABC434 D](https://atcoder.jp/contests/abc434/tasks/abc434_d)）
- [全非常口から多始点 BFS を行い、各マスの矢印を距離が1小さい隣へ向ける](abc405_d.cpp)（[ABC405 D](https://atcoder.jp/contests/abc405/tasks/abc405_d)）
- [盤面を右に90度ずつ回し、回した回数と塗り替えるマス数の和を最小化する](abc404_b.cpp)（[ABC404 B](https://atcoder.jp/contests/abc404/tasks/abc404_b)）
- [盤面から正方形を切り出し、見本と一致する左上の座標を求める](abc391_b.cpp)（[ABC391 B](https://atcoder.jp/contests/abc391/tasks/abc391_b)）
- [黒マスを囲む最小長方形を切り出し、内側に白マスがないか調べる](abc390_c.cpp)（[ABC390 C](https://atcoder.jp/contests/abc390/tasks/abc390_c)）
- [移動文字を上下左右の差分に変換し、訪れた家を重複なく数える](abc385_b.cpp)（[ABC385 B](https://atcoder.jp/contests/abc385/tasks/abc385_b)）
- [格子のすべての加湿器を始点に BFS し、距離 D 以下のマスを数える](abc383_c.cpp)（[ABC383 C](https://atcoder.jp/contests/abc383/tasks/abc383_c)）
- [行・列ごとに消えた壁を `IntervalSet` で管理](abc370_d.cpp)（[ABC370 D](https://atcoder.jp/contests/abc370/tasks/abc370_d)）
- [自由に動ける連結成分と、磁石に隣り合う終点を分けて数える](abc351_d.cpp)（[ABC351 D](https://atcoder.jp/contests/abc351/tasks/abc351_d)）
- [格子 BFS で各薬から届く場所を探し、薬同士の有向グラフに直して到達可能性を判定する](abc348_d.cpp)（[ABC348 D](https://atcoder.jp/contests/abc348/tasks/abc348_d)）
- [隣接する緑の連結成分を重複なく数え、赤いマスを1つ緑にした後の連結成分数の期待値を求める](abc334_e.cpp)（[ABC334 E](https://atcoder.jp/contests/abc334/tasks/abc334_e)）
- [周期的な盤面の矩形を、1 周期だけの二次元累積和で数える](abc331_d.cpp)（[ABC331 D](https://atcoder.jp/contests/abc331/tasks/abc331_d)）
- [斜めを含む8近傍でつながるセンサのグループ数を求める](abc325_c.cpp)（[ABC325 C](https://atcoder.jp/contests/abc325/tasks/abc325_c)）
- [各ピースを回転・移動して盤面を埋められるか判定する。裏返しは許さない](abc322_d.cpp)（[ABC322 D](https://atcoder.jp/contests/abc322/tasks/abc322_d)）
- [外側の余白を取り除き、90度ずつ回転して2つの図形が一致するか調べる](abc218_c.cpp)（[ABC218 C](https://atcoder.jp/contests/abc218/tasks/abc218_c)）
- [しきい値より大きいマスを二次元累積和で数え、正方形の中央値の最小値を二分探索する](abc203_d.cpp)（[ABC203 D](https://atcoder.jp/contests/abc203/tasks/abc203_d)）
- [移動先のコストを指定する格子 Dijkstra で、制限時間に間に合う最大の壁コストを二分探索する](abc020_c.cpp)（[ABC020 C](https://atcoder.jp/contests/abc020/tasks/abc020_c)）

<a name="examples-sequences"></a>

### 列・DP

- [平均がしきい値未満の区間数を累積和の転倒数で数え、答えを整数二分探索する](abc488_e.cpp)（[ABC488 E](https://atcoder.jp/contests/abc488/tasks/abc488_e)）
- [容量が20億でも、重さが1〜3に限られることを利用して個数制限付きナップサックを解く](abc442_g.cpp)（[ABC442 G](https://atcoder.jp/contests/abc442/tasks/abc442_g)）
- [先頭の数字を桁 DP の状態に持ち、それ以降の桁がすべて小さい整数を数える](abc387_c.cpp)（[ABC387 C](https://atcoder.jp/contests/abc387/tasks/abc387_c)）
- [開始位置の偶奇ごとに同値ペアを1要素とみなし、異なる値が続く最長区間を尺取りで求める](abc381_d.cpp)（[ABC381 D](https://atcoder.jp/contests/abc381/tasks/abc381_d)）
- [部署の部分集合ごとの人数を全列挙し、2組のうち多い方の人数を最小化する](abc374_c.cpp)（[ABC374 C](https://atcoder.jp/contests/abc374/tasks/abc374_c)）
- [コインを行順に並べ、列の最長非減少部分列を復元して最適な移動経路を作る](abc369_f.cpp)（[ABC369 F](https://atcoder.jp/contests/abc369/tasks/abc369_f)）
- [少なくとも1つの最長増加部分列（LIS）に使える添字を列挙する](abc354_f.cpp)（[ABC354 F](https://atcoder.jp/contests/abc354/tasks/abc354_f)）
- [追加・削除できる部分和の数え上げ](abc321_f.cpp)（[ABC321 F](https://atcoder.jp/contests/abc321/tasks/abc321_f)）
- [行ごとに整列し、行をまたぐ転倒数として順位和の増分をまとめて数える](abc306_f.cpp)（[ABC306 F](https://atcoder.jp/contests/abc306/tasks/abc306_f)）
- [各カードの小さい面を基準にし、差分の部分和から表裏の選び方を復元する](abc271_d.cpp)（[ABC271 D](https://atcoder.jp/contests/abc271/tasks/abc271_d)）
- [左端を L、右端を R に置き換えたときの最小和を、空区間を許す接頭辞 DP で求める](abc263_d.cpp)（[ABC263 D](https://atcoder.jp/contests/abc263/tasks/abc263_d)）
- [重なる区間や端点が接する区間をまとめ、和集合を最小個数の半開区間で表す](abc256_d.cpp)（[ABC256 D](https://atcoder.jp/contests/abc256/tasks/abc256_d)）
- [アメの個数の余りを状態にして、重み付きダブリングで K 回分の増加量を合計する](abc241_e.cpp)（[ABC241 E](https://atcoder.jp/contests/abc241/tasks/abc241_e)）
- [負の数や0を含む列で、和がちょうど K の空でない連続部分列を数える](abc233_d.cpp)（[ABC233 D](https://atcoder.jp/contests/abc233/tasks/abc233_d)）
- [番号順にお菓子を均等に分配し、各人の個数を入力順に戻す](abc208_c.cpp)（[ABC208 C](https://atcoder.jp/contests/abc208/tasks/abc208_c)）
- [負の値も含む列から、隣接しない位置をちょうど ⌊N/2⌋ 個選んで和を最大化する](abc162_f.cpp)（[ABC162 F](https://atcoder.jp/contests/abc162/tasks/abc162_f)）
- [品物数・重さ・価値の上限に応じて、半分全列挙と2種類のナップサックDPを使い分ける](abc032_d.cpp)（[ABC032 D](https://atcoder.jp/contests/abc032/tasks/abc032_d)）

<a name="examples-math"></a>

### 数学

- [Stern–Brocot 木で平方根を有理数に近似し、床関数の総和に帰着する](abc488_g.cpp)（[ABC488 G](https://atcoder.jp/contests/abc488/tasks/abc488_g)）
- [9が並ぶ整数を 10 の累乗 − 1 とみなし、乗法位数で除外する桁数を飛ばす](abc487_e.cpp)（[ABC487 E](https://atcoder.jp/contests/abc487/tasks/abc487_e)）
- [上位の人が重なる人数で場合分けし、組合せを使って条件付き期待値を合計する](abc483_g.cpp)（[ABC483 G](https://atcoder.jp/contests/abc483/tasks/abc483_g)）
- [整数 k 乗根と区間篩で素数べきを数え、最小公倍数の種類数を求める](abc412_e.cpp)（[ABC412 E](https://atcoder.jp/contests/abc412/tasks/abc412_e)）
- [素因数がちょうど2種類の整数を篩で選び、その平方から指定値以下の最大値を探す](abc400_e.cpp)（[ABC400 E](https://atcoder.jp/contests/abc400/tasks/abc400_e)）
- [倍数ゼータ変換で倍数の個数を数え、各要素を含む K 個の GCD を最大化する](abc393_e.cpp)（[ABC393 E](https://atcoder.jp/contests/abc393/tasks/abc393_e)）
- [集合を表す多項式を自己畳み込みし、等差数列になる三つ組の両端を数える](abc392_g.cpp)（[ABC392 G](https://atcoder.jp/contests/abc392/tasks/abc392_g)）
- [GF(2) の解空間の基底を各ビットに割り当て、隣接頂点の XOR が0になる正整数を構成する](abc366_g.cpp)（[ABC366 G](https://atcoder.jp/contests/abc366/tasks/abc366_g)）
- [同じ完全累乗数を重複なく数え、別扱いの 1 を加える](abc361_f.cpp)（[ABC361 F](https://atcoder.jp/contests/abc361/tasks/abc361_f)）
- [各文字の使用回数に上限がある文字列を、逆階乗を係数にした多項式の積で数える](abc358_e.cpp)（[ABC358 E](https://atcoder.jp/contests/abc358/tasks/abc358_e)）
- [初項・末項・公差を指定し、両端を含む等差数列を順に列挙する](abc340_a.cpp)（[ABC340 A](https://atcoder.jp/contests/abc340/tasks/abc340_a)）
- [閉区間に入る等間隔の木を、負の商にも対応する切り上げ・切り捨てで数える](abc334_b.cpp)（[ABC334 B](https://atcoder.jp/contests/abc334/tasks/abc334_b)）
- [変数を1つ固定し、残る2変数の一次不定方程式の解を長方形内で数える](abc315_g.cpp)（[ABC315 G](https://atcoder.jp/contests/abc315/tasks/abc315_g)）
- [等比数列の和を行列累乗で求め、合成数の法でも逆元なしで計算する](abc293_e.cpp)（[ABC293 E](https://atcoder.jp/contests/abc293/tasks/abc293_e)）
- [XOR 基底を使い、部分列の XOR として作れる値を小さい順に指定範囲だけ列挙する](abc283_g.cpp)（[ABC283 G](https://atcoder.jp/contests/abc283/tasks/abc283_g)）
- [素因数分解し、階乗に必要な各素数の指数がそろう最小の n を求める](abc280_d.cpp)（[ABC280 D](https://atcoder.jp/contests/abc280/tasks/abc280_d)）
- [一次漸化式を等比数列に帰着し、離散対数で初めて目標に到達する回数を求める](abc270_g.cpp)（[ABC270 G](https://atcoder.jp/contests/abc270/tasks/abc270_g)）
- [整数の立方根で素数の探索範囲を絞り、p < q かつ p q³ ≤ N の組を数える](abc250_d.cpp)（[ABC250 D](https://atcoder.jp/contests/abc250/tasks/abc250_d)）
- [各位置の上限を半開区間に直し、上下限を満たす広義単調増加列の個数を求める](abc222_d.cpp)（[ABC222 D](https://atcoder.jp/contests/abc222/tasks/abc222_d)）
- [2 つの周期の区間が初めて重なる時刻を、中国剰余定理（CRT）で求める](abc193_e.cpp)（[ABC193 E](https://atcoder.jp/contests/abc193/tasks/abc193_e)）
- [円環上の移動を一次合同式にし、最小の移動回数と解なしを求める](abc186_e.cpp)（[ABC186 E](https://atcoder.jp/contests/abc186/tasks/abc186_e)）
- [約数の寄与を、整数除算の商が同じ区間ごとにまとめて足す](abc172_d.cpp)（[ABC172 D](https://atcoder.jp/contests/abc172/tasks/abc172_d)）
- [2種類の移動回数を座標から逆算し、移動の順序を組合せで数える](abc145_d.cpp)（[ABC145 D](https://atcoder.jp/contests/abc145/tasks/abc145_d)）

<a name="examples-strings"></a>

### 文字列

- [最長共通接頭辞で一致範囲を飛ばし、ちょうど1か所だけ異なる隣接区間の組を数える](abc485_g.cpp)（[ABC485 G](https://atcoder.jp/contests/abc485/tasks/abc485_g)）
- [2文字ずつ伏せて近い文字列を集計し、同じ組の重複を補正する](abc483_e.cpp)（[ABC483 E](https://atcoder.jp/contests/abc483/tasks/abc483_e)）
- [全区間から T を部分列として含む区間を引き、含まない部分文字列を数える](abc452_d.cpp)（[ABC452 D](https://atcoder.jp/contests/abc452/tasks/abc452_d)）
- [文字列を2回つなぎ、KMP で最初の一致位置を探して左シフトの最小回数を求める](abc430_e.cpp)（[ABC430 E](https://atcoder.jp/contests/abc430/tasks/abc430_e)）
- [Aho–Corasick で一度に検出した語を集合に加え、全単語を含む文字列を DP で数える](abc419_f.cpp)（[ABC419 F](https://atcoder.jp/contests/abc419/tasks/abc419_f)）
- [最長の回文接尾辞を見つけ、末尾に最小限の文字を足して回文を作る](abc398_f.cpp)（[ABC398 F](https://atcoder.jp/contests/abc398/tasks/abc398_f)）
- [Trie の各接頭辞に過去の最短の残り長を持ち、末尾の削除・追加の最小回数を求める](abc377_g.cpp)（[ABC377 G](https://atcoder.jp/contests/abc377/tasks/abc377_g)）
- [接尾辞配列からパターンの出現区間を求め、重なる出現も数える](abc362_g.cpp)（[ABC362 G](https://atcoder.jp/contests/abc362/tasks/abc362_g)）
- [Trie で同じ接頭辞を持つペアの数を深さごとに足す](abc353_e.cpp)（[ABC353 E](https://atcoder.jp/contests/abc353/tasks/abc353_e)）
- [空港コードが元の文字列の部分列かを判定し、末尾が X の場合はそれを除いた候補も調べる](abc349_c.cpp)（[ABC349 C](https://atcoder.jp/contests/abc349/tasks/abc349_c)）
- [最長の回文となる連続部分文字列の区間を求め、その長さを出力する](abc320_b.cpp)（[ABC320 B](https://atcoder.jp/contests/abc320/tasks/abc320_b)）
- [Aho–Corasick の禁止状態を除いた遷移を行列累乗し、長さが巨大な文字列を数える](abc305_g.cpp)（[ABC305 G](https://atcoder.jp/contests/abc305/tasks/abc305_g)）
- [ローリングハッシュで中間を切り取った文字列と、その区間を反転した文字列を比較する](abc284_f.cpp)（[ABC284 F](https://atcoder.jp/contests/abc284/tasks/abc284_f)）
- [2つの文字列の巡回シフトを接尾辞配列で比較し、辞書順で小さいか等しい組を数える](abc272_f.cpp)（[ABC272 F](https://atcoder.jp/contests/abc272/tasks/abc272_f)）
- [Trie で順位関係が確定する接頭辞を数え、残りは確率 1/2 として期待順位を求める](abc268_g.cpp)（[ABC268 G](https://atcoder.jp/contests/abc268/tasks/abc268_g)）
- [文字の大小関係を反転し、巡回シフトの辞書順最小と最大を同じ手順で求める](abc223_b.cpp)（[ABC223 B](https://atcoder.jp/contests/abc223/tasks/abc223_b)）
- [隣接 XOR で全体への XOR を消し、Z アルゴリズムで巡回シフトを照合する](abc150_f.cpp)（[ABC150 F](https://atcoder.jp/contests/abc150/tasks/abc150_f)）
- [次の文字の位置を部分列索引で探し、足りなければ元の文字列を次の周まで進める](abc138_e.cpp)（[ABC138 E](https://atcoder.jp/contests/abc138/tasks/abc138_e)）
- [周期列上の一致位置を KMP で探し、Union-Find で連鎖と閉路を区別する](abc135_f.cpp)（[ABC135 F](https://atcoder.jp/contests/abc135/tasks/abc135_f)）

<a name="examples-geometry"></a>

### 幾何

- [偏角順に並べ、180度未満の区間を尺取りで伸ばして片側に入る星の最大数を求める](abc481_e.cpp)（[ABC481 E](https://atcoder.jp/contests/abc481/tasks/abc481_e)）
- [添字の区間を左右に分け、ミンコフスキー和で内分点の凸包を求めて面積を既約分数で出力する](abc478_g.cpp)（[ABC478 G](https://atcoder.jp/contests/abc478/tasks/abc478_g)）
- [2円の円周に共有点があるかを判定する（接する場合と一致する場合も含む）](abc460_b.cpp)（[ABC460 B](https://atcoder.jp/contests/abc460/tasks/abc460_b)）
- [偏角順に同じ向きの点をまとめ、時計回りの区間に含まれる点を数える](abc442_e.cpp)（[ABC442 E](https://atcoder.jp/contests/abc442/tasks/abc442_e)）
- [各頂点から出る2辺の内積で、直角三角形かを判定する](abc362_b.cpp)（[ABC362 B](https://atcoder.jp/contests/abc362/tasks/abc362_b)）
- [斜め移動の距離を座標変換でマンハッタン距離に直し、偶奇別に点対の総和を求める](abc351_e.cpp)（[ABC351 E](https://atcoder.jp/contests/abc351/tasks/abc351_e)）
- [1枚以上の長方形に覆われる面積を、重なりを二重に数えずに求める](abc318_b.cpp)（[ABC318 B](https://atcoder.jp/contests/abc318/tasks/abc318_b)）
- [凸多角形の内側・辺上・外側を、点ごとに二分探索で判定する](abc296_g.cpp)（[ABC296 G](https://atcoder.jp/contests/abc296/tasks/abc296_g)）
- [頂点を周順のまま渡し、四角形の内角がすべて180度未満かを判定する](abc266_c.cpp)（[ABC266 C](https://atcoder.jp/contests/abc266/tasks/abc266_c)）
- [接する円周同士を Union-Find で結び、2 点間を円周だけで移動できるか判定する](abc259_d.cpp)（[ABC259 D](https://atcoder.jp/contests/abc259/tasks/abc259_d)）
- [平行移動量の凸包から各辺の条件が最も厳しくなる移動を選び、全ての多角形に含まれるか判定する](abc251_g.cpp)（[ABC251 G](https://atcoder.jp/contests/abc251/tasks/abc251_g)）
- [2点を通る直線を正規化し、同じ直線を作る点対の数から K 点以上を通る直線を数える](abc248_e.cpp)（[ABC248 E](https://atcoder.jp/contests/abc248/tasks/abc248_e)）
- [最遠点対の添字を取得し、距離の二乗の平方根は最後に一度だけ計算する](abc234_b.cpp)（[ABC234 B](https://atcoder.jp/contests/abc234/tasks/abc234_b)）
- [点を順に追加し、2点間のマンハッタン距離の最大値を求める](abc178_e.cpp)（[ABC178 E](https://atcoder.jp/contests/abc178/tasks/abc178_e)）
- [点集合を覆う最小の円の半径を求める](abc151_f.cpp)（[ABC151 F](https://atcoder.jp/contests/abc151/tasks/abc151_f)）

## 補足

ABC294 G の辺更新と経路和の組み立て方は、[グラフの使用例](../../docs/graphs.md#example-hld-edge-path-sum)も参照してください。

ABC370 D では、問い合わせ位置がすでに消えていれば `find` でそれを含む最大の消去区間 `[l, r)` を得ます。区間の直外側の `l-1` と `r` が、範囲内にある場合の最寄りの壁です。壁を消すたびに行・列の両方を更新します。
