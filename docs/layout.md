# フォルダ構成と使い方

[トップ](../README.md) · [ヘッダ・機能一覧](library-index.md)

ライブラリのヘッダは、原則として大分類の直下に置きます。たとえば最短路なら [graph/](../graph/) を開くと、`dijkstra.hpp` と `k_shortest_walk.hpp` が同じ階層で見つかります。用途から探す場合は[ヘッダ・機能一覧](library-index.md)を使ってください。

| 例外のサブフォルダ | まとめているヘッダ |
|---|---|
| [data_structure/segtree/](../data_structure/segtree/) | 通常・遅延・双対・永続・疎セグ木、Beats とその応用 |
| [data_structure/unionfind/](../data_structure/unionfind/) | Union-Find と永続・巻き戻しなどの派生 |
| [math/polynomial/](../math/polynomial/) | 形式的冪級数と多項式の演算 |
| [math/convolution/](../math/convolution/) | 各種の畳み込み |

小分類が必要なだけなら、フォルダではなく索引で整理します。既存の解答で古いパスを使っている場合は、[移動したヘッダの対応表](include-paths.md)で新しい `#include` 先を確認できます。

テストは `tests/<大分類>/` にあり、`bash tests/run_added_library_tests.sh` でまとめて実行できます。 [GitHub Actions](https://github.com/akinonasu/my_cpp_library/actions/workflows/cpp-regression.yml) は、main 向けの PR で Markdown 以外に変更があるとき、GCC 15.2／C++23 で検証します。

- 使用例のソースの追加・変更、自作ケースの末尾への追記、既存コードから参照されないと確認できたヘッダの新規追加では、該当する使用例と代表6例を実行します。追加した単体テストも個別に実行します。
- 既存ヘッダ・既存ケース・共通の実行ロジック・CI 設定の変更、ファイルの削除や改名、影響範囲を確認できない変更では、使用例を全件実行します。
- マージ後の自動再実行はありません。

Actions タブの「Run workflow」で手動実行すると、使用例に加えて回帰テスト（通常・LOCAL・UBSan）と Library Checker 用ソースのコンパイルも行います。外部ジャッジへの自動提出は行いません。個別に実行する例: `g++ -std=c++23 -O2 -I. tests/math/formal_power_series_test.cpp -o check && ./check`

## 使用例をビルドする

コード例はそのまま `main.cpp` にコピーし、リポジトリルートでビルドできます。添字は 0 始まり、区間は半開区間 `[l, r)` です。

```sh
g++ -std=c++23 -O2 -I. main.cpp -o main
./main
```

## ライブラリを追加するとき

[ヘッダ・機能一覧](library-index.md) の該当分野に、用途・ヘッダ・主な型や関数を1行追加します。使用例は対応する分野ページに置き、索引からリンクします。
