# AtCoder の使用例

各プログラムは公開ヘッダを直接読み込み、問題の標準入出力で動きます。以下のコマンドは独自に作った小ケースで、実際の入出力まで確認します。AtCoder に提出する処理はありません。用途やヘッダ名から探すなら[ヘッダ・機能一覧](../../docs/library-index.md)から直接コードを開けます。

```sh
bash tests/atcoder/run_examples.sh
```

| 問題 | 使用例 | ポイント |
|---|---|---|
| [ABC032 D](https://atcoder.jp/contests/abc032/tasks/abc032_d) | [abc032_d.cpp](abc032_d.cpp) | 品物数・重さ・価値の上限に応じて、半分全列挙と2種類のナップサックDPを使い分ける |
| [ABC172 D](https://atcoder.jp/contests/abc172/tasks/abc172_d) | [abc172_d.cpp](abc172_d.cpp) | 約数の寄与を、整数除算の商が同じ区間ごとにまとめて足す |
| [ABC186 E](https://atcoder.jp/contests/abc186/tasks/abc186_e) | [abc186_e.cpp](abc186_e.cpp) | 円環上の移動を一次合同式にし、最小の移動回数と解なしを求める |
| [ABC223 F](https://atcoder.jp/contests/abc223/tasks/abc223_f) | [abc223_f.cpp](abc223_f.cpp) | 2点の括弧を交換し、任意の区間が正しい括弧列か判定する |
| [ABC259 D](https://atcoder.jp/contests/abc259/tasks/abc259_d) | [abc259_d.cpp](abc259_d.cpp) | 接する円周同士を Union-Find で結び、2 点間を円周だけで移動できるか判定する |
| [ABC267 F](https://atcoder.jp/contests/abc267/tasks/abc267_f) | [abc267_f.cpp](abc267_f.cpp) | 木の直径の両端を候補にして、頂点から距離 k にある点を復元する |
| [ABC280 D](https://atcoder.jp/contests/abc280/tasks/abc280_d) | [abc280_d.cpp](abc280_d.cpp) | 素因数分解し、階乗に必要な各素数の指数がそろう最小の n を求める |
| [ABC294 G](https://atcoder.jp/contests/abc294/tasks/abc294_g) | [abc294_g.cpp](abc294_g.cpp) | HLD とセグメント木で辺の重みを更新し、経路和を求める |
| [ABC296 G](https://atcoder.jp/contests/abc296/tasks/abc296_g) | [abc296_g.cpp](abc296_g.cpp) | 凸多角形の内側・辺上・外側を、点ごとに二分探索で判定する |
| [ABC305 G](https://atcoder.jp/contests/abc305/tasks/abc305_g) | [abc305_g.cpp](abc305_g.cpp) | Aho–Corasick の禁止状態を除いた遷移を行列累乗し、長さが巨大な文字列を数える |
| [ABC308 G](https://atcoder.jp/contests/abc308/tasks/abc308_g) | [abc308_g.cpp](abc308_g.cpp) | 多重集合の追加・削除に合わせて隣接する値の XOR を管理し、最小を読む |
| [ABC321 F](https://atcoder.jp/contests/abc321/tasks/abc321_f) | [abc321_f.cpp](abc321_f.cpp) | 追加・削除できる部分和の数え上げ |
| [ABC328 F](https://atcoder.jp/contests/abc328/tasks/abc328_f) | [abc328_f.cpp](abc328_f.cpp) | 差分制約を順に追加し、既存の制約と矛盾しないものだけを採用する |
| [ABC331 D](https://atcoder.jp/contests/abc331/tasks/abc331_d) | [abc331_d.cpp](abc331_d.cpp) | 周期的な盤面の矩形を、1 周期だけの二次元累積和で数える |
| [ABC339 G](https://atcoder.jp/contests/abc339/tasks/abc339_g) | [abc339_g.cpp](abc339_g.cpp) | Wavelet Matrix で直前の答えに依存する区間のしきい値以下の総和を求める |
| [ABC342 G](https://atcoder.jp/contests/abc342/tasks/abc342_g) | [abc342_g.cpp](abc342_g.cpp) | 範囲更新の任意取り消しと一点最大値 |
| [ABC351 D](https://atcoder.jp/contests/abc351/tasks/abc351_d) | [abc351_d.cpp](abc351_d.cpp) | 自由に動ける連結成分と、磁石に隣り合う終点を分けて数える |
| [ABC353 E](https://atcoder.jp/contests/abc353/tasks/abc353_e) | [abc353_e.cpp](abc353_e.cpp) | Trie で同じ接頭辞を持つペアの数を深さごとに足す |
| [ABC354 F](https://atcoder.jp/contests/abc354/tasks/abc354_f) | [abc354_f.cpp](abc354_f.cpp) | 少なくとも1つの最長増加部分列（LIS）に使える添字を列挙する |
| [ABC356 F](https://atcoder.jp/contests/abc356/tasks/abc356_f) | [abc356_f.cpp](abc356_f.cpp) | 座標集合の更新と近接成分のサイズ |
| [ABC357 E](https://atcoder.jp/contests/abc357/tasks/abc357_e) | [abc357_e.cpp](abc357_e.cpp) | 各頂点から到達できる頂点数を、閉路までの距離と閉路長に分ける |
| [ABC358 E](https://atcoder.jp/contests/abc358/tasks/abc358_e) | [abc358_e.cpp](abc358_e.cpp) | 各文字の使用回数に上限がある文字列を、逆階乗を係数にした多項式の積で数える |
| [ABC359 G](https://atcoder.jp/contests/abc359/tasks/abc359_g) | [abc359_g.cpp](abc359_g.cpp) | 同じ値の頂点を補助木にまとめ、各辺を通るペアの数から距離和を求める |
| [ABC362 D](https://atcoder.jp/contests/abc362/tasks/abc362_d) | [abc362_d.cpp](abc362_d.cpp) | 移動先の頂点コストを辺に足し、Dijkstra で最小コストを求める |
| [ABC362 G](https://atcoder.jp/contests/abc362/tasks/abc362_g) | [abc362_g.cpp](abc362_g.cpp) | 接尾辞配列からパターンの出現区間を求め、重なる出現も数える |
| [ABC370 D](https://atcoder.jp/contests/abc370/tasks/abc370_d) | [abc370_d.cpp](abc370_d.cpp) | 行・列ごとに消えた壁を `IntervalSet` で管理 |
| [ABC389 F](https://atcoder.jp/contests/abc389/tasks/abc389_f) | [abc389_f.cpp](abc389_f.cpp) | 単調な配列を遅延セグ木で持ち、値域の両端を `max_right` で探して区間加算する |
| [ABC398 F](https://atcoder.jp/contests/abc398/tasks/abc398_f) | [abc398_f.cpp](abc398_f.cpp) | 最長の回文接尾辞を見つけ、末尾に最小限の文字を足して回文を作る |

ABC294 G の辺更新と経路和の組み立て方は、[グラフの使用例](../../docs/graphs.md#example-hld-edge-path-sum)も参照してください。

ABC370 D では、問い合わせ位置がすでに消えていれば `find` でそれを含む最大の消去区間 `[l, r)` を得ます。区間の直外側の `l-1` と `r` が、範囲内にある場合の最寄りの壁です。壁を消すたびに行・列の両方を更新します。
