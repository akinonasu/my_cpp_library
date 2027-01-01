# ABC491向け予想問題（独自6問）

2027年1月2日 21:00 JST 開始予定の ABC491 のコンテスト前に作成した独自練習問題です。公式の未公開問題、第三者の提出・解説は参照していません。実際の出題を予言するものではなく、点数は推定です。

| 問題 | 想定配点 | ヒント・解説 | 単体解答 | ライブラリ版 |
|---|---:|---|---|---|
| [E1 二人組の待ち時間](pair_waiting/README.md) | 450 | [解説](pair_waiting/editorial.md) | [solution.cpp](pair_waiting/solution.cpp) | — |
| [E2 環状アーケードの照明](circular_lights/README.md) | 450〜500（500寄り） | [解説](circular_lights/editorial.md) | [solution.cpp](circular_lights/solution.cpp) | — |
| [F1 消えかけたGCD表](gcd_records/README.md) | 500 | [解説](gcd_records/editorial.md) | [solution.cpp](gcd_records/solution.cpp) | [main.cpp](gcd_records/main.cpp) |
| [F2 海岸線の快速](coastal_express/README.md) | 500〜525 | [解説](coastal_express/editorial.md) | [solution.cpp](coastal_express/solution.cpp) | [main.cpp](coastal_express/main.cpp) |
| [G1 一日だけの近道](one_day_shortcut/README.md) | 600〜625 | [解説](one_day_shortcut/editorial.md) | [solution.cpp](one_day_shortcut/solution.cpp) | [main.cpp](one_day_shortcut/main.cpp) |
| [G2 山を照らすフィルタ](xor_mountain/README.md) | 625 | [解説](xor_mountain/editorial.md) | [solution.cpp](xor_mountain/solution.cpp) | — |

問題文と解説を分けています。最初は E1 を優先し、続けて E2 や F1 に挑戦してください。ライブラリ版の F1 は `lcm_at_most`、F2 は `FenwickTree`、G1 は `Tree` を利用します。それ以外は標準ライブラリだけで短く書けるため単体版のみです。

## 検証・実行

リポジトリルートで:

```sh
g++ -std=c++23 -O2 math/predictions/abc491/gcd_records/solution.cpp -o /tmp/prediction
g++ -std=c++23 -O2 -I. math/predictions/abc491/gcd_records/main.cpp -o /tmp/prediction_lib
bash math/predictions/abc491/test.sh
bash math/predictions/abc491/test.sh --random
```

`test.sh` は通常・LOCAL・UBSanで各サンプルを照合します。`--random` では Python 3 を使用し、小規模の独立オラクルと最大制約の境界ケースも照合します。

## 出典と利用

作問の参考: [ABC491公式告知](https://atcoder.jp/posts/abc491_en)、[ABC476](https://atcoder.jp/posts/abc476_ja)、[ABC465](https://atcoder.jp/posts/abc465_ja)、[ABC468](https://atcoder.jp/posts/abc468_ja)。writerの担当問題やジャンルは未確定です。GPT-6.2 Astra Ultra 6体で独立作問と相互確認を行いました。

[AtCoderの生成AIルール（20261014版）](https://info.atcoder.jp/entry/llm-rules-ja) に従い、コンテスト中に事前作成のAI生成コードを利用する場合は、開始前から公開されていたことと内容が確認できる固定URLを提出コードに記載してください。実際の問題への適用・変更・提出は本人が行い、コンテスト中は生成AIを使わないでください。各ソースの先頭にも出典のパスを記載しています。
