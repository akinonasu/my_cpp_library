# AtCoder の使用例

各プログラムは公開ヘッダを直接読み込み、問題の標準入出力で動きます。以下のコマンドは独自に作った小ケースで、実際の入出力まで確認します。AtCoder に提出する処理はありません。

```sh
bash tests/atcoder/run_examples.sh
```

| 問題 | 使用例 | ポイント |
|---|---|---|
| [ABC294 G](https://atcoder.jp/contests/abc294/tasks/abc294_g) | [abc294_g.cpp](abc294_g.cpp) | HLD とセグメント木で辺の重みを更新し、経路和を求める |
| [ABC321 F](https://atcoder.jp/contests/abc321/tasks/abc321_f) | [abc321_f.cpp](abc321_f.cpp) | 追加・削除できる部分和の数え上げ |
| [ABC339 G](https://atcoder.jp/contests/abc339/tasks/abc339_g) | [abc339_g.cpp](abc339_g.cpp) | Wavelet Matrix で直前の答えに依存する区間のしきい値以下の総和を求める |
| [ABC342 G](https://atcoder.jp/contests/abc342/tasks/abc342_g) | [abc342_g.cpp](abc342_g.cpp) | 範囲更新の任意取り消しと一点最大値 |
| [ABC356 F](https://atcoder.jp/contests/abc356/tasks/abc356_f) | [abc356_f.cpp](abc356_f.cpp) | 座標集合の更新と近接成分のサイズ |
| [ABC370 D](https://atcoder.jp/contests/abc370/tasks/abc370_d) | [abc370_d.cpp](abc370_d.cpp) | 行・列ごとに消えた壁を `IntervalSet` で管理 |

ABC294 G で使う HLD の構築は再帰 DFS です。深い木でのスタック容量については[グラフの使用例](../../docs/graphs.md#example-hld-edge-path-sum)を参照してください。

ABC370 D では、問い合わせ位置がすでに消えていれば `find` でそれを含む最大の消去区間 `[l, r)` を得ます。区間の直外側の `l-1` と `r` が、範囲内にある場合の最寄りの壁です。壁を消すたびに行・列の両方を更新します。
