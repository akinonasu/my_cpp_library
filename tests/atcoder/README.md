# AtCoder の使用例

各プログラムは公開ヘッダを直接読み込み、問題の標準入出力で動きます。以下のコマンドは独自に作った小ケースで、実際の入出力まで確認します。AtCoder に提出する処理はありません。

```sh
bash tests/atcoder/run_examples.sh
```

| 問題 | 使用例 | ポイント |
|---|---|---|
| [ABC321 F](https://atcoder.jp/contests/abc321/tasks/abc321_f) | [abc321_f.cpp](abc321_f.cpp) | 追加・削除できる部分和の数え上げ |
| [ABC342 G](https://atcoder.jp/contests/abc342/tasks/abc342_g) | [abc342_g.cpp](abc342_g.cpp) | 範囲更新の任意取り消しと一点最大値 |
| [ABC356 F](https://atcoder.jp/contests/abc356/tasks/abc356_f) | [abc356_f.cpp](abc356_f.cpp) | 座標集合の更新と近接成分のサイズ |
| [ABC370 D](https://atcoder.jp/contests/abc370/tasks/abc370_d) | [abc370_d.cpp](abc370_d.cpp) | 行・列ごとに消えた壁を `IntervalSet` で管理 |

ABC370 D では、問い合わせ位置がすでに消えていれば `find` でそれを含む最大の消去区間 `[l, r)` を得ます。区間の直外側の `l-1` と `r` が、範囲内にある場合の最寄りの壁です。壁を消すたびに行・列の両方を更新します。
