# Library Checker の検証

**[全256問の検証結果・Fastest比を見る](coverage.md)**

全問 AC。検証用 C++ を 249 問に収録し、残り 7 問は過去 AC の提出を掲載しています。

## カテゴリから探す

- データ構造・グラフ：[データ構造（43）](coverage.md#lc-data-structure) · [グラフ（36）](coverage.md#lc-graph) · [木（20）](coverage.md#lc-tree)
- 代数・数え上げ：[数論（22）](coverage.md#lc-number-theory) · [多項式（26）](coverage.md#lc-polynomial) · [畳み込み（15）](coverage.md#lc-convolution) · [集合冪級数（4）](coverage.md#lc-set-power-series) · [数え上げ（18）](coverage.md#lc-combinatorics) · [線形代数（17）](coverage.md#lc-linear-algebra) · [多倍長整数（6）](coverage.md#lc-big-integer)
- そのほか：[サンプル（3）](coverage.md#lc-sample) · [文字列（11）](coverage.md#lc-string) · [幾何（8）](coverage.md#lc-geometry) · [その他（7）](coverage.md#lc-other) · [カテゴリ未掲載（20）](coverage.md#lc-uncategorized)

速度比較（2026-12-23 JST）：倍率の中央値は **3.88×**。比較可能な 256 問のうち 55 問が上位20件平均の2倍以内です。

## ビルド方法

リポジトリのルートで実行します。各問題の C++ は既存の公開ヘッダを優先し、提出時に必要なヘッダを展開しています。

```sh
g++ -std=c++23 -O2 -I. tests/library_checker/range_kth_smallest.cpp -o check
```

Bipartite Matching は `MaxFlow` への帰着で検証しています。一般グラフの最大流を直接検証した結果ではありません。

## 過去の AC（検証用ソース未収録）

この 7 問は回帰テストのみ収録し、全問表のソース欄は「未収録」としています。元の提出はこちら：

[FPS Inverse](https://judge.yosupo.jp/submission/423873) · [FPS Log](https://judge.yosupo.jp/submission/423874) · [FPS Exp](https://judge.yosupo.jp/submission/423875) · [FPS Power](https://judge.yosupo.jp/submission/423876) · [FPS Square Root](https://judge.yosupo.jp/submission/423877) · [Find Linear Recurrence](https://judge.yosupo.jp/submission/423898) · [K-th Term of Linearly Recurrent Sequence](https://judge.yosupo.jp/submission/423899)
