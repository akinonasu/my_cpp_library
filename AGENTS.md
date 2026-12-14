# 競技プログラミング用 C++23 ライブラリの作成規約

このリポジトリでライブラリを追加・拡張するときの規約。コンテスト中に自分で読み書きできる短さと可読性、実行速度、コンパイルの軽さを重視する。対象は GCC 15.2.0 の C++23（LP64、`int` は 32 bit、`long` は 64 bit）とする。

## ファイルの配置と構成

- 追加前に同じ機能を持つヘッダを探す。ファイル名は `snake_case.hpp` とし、[フォルダ構成](docs/layout.md)に従い、原則として大分類の直下に配置する。派生の多い系列だけ同ページのサブフォルダにまとめ、それより深い階層は作らない。テストは `tests/<大分類>/` に置く。
- コード・使用例は [索引](docs/library-index.md)の現行パスを使う。フォルダ整理前のパスを指す転送ヘッダは追加しない。
- 1ファイルで完結するヘッダを作る。先頭に `#pragma once` を置き、使う標準ヘッダを直接 include する。解答コードや `template_header.hpp` の先行 include に依存しない。
- 各コンポーネントの冒頭に、用途、事前条件、時間・空間計算量を日本語で簡潔に書く。データ構造では構築・更新・クエリの計算量を区別し、償却計算量ならその旨を記す。空区間の戻り値や `build()` の呼び出し順など、利用時に必要な条件もここに書く。

## 型と数値

- 整数の基本型は `int`。添字・サイズ・個数・頂点番号は `int` で統一する。コンテナのサイズを扱うときは `int n = int(v.size());` や `int(std::ssize(v))` のように変換し、符号付き・符号なしの比較警告を防ぐ。
- 辺の重み・距離・総和・座標など、引数や結果が自然に 32 bit を超えるものには `long` を使う。途中の積や和も演算前に型を広げる。たとえば `int` 同士の積は `long(a) * b`、`long` 同士の積が 64 bit を超え得る場合は `__int128_t(a) * b` とする。
- 浮動小数点数には `long double` を使う。
- 無限大定数は使う関数内の `constexpr long inf = std::numeric_limits<long>::max() / 4;` などで定義する。構造体内で共有するなら `static constexpr` とする。`int` で足りる場合は定数と `numeric_limits` の型も `int` に揃える。グローバルには置かない。

## スコープと命名

- 公開する型・関数はグローバル空間に置く。内部実装用の名前空間は `namespace internal` とし、複数のヘッダを同時に使っても補助関数・型の名前が衝突しないようにする。標準ライブラリには `std::` を付け、ヘッダ内の `using namespace std;` は禁止する。
- 関数・変数は `snake_case`、構造体・クラスは `PascalCase`。基本は `struct` を使い、解答コードから触る必要のない実装だけを `private:` にする。非公開メンバ変数には末尾の `_` を付ける（`n_`、`data_`）。公開メンバ変数には付けない（`to`、`cost`）。
- ヘッダでのマクロ定義（`#define`）は禁止する。`#pragma once` と `#ifdef LOCAL` 等の条件コンパイルは使用できる。

## 公開インターフェース

- 添字はすべて 0 始まり、区間は半開区間 `[l, r)` に統一する。
- 配列は `const std::vector<T>&` またはテンプレート化したコンテナの const 参照で受け取る。
- 「見つからない」「存在しない」は `-1`、または正当な値と区別する必要があるときは `std::pair<bool, T>` で返す。`std::optional` は使わない。
- グラフアルゴリズムは独立して使えるように隣接リストを直接受け取る。重みなしは `const std::vector<std::vector<int>>& g`、重みありは `const std::vector<std::vector<std::pair<int, long>>>& g` とし、辺の要素順を `{to, cost}` に統一する。
- データ構造のメソッド名は、同じ操作に対する AtCoder Library（ACL）の名前にできる限り揃える。例として Union-Find には `merge`・`same`・`leader`、セグメント木には `set`・`get`・`prod`・`all_prod` を使う。

## 実装スタイル

- テンプレートは `template <class T>` や `template <class T, class F>` を基本とする。`requires`・標準コンセプトは、単一要素と range の区別など、オーバーロードの分岐に不可欠な場合だけ使う。説明や防御のために `std::integral` や `std::invocable` を付けない。独自の `concept` は原則作らない。
- 関数オブジェクトは原則 `F f` で値渡しし、`f(x)` と呼ぶ。不要な `std::forward` や `std::invoke` は使わない。
- `[[nodiscard]]` は原則付けない。`noexcept` はムーブコンストラクタなど必要な箇所だけに付ける。`constexpr` は定数や ModInt の演算など、コンパイル時に評価したいものに限る。
- ヘッダで直接定義する非テンプレートの自由関数・変数には、多重定義を避けるため `inline` を付ける。クラス定義内のメンバ関数や関数テンプレートに明示する必要はない。
- 反復処理は通常の `for` ループとイテレータを基本とし、過度な `std::ranges`・`std::views` は避ける。ビット演算は `<bit>` の `std::bit_width`・`std::countr_zero`・`std::popcount` などを優先し、標準にない機能に限って GCC の `__builtin_*` を使う。
- `assert` は `0 <= l && l <= r && r <= n` や配列サイズの一致など、軽い入力チェックに限る。単調性や整列済みといった重い検証は事前条件としてコメントに書く。

二分探索なら、整数型と判定関数をそのまま受け取り、次の程度の記述に収める。

```cpp
#pragma once
#include <numeric>

// 単調な判定で境界の真側を返す。ok, ng は整数で pred(ok) は真、pred(ng) は偽。
// 判定 1 回が O(1) のとき時間 O(log(|ok - ng| + 1))、追加空間 O(1)。
template <class T, class F>
T binary_search(T ok, T ng, F pred) {
    while (true) {
        T mid = std::midpoint(ok, ng);
        if (mid == ok) return ok;
        (pred(mid) ? ok : ng) = mid;
    }
}
```

## デバッグ出力

内部状態を持つデータ構造には、公開メンバとして引数なしの `void dump() const` を必ず実装する。`std::cerr` に、セグメント木・Fenwick 木なら添字順の各要素の現在値、DSU なら連結成分ごとの頂点リスト、二次元構造なら行ごとの要素を出力する。

関数はどちらのビルドでも呼び出せるようにし、ローカル変数・走査・出力を含む本体全体を `#ifdef LOCAL` で囲む。次は `get(i)` が各要素の現在値を返す構造体での例。出力には `<iostream>` を include する。

```cpp
void dump() const {
#ifdef LOCAL
    std::cerr << '[';
    for (int i = 0; i < n_; ++i) {
        if (i > 0) std::cerr << ' ';
        std::cerr << get(i);
    }
    std::cerr << "]\n";
#endif
}
```

## 動作確認

対象ヘッダを最初に include する短い `check.cpp` で、公開 API の通常入力と境界ケース（空・1要素・区間の両端など）を確認する。リポジトリルートから両方の設定でビルドして実行する。

```sh
g++ -std=c++23 -O2 -Wall -Wextra -DLOCAL -I. check.cpp -o check_local && ./check_local
g++ -std=c++23 -O2 -Wall -Wextra -I. check.cpp -o check && ./check
```

データ構造では同じ呼び出し元から `dump()` を呼び、ローカルでは更新後の論理状態が標準エラーに出ること、本番では警告や出力がなく、`-O2` で呼び出しも消えることを確認する。

## 検証用の一時ファイル

- 使い捨ての入力、出力、実行ファイル、検証スクリプトは、`mktemp -d` で作った専用ディレクトリにまとめる。コンパイル時も `-o` で出力先をその中に指定する。
- シェルで検証するときは、一時ディレクトリを作った直後に `trap` で終了時の削除を設定し、同じシェル内で検証を完結させる。テストが失敗した場合も片付ける。
- 削除対象は、その検証のために自分で作った一時ディレクトリだけに限る。既存の `a.out`、`in.txt`、`out.txt` などはそのまま残す。
