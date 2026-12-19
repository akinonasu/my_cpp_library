# CSES でのライブラリ使用例

[トップ](../../README.md) · [ライブラリ索引](../../docs/library-index.md)

## 2072: Cut and Paste

[解答コード](cses2072.cpp) · [問題](https://cses.fi/problemset/task/2072)

区間 `[l, r)` を末尾に貼る操作は、`[l, r)` と `[r, n)` の順番を入れ替えることと同じです。
`LazyReversibleTreap::rotate(l, r, n)` 1 回で処理できます。操作のたびに部分文字列を作り直す必要はありません。
入力が 1 始まりの閉区間 `[a, b]` なので、呼び出しは `rotate(a - 1, b, n)` です。

リポジトリルートから、自作ケース（出力は `ADEFBC`）で確認できます。

```sh
(
  set -e
  tmp=$(mktemp -d)
  trap 'rm -rf "$tmp"' EXIT
  g++ -std=c++23 -O2 -Wall -Wextra -I. tests/cses/cses2072.cpp -o "$tmp/cses2072"
  printf '6 1\nABCDEF\n2 3\n' | "$tmp/cses2072"
)
```
