# 競技プログラミング用 C++23 ライブラリ

## よく探す機能

**操作から選ぶ**
- 配列・盤面：[区間の和・最小値・更新](docs/library-index.md#ds-range) / [矩形の中を集計](docs/library-index.md#ds-rectangle) / [種類数・mex・転倒数](docs/library-index.md#seq-query)
- グラフ：[同じ組の頂点を調べる（Union-Find）](docs/library-index.md#ds-unionfind) / [最短路](docs/library-index.md#graph-distance) / [強連結成分](docs/library-index.md#graph-components) / [木のパス](docs/library-index.md#graph-trees) / [最大流](docs/library-index.md#graph-flow) / [格子の最短路](docs/library-index.md#section-grid-graph)
- 数え上げ：[部分和・LIS・桁 DP](docs/library-index.md#section-sequences) / [組合せ](docs/library-index.md#math-count) / [素数・約数](docs/library-index.md#math-primes) / [FPS](docs/library-index.md#math-polynomial)

**[型・関数名から探す（全索引）](docs/library-index.md)** · **[問題番号から解答コードを探す（AtCoder）](tests/atcoder/README.md)** · **[Codeforces の使用例](tests/codeforces/README.md)**

## 分野別ガイド

| 分野 | 掲載しているもの |
|---|---|
| [配列と集合](docs/data-structures.md) | BIT、セグ木、遅延セグ木、Union-Find、Trie、区間集合 |
| [グラフと木](docs/graphs.md) | 最短路、SCC、MST、最大流、マッチング、LCA、HLD、木DP |
| [平面幾何](docs/geometry.md) | 点・線分・交点、回転・射影、偏角、凸包、マンハッタン距離、円、矩形 |
| [格子グラフ](docs/grid-graph.md) | BFS、Dijkstra、最短経路、二次元累積和、座標と近傍 |
| [文字グリッド](docs/grid-tiling.md) | 文字盤面、敷き詰め、回転・反転 |
| [列の探索と数え上げ](docs/sequences.md) | 尺取り法、LIS、転倒数、部分和、ナップサック、Mo、mex |
| [数学](docs/math.md) | ModInt、組合せ、素数、素因数分解、FPS、NTT、畳み込み、線形漸化式 |
| [文字列](docs/strings.md) | KMP、Z、Aho–Corasick、接尾辞配列、回文、LCS、編集距離 |
| [ユーティリティ](docs/library-index.md#section-utilities) | 入出力、乱数、デバッグ、テンプレート |
| [ヒューリスティック（AHC）](heuristic/manual.md) | [初心者向け3時間の練習](heuristic/beginner/README.md)、焼きなまし、ビームサーチ、[拡張機能](heuristic/ahc_superset.md) |

## 問題から発想をつなげる

- [基本問題から制約・変数を一般化する（比較12組）](docs/problem-generalizations.md)：残る発想、壊れる前提、補う手段を対比。

- [Σを減らす・区間を捉える練習（11問）](docs/sum-interval-practice.md)：全探索から寄与・境界・集約へ、段階ヒント付き。

- [DP の発想別練習（28問）](docs/dp-practice.md)：状態・初期化・遷移・計算順・計算量を順に考える。

## 使い方と検証

- [独自の予想問題・事前練習](math/predictions/README.md)

例を `main.cpp` にコピーし、リポジトリルートで `g++ -std=c++23 -O2 -I. main.cpp -o main` でビルドできます。添字は 0 始まり、区間は半開区間 `[l, r)` です。詳しくは [フォルダ構成と使い方](docs/layout.md) を参照してください。

- [Library Checker の検証結果・提出用ソース](tests/library_checker/README.md)
- [ライブラリの作成規約](AGENTS.md) / [ライセンス](LICENSE)
