# ABC490向けの予想問題：floor sum 系

ABC490（2026年12月26日 21:00 JST 開始予定）に向けた、独自の練習問題です。実際の出題内容を知っているわけではありません。未公開問題・他人の提出や解説は参照していません。予想が当たるかどうかにかかわらず、同じ変形を別の問題に使えることを目指しています。

| 問題 | 着眼点 | ライブラリで書く解法 | 単体でビルドできる解法 |
|---|---|---|---|
| [巨大な剰余列の転倒数](modular_inversions/README.md) | 剰余の大小を床関数の差に変える | [main.cpp](modular_inversions/main.cpp) | [solution.cpp](modular_inversions/solution.cpp) |
| [2つの周期ゲート](periodic_gates/README.md) | 合同式で候補を列挙せず絞り、剰余条件を数える | [main.cpp](periodic_gates/main.cpp) | [solution.cpp](periodic_gates/solution.cpp) |
| [2種類のパックで作れる第K番目の合計](kth_pack_sum/README.md) | 表し方を一意にし、格子点を数えて二分探索 | [main.cpp](kth_pack_sum/main.cpp) | [solution.cpp](kth_pack_sum/solution.cpp) |
| [壊れた周回ログ](clock_log/README.md) | 1ビットまでの近似一致を開始位相の区間に変換する | [main.cpp](clock_log/main.cpp) | [solution.cpp](clock_log/solution.cpp) |
| [対岸の電波塔](radio_towers/README.md) | 1本の休止で変化する最近傍の縦帯だけ数え直す | [main.cpp](radio_towers/main.cpp) | [solution.cpp](radio_towers/solution.cpp) |
| [円環の給水所](circular_water/README.md) | 距離を区間ごとに一次式に分け、剰余の個数と総和を使う | [main.cpp](circular_water/main.cpp) | [solution.cpp](circular_water/solution.cpp) |

## 見分け方

- 一次式を割った商の総和 → `floor_sum(n,m,a,b)`
- 剰余が指定範囲に入る個数 → `count_mod_less(n,m,a,b,r)-count_mod_less(n,m,a,b,l)`
- 床関数に添字を掛けて集計、または二乗和 → `floor_sum_moments(n,m,a,b)`

区間の共通部分や、最近傍が変わる境界、中点での距離の区分など、最初に問題をこれらの形に直すことが鍵になります。

いずれも `0 <= i < n` を数えます。`floor_sum` の答えは `long` に収まる必要があり、`floor_sum_moments` の各結果は符号付き128bitです。

## 練習方法・コンテスト中に利用する場合

各 `main.cpp` はリポジトリルートから `g++ -std=c++23 -O2 -I.` でビルドできます。`solution.cpp` は同じコードと使用する自作ライブラリを結合した単体版で、外部のローカルヘッダは不要です。公式の問題・入出力に合わせて自分で適用する必要があります。

[AtCoderの現行生成AIルール（20261014版）](https://info.atcoder.jp/entry/llm-rules-ja) に従い、コンテスト開始前に公開され、第三者が公開日時と内容を確認できるコードを利用する場合は、提出コードに参照URLを添付してください。単体版にもリポジトリURLをコメントとして記載しています。実際の問題に合うかの判断、修正、提出は本人が行い、コンテスト中の生成AIによる解法作成・修正・デバッグは行わないでください。このフォルダは公式問題の解答ではありません。

```sh
g++ -std=c++23 -O2 math/predictions/abc490/modular_inversions/solution.cpp -o /tmp/prediction
```

ライブラリ版・単体版のサンプル検証：`bash math/predictions/abc490/test.sh`（通常・LOCAL・UBSan）。
