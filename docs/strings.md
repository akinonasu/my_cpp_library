# 文字列

[トップ](../README.md) · [ヘッダ・機能一覧](library-index.md#section-strings)

文字列の位置と長さはバイト単位、数列の位置と長さは要素単位です。**部分文字列・部分配列**は連続した区間、**部分列**は順番を保って要素を選んだものです。

<details>
<summary>このページの使用例</summary>

- [整数配列に使える文字列アルゴリズム](#example-integer-sequences)
- [重なりを含む出現位置と周期を求める](#example-kmp)
- [Trie の接頭辞を 1 文字ずつたどる](#example-trie-step)
- [複数のパターンを一度に検索する](#example-aho-corasick)
- [区間が回文か判定する](#example-manacher)
- [LCS の途中状態を保存し、1文字ずつ進める](#example-lcs-transition-64)
- [部分列の判定・数え上げ・最長共通部分列の復元](#example-lcs)
- [周期文字列から同じ文字をまとめて拾う](#example-periodic-subsequence)
- [接尾辞を辞書順に並べて検索する](#example-suffix-array)
- [回転や文字の置換で一致する文字列を分類する](#example-minimum-rotation)
- [部分文字列の比較と連結](#example-rolling-hash)
- [異なる回文部分文字列と出現回数](#example-palindromic-tree)
- [文字列を Lyndon 語に分解する](#example-lyndon-factorization)
- [末尾に文字を追加しながら部分文字列を検索する](#example-suffix-automaton)
- [任意の 2 位置の LCP とパターンの出現区間](#example-suffix-array-index)
- [ワイルドカードを含むパターンの一致位置](#example-wildcard-search)
- [編集距離を指定して短いパターンを近似検索する](#example-approximate-search)
- [部分列として現れない最短の文字列を求める](#example-shortest-absent-subsequence)
- [複数の文字列に共通する最長の部分文字列を探す](#example-longest-common-substring-many)
- [最少個の回文に分ける](#example-minimum-palindrome-partition)
- [辞書順で k 番目の異なる部分文字列を探す](#example-distinct-substring-index)
- [極大な繰り返し区間を列挙する](#example-enumerate-runs)
- [連続とは限らない最長回文部分列の復元](#example-longest-palindromic-subsequence)
- [各位置から始まる一意な部分文字列の最短長](#example-shortest-unique-substring)
- [接頭辞と部分文字列の最長共通部分列をまとめて求める](#example-prefix-substring-lcs)
- [両端を更新しながら回文の種類数と最長回文長を求める](#example-palindromic-deque)

</details>

<a name="example-integer-sequences"></a>

## 整数配列に使える文字列アルゴリズム

文字列を文字の列として扱うアルゴリズムは、整数の列にも応用できます。下の関数は同じ名前のまま `std::vector<int>` や `std::vector<long>` を渡せます。整数を文字に変換する必要はありません。

| やりたいこと | API |
|---|---|
| 最小の巡回シフトで正規化する | `minimum_rotation_index(a)`, `minimum_rotation(a)` |
| 一致位置・周期・先頭との一致長 | `kmp_search(a,b)`, `cyclic_match_positions(a,b)`, `prefix_function(a)`, `minimum_period(a)`, `z_algorithm(a)`, `suffix_prefix_overlap(a,b)` |
| 値の一致関係で分類する | `string_pattern(a)`, `is_string_isomorphic(a,b)` |
| 回文を求める | `manacher(a)`, `Manacher p(a)`, `longest_palindromic_subsequence(a)` |
| 接尾辞や連続部分配列を比較する | `suffix_array(a)`, `lcp_array(a,sa)`, `suffix_array_range(a,sa,b)`, `count_distinct_substrings(a)`, `longest_common_substring(a,b)`, `lyndon_factorization(a)` |
| 部分列・並び順を比較する | `is_subsequence(a,b)`, `count_distinct_subsequences(a,mod)`, `lcs_length(a,b)`, `longest_common_subsequence(a,b)`, `prefix_substring_lcs(a,b,queries)` |
| 挿入・削除・置換の回数を求める | `edit_distance(a,b)`, `edit_distance_at_most(a,b,k)` |

整数列の辞書順は値の大小順です。負数や int/long の範囲端もそのまま使えます。固定アルファベットや文字専用の遷移表を持つ型（Trie、AhoCorasick など）は引き続き文字列用です。

```cpp
#include "string/minimum_rotation.hpp"
#include "string/kmp.hpp"
#include "string/manacher.hpp"
#include "string/suffix_array.hpp"
#include "string/edit_distance.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a{20, -3, 20, -3};
    assert(minimum_rotation_index(a) == 1);
    assert((minimum_rotation(a) == std::vector{-3, 20, -3, 20}));
    assert(minimum_period(a) == 2);

    Manacher p(a);
    assert(p.is_palindrome(0, 3));  // 20, -3, 20
    auto sa = suffix_array(a);
    assert((sa == std::vector{3, 1, 2, 0}));
    assert(edit_distance(a, std::vector{20, -3, 20}) == 1);
}
```

<a name="example-kmp"></a>

## 重なりを含む出現位置と周期を求める
`kmp_search(text, pattern)` は文字列のほか、要素を `==` で比較できる同じ型の `std::vector<T>` 同士にも使えます。本文とパターンの合計長に対して線形時間で、重なりを含む開始位置を昇順に返します。空パターンなら本文長を n として 0 から n までの n+1 個です。

`cyclic_match_positions(period, pattern)` は、period を繰り返した列での開始位置を、最初の 1 周 `[0, n)` だけ返します。文字列・整数列などに使え、pattern が period より長くても構いません。period が空なら空配列、pattern だけが空なら全 n 位置です。時間 O(n+m)、結果以外の追加空間 O(m)。

`suffix_prefix_overlap(left, right)` は、左の末尾と右の先頭で一致する最大の長さを返します。片方が空、または一致がなければ 0 です。同じ型の整数列などにも使えます。短い方の長さを k とすると、左の末尾 k 要素と右の先頭 k 要素だけを調べるので時間・追加空間 O(k) です。

`prefix_function` と `minimum_period` も整数列に対応します。最小周期は末尾の繰り返しが途中で終わってもよく、空でない列を同じブロックに分けられるかは長さが周期で割り切れるかで判定できます。

```cpp
#include "string/kmp.hpp"
#include "string/z_algorithm.hpp"
#include <cassert>
#include <vector>

int main() {
    assert((kmp_search("ababa", "aba") == std::vector{0, 2}));
    assert((kmp_search(std::vector{3, 3, 3}, std::vector{3, 3}) == std::vector{0, 1}));
    assert((cyclic_match_positions("ab", "bababa") == std::vector{1}));
    assert((cyclic_match_positions("aaaa", "aa") == std::vector{0, 1, 2, 3}));
    assert((cyclic_match_positions(std::vector{1, 2, 3}, std::vector{3, 1, 2}) == std::vector{2}));
    assert(suffix_prefix_overlap("abcde", "defg") == 2);
    assert(suffix_prefix_overlap(std::vector{1, 2, 3}, std::vector{3, 4}) == 1);
    assert(minimum_period("ababa") == 2);
    auto z = z_algorithm("ababa");
    assert(z[0] == 5 && z[2] == 3 && z[4] == 1);
}
```

[ABC257 G](../tests/atcoder/abc257_g.cpp) は `z_algorithm(s + '#' + t)` で各開始位置の最長一致区間を作り、`min_interval_cover_count` で必要な接頭辞の最小個数を求めます。被覆が重なっても、前の接頭辞を次の開始位置で切れば連結できます。

[ABC430 E](../tests/atcoder/abc430_e.cpp) の左シフト最小回数は、同じ長さの文字列を照合して最初の一致位置を取るだけです。結果が空ならシフトで一致させられません。

[ABC135 F](../tests/atcoder/abc135_f.cpp) は複数周にまたがる一致を辺にし、Union-Find で連鎖・閉路を区別します。[ABC150 F](../tests/atcoder/abc150_f.cpp) は隣接 XOR の列を照合して全てのシフトを求めます。[ABC207 D](../tests/atcoder/abc207_d.cpp) は点集合を偏角順に並べ、回転で不変な整数の組の列を照合します。

[ABC343 G](../tests/atcoder/abc343_g.cpp) では次の語をつなげる追加長を `int(right.size()) - suffix_prefix_overlap(left, right)` で求めます。区切り文字を使った連結は不要です。[CF 1200E](../tests/codeforces/cf1200e.cpp) では `ans += word.substr(suffix_prefix_overlap(ans, word))` によって、既に長くなった ans 全体を再走査せず順番に連結します。

<a name="example-trie-step"></a>

## Trie の接頭辞を 1 文字ずつたどる

`Trie<> trie(words);` で `std::vector<std::string>` をまとめて登録できます。重複は別々に数え、`get_id` は最後の添字を返します。例えば登録語が `{"a", "ab", "abc", "abd"}` の場合、次の検索はどれも検索語の長さに比例する時間で済みます。

| 問い合わせ | 意味 | 結果 |
|---|---|---|
| `trie.count_prefix("ab")` | 「ab」で始まる登録語の個数 | 3 |
| `trie.count_prefixes_of("ab")` | 「ab」の接頭辞になっている登録語の個数 | 2 |
| `trie.longest_prefix_length("abc", 2)` | 「abc」と 2 語以上が共有する最長の接頭辞の長さ | 2 |

個数には空文字や完全一致も条件を満たせば含みます。最長の長さは該当なしなら 0 で、第 2 引数の既定値は 1 です。

`trie.step(v, ch)` はノード番号 `v` から文字 `ch` の辺をたどり、次のノード番号を返します。根は 0、辺がない場合・範囲外の文字・`v == -1` の場合は -1 です。1 文字ずつたどれば、各接頭辞で処理をしても全体 O(|s|) です。

```cpp
#include "string/trie.hpp"
#include <cassert>
#include <string>

int main() {
    Trie<2, '0'> trie;
    trie.insert("101");
    trie.insert("100");
    std::string s = "101";
    int v = 0, len = 0;
    for (char c : s) {
        v = trie.step(v, c);
        if (v == -1 || trie.nodes[v].subtree_count < 2) break;
        ++len;
    }
    assert(len == 2);  // 2 語に共通する接頭辞は "10"
    int u = trie.find(s);
    bool erased = trie.erase(s);
    assert(erased && trie.find(s) == u);
    assert(trie.nodes[u].subtree_count == 0);  // ノード自体は残る
    assert(trie.step(0, '2') == -1);
}
```

`step` / `find` は構造上のノード番号を返すため、`erase` 後でもノード番号が残ります。現在登録されている語の通過数は `nodes[v].subtree_count`、そのノードで終わる語の個数は `nodes[v].exist_count` です。未知の文字列では -1 を確認してからノードへアクセスします。

[ABC287 E](../tests/atcoder/abc287_e.cpp) は他の語と共有する最長の接頭辞長を調べます。[ABC268 G](../tests/atcoder/abc268_g.cpp) は各接頭辞で終わる語数を集計し、[ABC377 G](../tests/atcoder/abc377_g.cpp) はノード番号を外部配列の添字として使います。

<a name="example-aho-corasick"></a>

## 複数のパターンを一度に検索する
既定は英小文字です。パターン配列から構築するとすぐ検索できます。個別に `add` した場合は登録後に `build()` を 1 回呼びます。同じパターンを複数回登録しても ID は別です。

```cpp
#include "string/aho_corasick.hpp"
#include <cassert>
#include <vector>

int main() {
    AhoCorasick<> ac({"a", "aba", "ba"});
    assert((ac.count("ababa") == std::vector{3, 2, 2}));
    std::vector<int> starts;
    ac.for_each_match("ababa", [&](int id, int l, int r) {
        if (id == 1 && r - l == 3) starts.push_back(l);
    });
    assert((starts == std::vector{0, 2}));
}
```

[ABC295 F](../tests/atcoder/abc295_f.cpp) は `AhoCorasick<10, '0'>` の状態を `digit_dp_fold` に載せ、桁ごとの各状態で通り数と出現回数の総和を持ちます。桁埋めの先頭0は未開始状態で読み飛ばし、実際の0や重なる一致は通常どおり数えます。

<a name="example-manacher"></a>

## 区間が回文か判定する
文字列・整数列とも Manacher 法で O(n) の前処理後、各問い合わせは O(1) です。`manacher(s)` は文字上と文字間を交互に並べた各中心の最長回文長を返します。

```cpp
#include "string/manacher.hpp"
#include <cassert>

int main() {
    Manacher p("abbax");
    assert(p.is_palindrome(0, 4) && !p.is_palindrome(1, 4));
    auto [l, r] = p.longest();
    assert(l == 0 && r == 4);
    assert(p.count() == 7);  // 1 文字が 5 個と bb, abba
}
```

<a name="example-lcs-transition-64"></a>

## LCS の途中状態を保存し、1文字ずつ進める
`LcsTransition64` は 64 バイト以下の固定文字列に対して、読み込んだ接頭辞の LCS の状態を 64 ビットで表します。初期状態は 0、次の文字を読むたびに `next` で状態を更新し、`length` で LCS の長さを求められます。どちらも O(1) で、状態を保存して複数の候補に分岐することもできます。

```cpp
#include "string/lcs_transition_64.hpp"
#include <cassert>

int main() {
    LcsTransition64 lcs("abc");
    auto state = lcs.next(0, 'b');
    assert(lcs.length(lcs.next(state, 'a')) == 1);
    assert(lcs.length(lcs.next(state, 'c')) == 2);
}
```

[ABC391 G](../tests/atcoder/abc391_g.cpp) では、この途中状態を DP のキーにして、LCS の長さごとに文字列の個数を数えます。

<a name="example-lcs"></a>

## 部分列の判定・数え上げ・最長共通部分列の復元
文字列・整数列の 1 回の判定には `is_subsequence(探す列, 本文)`、同じ文字列に何度も問い合わせる場合は `SubsequenceIndex` を使えます。長さ n, m の 2 列からの LCS 復元は時間 O(nm) で、DP 表は行単位で保持します。

`count_distinct_subsequences` は空でない相異なる部分列を数えます。文字列のほか、大小で並べられる要素の `std::vector<T>` にも使えます。数列版は長さ n に対して O(n log(n+1)) です。

```cpp
#include "string/lcs.hpp"
#include "string/subsequence.hpp"
#include <cassert>
#include <vector>

int main() {
    assert(is_subsequence("ace", "abcde"));
    SubsequenceIndex index("abcde");
    assert(index.next(1, 'c') == 2 && !index.contains("ca"));
    assert(count_distinct_subsequences("aba", 998244353) == 6);
    assert(count_distinct_subsequences(std::vector{1000, -1, 1000}, 998244353) == 6);
    assert(count_substrings_containing_subsequence("abc", "ac") == 1);
    assert(lcs_length("abcde", "ace") == 3);
    assert(longest_common_subsequence("abcde", "ace") == "ace");
}
```

<a name="example-periodic-subsequence"></a>

## 周期文字列から同じ文字をまとめて拾う

`SubsequenceIndex::advance_periodic(pos,ch,k,limit)` は、本文を繰り返した文字列の半開区間 [pos,limit) から ch を k 個拾い、最後に拾った文字の直後のカーソル（最小の接頭辞長）を返します。不足なら -1。limit の既定は LONG_MAX、0<=pos<=limit、k>=0。k=0 は pos、空本文で k>0 は -1。1 回 O(log(n+1)) 時間、O(1) 追加空間です。

```cpp
#include "string/subsequence.hpp"
#include <cassert>

int main() {
    SubsequenceIndex repeated("abac");
    assert(repeated.advance_periodic(1, 'a', 3) == 7);
    assert(repeated.advance_periodic(1, 'a', 3, 6) == -1);
    assert(repeated.advance_periodic(1, 'a', 0, 6) == 1);
}
```

[ABC138 E](../tests/atcoder/abc138_e.cpp) の k=1 の処理を [ABC346 F](../tests/atcoder/abc346_f.cpp) では任意の k に一般化できます。本文を実際に繰り返す必要はありません。

<a name="example-suffix-array"></a>

## 接尾辞を辞書順に並べて検索する
文字列・整数列の接尾辞配列は O(n log(n+1))、隣接する接尾辞の一致長は O(n) で構築できます。整数列の接尾辞配列は値の大小で圧縮してから構築します。`suffix_array_range` は空でない接尾辞のうち指定したパターンで始まるものの範囲を返します。

```cpp
#include "string/suffix_array.hpp"
#include <cassert>
#include <string>
#include <vector>

int main() {
    std::string s = "banana";
    auto sa = suffix_array(s);
    assert((sa == std::vector{5, 3, 1, 0, 4, 2}));
    auto lcp = lcp_array(s, sa);
    assert(lcp[1] == 3);  // "ana" と "anana"
    auto [l, r] = suffix_array_range(s, sa, "ana");
    assert(r - l == 2 && sa[l] == 3 && sa[l + 1] == 1);
    assert(count_distinct_substrings(s) == 15);
    assert(longest_common_substring(s, "ananas") == "anana");
}
```

[ABC213 F](../tests/atcoder/abc213_f.cpp) は隣接 LCP の区間最小値が離れた2接尾辞の LCP になることを使い、Cartesian 木で左右の接尾辞への寄与をまとめて集計します。

[ABC452 G](../tests/atcoder/abc452_g.cpp) はランレングス圧縮で値と長さを符号化して、区切りを含まない異なる部分文字列の個数を接尾辞配列・LCP から求めます。この例では値域が小さいので高速な文字列版を使っていますが、任意の整数値なら `vector<int>` にして `suffix_array(a)`、`lcp_array(a, sa)` を直接呼べます。

<a name="example-minimum-rotation"></a>

## 回転や文字の置換で一致する文字列を分類する
文字列と整数列の最小巡回シフトは O(n)、同率なら最小の開始位置です。空の開始位置は 0、最小シフトは空列です。`string_pattern(a)` は整数列でも初出順に値を 0,1,... に置き換えます（大小順ではありません）。整数列のこの関数と `is_string_isomorphic` は異なる値が d 種類なら O(n log(d+2)) 時間です。
```cpp
#include "string/minimum_rotation.hpp"
#include "string/string_isomorphism.hpp"
#include <cassert>
#include <vector>

int main() {
    assert(minimum_rotation_index("baba") == 1);  // 同率なら最小の位置
    assert(minimum_rotation("bca") == minimum_rotation("cab"));
    assert(is_string_isomorphic("abac", "xyxz"));
    assert(string_pattern("abac") != string_pattern("xyzz"));
    assert((minimum_rotation(std::vector{4, -2, 4}) == std::vector{-2, 4, 4}));
    assert((string_pattern(std::vector{100, -7, 100}) == std::vector{0, 1, 0}));
}
```

[ABC207 D](../tests/atcoder/abc207_d.cpp) の合同判定は回転不変な整数の組の巡回列を比べる問題です。既存例の KMP に代えて、各列を `minimum_rotation(s)` と `minimum_rotation(t)` で正規化して比較することもできます。同じ向きの巡回列を集合や map のキーにしたい場合にも使えます。

<a name="example-rolling-hash"></a>

## 部分文字列の比較と連結
`RollingHash` は O(n) で構築し、区間ハッシュの取得と連結は O(1) です。基数は同じ実行内で共通です。比較する区間の長さを揃えてください。ハッシュ衝突の可能性があるため、厳密な出現位置検索には KMP や接尾辞配列を使えます。

```cpp
#include "string/rolling_hash.hpp"
#include <cassert>

int main() {
    RollingHash a("ababa"), b("baba");
    assert(a.get(0, 3) == a.get(2, 5));
    assert(a.lcp(0, 2) == 3 && a.lcp(1, b, 0) == 4);
    assert(a.concat(a.get(0, 1), b.get(0, 4), 4) == a.get(0, 5));
}
```

<a name="example-palindromic-tree"></a>

## 異なる回文部分文字列と出現回数
空でない回文に初出順の ID が付きます。既定は英小文字で、`PalindromicTree<10, '0'>` なら数字列に使えます。文字種数が定数なら 1 文字の追加は償却 O(1)、構築時間・空間は O(n) です。`occurrences()` は回文の種類数に比例する時間で、重なる出現も数えます。集計後も追加できます。

```cpp
#include "string/palindromic_tree.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    PalindromicTree t("ababa");
    assert(t.distinct_count() == 5);  // a, b, aba, bab, ababa
    assert((t.occurrences() == std::vector<int>{3, 2, 2, 1, 1}));
    int id = t.longest_suffix();     // ababa
    assert(t.first_occurrence(t.suffix_link(id)) == std::pair(0, 3));  // aba
    t.push_back('b');
    assert(t.length(t.longest_suffix()) == 5);  // babab
}
```

[ABC237 Ex](../tests/atcoder/abc237_h.cpp) は回文木の各回文からその内側と最長の真の回文接尾辞に辺を張ります。この DAG の到達関係が回文の包含関係を表し、`maximum_weight_antichain` で互いに含まない最大集合を求められます。

<a name="example-lyndon-factorization"></a>

## 文字列を Lyndon 語に分解する
Lyndon 語は、先頭から 1 文字以上削って残る空でない接尾辞のどれよりも辞書順で小さい語です。`lyndon_factorization` は因子が辞書順で前の因子以下になるように分解し、各因子の半開区間を返します。比較は文字列なら符号なしバイト順、整数列なら値の大小順で、時間 O(n)、結果を除く追加空間 O(1) です。

```cpp
#include "string/lyndon_factorization.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    auto parts = lyndon_factorization("banana");  // b | an | an | a
    using Factors = std::vector<std::pair<int, int>>;
    assert((parts == Factors{{0, 1}, {1, 3}, {3, 5}, {5, 6}}));
}
```

<a name="example-suffix-automaton"></a>

## 末尾に文字を追加しながら部分文字列を検索する
`SuffixAutomaton` は既定で英小文字を扱います。文字種数が定数なら構築時間・空間は O(n)、1 文字の追加は償却 O(1) です。`distinct_count()` は空を除く部分文字列の種類数を O(1) で返します。

```cpp
#include "string/suffix_automaton.hpp"
#include <cassert>

int main() {
    SuffixAutomaton sam("banana");
    assert(sam.distinct_count() == 15);
    assert(sam.find("ana") == 1);   // 最初の出現位置
    assert(sam.count("ana") == 2);  // 重なる出現も数える
    assert(!sam.contains("anas"));
    sam.push_back('s');
    assert(sam.count("anas") == 1);
}
```

長さ m のパターンの検索は O(m+1) です。ただし、`count` は構築や追加の後に一度だけ O(n+1) の集計が必要なので、出現回数はまとめて問い合わせると効率的です。空パターンは全 n+1 箇所に出現します。

<a name="example-suffix-array-index"></a>

## 任意の 2 位置の LCP とパターンの出現区間
`SuffixArrayIndex` は本文を保持し、接尾辞配列と隣り合う接尾辞の LCP から区間最小値表を作ります。構築時間と空間は O((n+1) log(n+2))。位置を指定する LCP と部分文字列の辞書順比較は O(1)、長さ m のパターン検索は O(m+log(n+2)) です。`sa()` は空の接尾辞を含まず、空パターンの区間は [0, n) です。

```cpp
#include "string/suffix_array_index.hpp"
#include <cassert>

int main() {
    SuffixArrayIndex index("banana");
    assert(index.lcp(1, 3) == 3);         // anana と ana
    assert(index.compare(1, 4, 3, 6) == 0);
    auto [l, r] = index.equal_range("ana");
    assert(r - l == 2);
    assert(index.sa()[l] == 3 && index.sa()[l + 1] == 1);
}
```

<a name="example-wildcard-search"></a>

## ワイルドカードを含むパターンの一致位置
`wildcard_search(text, pattern)` は、パターン側の `?` だけを任意の 1 バイトとみなします。第 3 引数で別の記号を指定できます。空パターンなら末尾を含む全境界を返します。

本文長 n とパターン長 m が 0 < m ≤ n のとき、n+m−1 ≤ 2²³ が必要です。各バイトを上下の 4 ビットに分け、固定文字の平方差の総和が両方の桁で 0 か判定します。桁ごとの総和は 225m ≤ 225×2²² < 998244353 なので、畳み込みの法で判定が変わることはありません。時間 O((n+m+1) log(n+m+2))、追加空間 O(n+m+1) です。

```cpp
#include "string/wildcard_search.hpp"
#include <cassert>
#include <vector>

int main() {
    assert((wildcard_search("abacaba", "a?a") == std::vector<int>{0, 2, 4}));
    assert((wildcard_search("a?ax", "a*x", '*') == std::vector<int>{}));
    assert((wildcard_search("a?ax", "a?*", '*') == std::vector<int>{0}));
}
```

<a name="example-edit-distance-at-most"></a>

## 文字列全体の編集距離が K 以下か判定する

[edit_distance.hpp](../string/edit_distance.hpp) の `edit_distance_at_most(s, t, k)` は、挿入・削除・置換それぞれを 1 回と数え、文字列全体を `k` 回以下で一致させられるか文字列ならバイト単位、整数列なら要素単位で判定します。負の `k` には `false` を返します。時間は O((min(|s|, |t|)+1)(k+1))、追加メモリは O(k+1) です。距離そのものが必要なら `edit_distance` を使います。整数列版の距離計算は O(nm) 時間・O(min(n,m)) 追加空間（文字列版のビット並列化は使いません）。短いパターンを文章の一部から探すなら次の近似検索を使います。[ABC386 F の使用例](../tests/atcoder/abc386_f.cpp)では、長い文字列でも編集回数の上限が小さいことを利用します。[ABC185 E](../tests/atcoder/abc185_e.cpp) は整数列の削除と不一致の費用を挿入・削除・置換に対応させ、`edit_distance(a, b)` で求めます。

```cpp
#include "string/edit_distance.hpp"
#include <cassert>

int main() {
    assert(edit_distance_at_most("kitten", "sitting", 3));
    assert(!edit_distance_at_most("kitten", "sitting", 2));
}
```

<a name="example-approximate-search"></a>

## 編集距離を指定して短いパターンを近似検索する
`approximate_search(text, pattern, k)` は、パターンから挿入・削除・置換を合計 `k` 回以内で行って作れる部分文字列の**右端**を返します。開始位置が複数あっても、同じ右端は 1 回だけ返します。長さ 64 バイト以下のパターン用で、本文長に対して線形時間です。空区間も対象です。

```cpp
#include "string/approximate_search.hpp"
#include <cassert>
#include <vector>

int main() {
    // 右端 4 なら [2, 4) の "ab"、右端 8 なら [5, 8) の "axc" が該当。
    auto ends = approximate_search("xxabcaxc", "abc", 1);
    assert((ends == std::vector<int>{4, 5, 6, 8}));
}
```

<a name="example-shortest-absent-subsequence"></a>

## 部分列として現れない最短の文字列を求める
`shortest_absent_subsequence(text, alphabet)` は、本文から文字を飛ばしながら読んでも作れない最短の語を返します。同じ長さなら、指定した文字順で辞書順最小のものを選びます。文字集合は空でなく、重複のないバイト列です。省略時は英小文字を使います。時間は本文長に対して線形です。

```cpp
#include "string/shortest_absent_subsequence.hpp"
#include <cassert>

int main() {
    // aa, ab, ba は読めるが bb は読めない。
    assert(shortest_absent_subsequence("aba", "ab") == "bb");
    assert(shortest_absent_subsequence("abc") == "d");
}
```

<a name="example-longest-common-substring-many"></a>

## 複数の文字列に共通する最長の部分文字列を探す
`longest_common_substring_many(texts)` は、全ての入力に**連続して**現れる最長の文字列の長さと、各入力での開始位置を返します。2 本だけで文字列そのものが欲しい場合は `longest_common_substring(s, t)` が使えます。全入力の長さの和に本数を加えた値を `N` として、時間は `O(N log(N+1))`、空間は `O(N)` です。

```cpp
#include "string/longest_common_substring_many.hpp"
#include <cassert>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> texts{"banana", "ananas", "canary"};
    auto [len, pos] = longest_common_substring_many(texts);
    assert(len == 3);
    for (int i = 0; i < 3; ++i) assert(texts[i].substr(pos[i], len) == "ana");
}
```

<a name="example-minimum-palindrome-partition"></a>

## 最少個の回文に分ける
`minimum_palindrome_partition(s)` は、元の文字列を覆う回文の区間 `[l, r)` を左から順に返します。最小個数は戻り値の `size()` です。既定の文字集合は英小文字で、任意のバイト列には `<256, 0>` を指定します。回文木で長さの差が等しい接尾辞をまとめるため、文字集合が固定なら時間は `O(n log(n+1))`、空間は `O(n)` です。

```cpp
#include "string/minimum_palindrome_partition.hpp"
#include <cassert>
#include <string>

int main() {
    std::string s = "abacddc";
    auto parts = minimum_palindrome_partition(s);
    assert(parts.size() == 2);  // "aba" + "cddc"
    auto [l, r] = parts[1];
    assert(s.substr(l, r - l) == "cddc");
    assert(minimum_palindrome_partition("").empty());
}
```

<a name="example-distinct-substring-index"></a>

## 辞書順で k 番目の異なる部分文字列を探す
`DistinctSubstringIndex(s)` は、空でない部分文字列の重複を除いて辞書順に並べます。`kth(k)` は 0 始まりの順位に対応する元の区間 `[l, r)` を 1 つ返し、範囲外なら `{-1, -1}` を返します。構築は `O(n log(n+1))`、1 回の検索は `O(log(n+2))`、長さごとの種類数の取得は `O(n+1)` です。

```cpp
#include "string/distinct_substring_index.hpp"

#include <cassert>
#include <string>
#include <vector>

int main() {
    std::string s = "aba";
    DistinctSubstringIndex index(s);
    assert(index.size() == 5); // "a", "ab", "aba", "b", "ba"
    auto [l, r] = index.kth(2);
    assert(s.substr(l, r - l) == "aba");
    assert((index.count_by_length() == std::vector<int>{0, 2, 2, 1}));
}
```

<a name="example-enumerate-runs"></a>

## 極大な繰り返し区間を列挙する
`enumerate_runs(s)` は、最小周期 `p` のまま左右に延ばせず、長さが `2p` 以上ある区間 `[l, r)` を `{p, l, r}` の辞書順で返します。長さが周期の整数倍でなくても対象です。時間・追加空間は `O((n+1) log(n+2))` です。

```cpp
#include "string/enumerate_runs.hpp"

#include <array>
#include <cassert>
#include <vector>

int main() {
    // 周期 1 の "xx" と、周期 2 の "ababa"。
    auto runs = enumerate_runs("ababaxx");
    assert((runs == std::vector<std::array<int, 3>>{{1, 5, 7}, {2, 0, 5}}));
}
```

<a name="example-longest-palindromic-subsequence"></a>

## 連続とは限らない最長回文部分列の復元
文字列・整数列から要素をいくつか飛ばして作れる最長の回文の添字を返します。時間・追加空間は O(n²) で、復元用の表は 1 組の添字につき 1 ビットです。

```cpp
#include "string/longest_palindromic_subsequence.hpp"
#include <cassert>
#include <string>

int main() {
    std::string s = "bbbab", t;
    for (int i : longest_palindromic_subsequence(s)) t += s[i];
    assert(t == "bbbb");
}
```

<a name="example-shortest-unique-substring"></a>

## 各位置から始まる一意な部分文字列の最短長
`shortest_unique_substring(s)[i]` は、位置 i から何文字取れば他の位置と区別できるかを返します。末尾まで取っても他で出現するなら -1 です。時間 O(n log(n+1))、追加空間 O(n) です。

```cpp
#include "string/shortest_unique_substring.hpp"
#include <cassert>
#include <vector>

int main() {
    auto len = shortest_unique_substring("banana");
    // 位置 1 の "ana" は位置 3 にも現れ、"anan" は一意。
    assert((len == std::vector<int>{1, 4, 3, -1, -1, -1}));
}
```

<a name="example-prefix-substring-lcs"></a>

## 接頭辞と部分文字列の最長共通部分列をまとめて求める
各 `{a, l, r}` は `s[0,a)` と `t[l,r)` の LCS 長を表します。クエリを先にまとめて渡すと、入力順に長さが返ります。空の接頭辞・空区間の答えは 0 です。1 組だけなら `lcs_length` の方が簡単です。

`m = |s|, n = |t|`、クエリ数を `q` として、時間は `O(m+n+(mn+q) log(n+2))`、追加空間は `O(m+n+q)` です。

```cpp
#include "string/prefix_substring_lcs.hpp"
#include <cassert>
#include <vector>

int main() {
    // "abc" と "adbc"、"ab" と "dbc"、"abc" と空文字列の順。
    auto ans = prefix_substring_lcs("abc", "xadbc", {{3, 1, 5}, {2, 2, 5}, {3, 2, 2}});
    assert((ans == std::vector{3, 1, 0}));
}
```

<a name="example-palindromic-deque"></a>

## 両端を更新しながら回文の種類数と最長回文長を求める
`PalindromicDeque` は空でない回文部分文字列の種類数と、最長の回文接頭辞・接尾辞の**長さ**を返します。空文字列ではいずれも 0 です。削除は空でないときだけ行います。既定は英小文字で、文字種数を固定すると各操作は償却 O(1) です。削除した回文の遷移も再利用するため、空間はこれまでの追加回数に対し線形です。

```cpp
#include "string/palindromic_deque.hpp"
#include <cassert>

int main() {
    PalindromicDeque q;
    q.push_back('b');
    q.push_front('a');
    q.push_back('a');
    q.push_back('a');  // abaa
    assert(q.distinct_count() == 4);  // a, b, aa, aba
    assert(q.longest_prefix_length() == 3 && q.longest_suffix_length() == 2);
    q.pop_front();  // baa
    assert(q.distinct_count() == 3 && q.longest_prefix_length() == 1);
    q.pop_back();   // ba
    assert(q.longest_suffix_length() == 1);
}
```
