#pragma once
#include <array>
#include <cassert>
#include <iostream>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

// BASE から連続する ALPHABET_SIZE 種類の文字列の多重集合。空文字も可。個数・ノード数は int の範囲。
// 文字種数を定数として、n 語・総長 L からの構築 O(1+n+L)、挿入は償却 O(1+語長)、
// 削除・接頭辞の検索は O(1+語長)。削除後も作ったノードは保持し、空間はノード数に比例する。
template <int ALPHABET_SIZE = 26, char BASE = 'a'>
struct Trie {
    struct Node {
        std::array<int, ALPHABET_SIZE> next;
        int exist_count = 0;    // このノードで終了する単語数
        int subtree_count = 0;  // このノードを通過する単語の総数
        int word_id = -1;       // 単語に付与された固有ID（不要なら -1）

        Node() { next.fill(-1); }
    };

    std::vector<Node> nodes;

    Trie() {
        nodes.emplace_back();  // ルートノード (index: 0)
    }

    // 配列の添字を ID として登録する。同じ単語の get_id は最後の添字を返す。
    explicit Trie(const std::vector<std::string>& words) : Trie() {
        for (int i = 0; i < int(words.size()); ++i) insert(words[i], i);
    }

    // ノード数の事前確保（メモリ再確保のオーバーヘッドを削減）
    void reserve(int max_nodes) { nodes.reserve(max_nodes); }

    // ツリーの初期化
    void clear() {
        nodes.clear();
        nodes.emplace_back();
    }

    // 単語の追加 (ID指定可能, count個追加) - O(|word|)
    void insert(std::string_view word, int id = -1, int count = 1) {
        int node_id = 0;
        nodes[node_id].subtree_count += count;

        for (char ch : word) {
            int c = ch - BASE;
            assert(0 <= c && c < ALPHABET_SIZE);
            if (nodes[node_id].next[c] == -1) {
                nodes[node_id].next[c] = static_cast<int>(nodes.size());
                nodes.emplace_back();
            }
            node_id = nodes[node_id].next[c];
            nodes[node_id].subtree_count += count;
        }
        nodes[node_id].exist_count += count;
        if (id != -1) {
            nodes[node_id].word_id = id;
        }
    }

    // 単語の削除 (存在する場合のみ count 個削除) - O(|word|)
    bool erase(std::string_view word, int count = 1) {
        if (this->count(word) < count) return false;

        int node_id = 0;
        nodes[node_id].subtree_count -= count;

        for (char ch : word) {
            int c = ch - BASE;
            node_id = nodes[node_id].next[c];
            nodes[node_id].subtree_count -= count;
        }
        nodes[node_id].exist_count -= count;
        if (nodes[node_id].exist_count == 0) {
            nodes[node_id].word_id = -1;
        }
        return true;
    }

    // ノード v から文字 ch の辺を 1 回たどる。v は有効なノード番号 (根は 0) または -1。
    // 辺がない・文字が範囲外・v == -1 なら -1。erase 後も構造上の辺は残る。時間・空間 O(1)。
    int step(int v, char ch) const {
        assert(v == -1 || (0 <= v && v < node_count()));
        int c = ch - BASE;
        if (v == -1 || c < 0 || c >= ALPHABET_SIZE) return -1;
        return nodes[v].next[c];
    }

    // 指定した接頭辞の構造上のノード番号を取得 (存在しない場合は -1、空なら 0) - O(|prefix|)
    int find(std::string_view prefix) const {
        int node_id = 0;
        for (char ch : prefix) {
            node_id = step(node_id, ch);
            if (node_id == -1) return -1;
        }
        return node_id;
    }

    // 単語の完全一致数を取得 - O(|word|)
    int count(std::string_view word) const {
        int node_id = find(word);
        return (node_id == -1) ? 0 : nodes[node_id].exist_count;
    }

    // 単語が存在するか判定 - O(|word|)
    bool contains(std::string_view word) const { return count(word) > 0; }

    // 単語のIDを取得 (存在しない場合は -1) - O(|word|)
    int get_id(std::string_view word) const {
        int node_id = find(word);
        return (node_id == -1) ? -1 : nodes[node_id].word_id;
    }

    // 指定した接頭辞から始まる単語の総数を取得 - O(|prefix|)
    int count_prefix(std::string_view prefix) const {
        int node_id = find(prefix);
        return (node_id == -1) ? 0 : nodes[node_id].subtree_count;
    }

    // word との共通接頭辞を持つ登録語が min_count 個以上となる最大の長さ。該当なしなら 0。
    int longest_prefix_length(std::string_view word, int min_count = 1) const {
        assert(min_count >= 1);
        int v = 0, len = 0;
        for (char c : word) {
            v = step(v, c);
            if (v == -1 || nodes[v].subtree_count < min_count) break;
            ++len;
        }
        return len;
    }

    // word の接頭辞になっている登録語の個数。空文字と完全一致も重複込みで数える。
    int count_prefixes_of(std::string_view word) const {
        int v = 0, count = nodes[0].exist_count;
        for (char c : word) {
            v = step(v, c);
            if (v == -1) break;
            count += nodes[v].exist_count;
        }
        return count;
    }

    // 辞書順で k 番目 (0-indexed) に小さい文字列を取得 - O(|word| * ALPHABET_SIZE)
    std::optional<std::string> kth_element(int k) const {
        if (k < 0 || k >= size()) return std::nullopt;

        int node_id = 0;
        std::string result = "";

        while (true) {
            if (k < nodes[node_id].exist_count) {
                return result;  // 現在のノードで終わる単語にヒット
            }
            k -= nodes[node_id].exist_count;

            for (int c = 0; c < ALPHABET_SIZE; ++c) {
                int next_id = nodes[node_id].next[c];
                if (next_id == -1) continue;

                if (k < nodes[next_id].subtree_count) {
                    result += static_cast<char>(BASE + c);
                    node_id = next_id;
                    break;
                }
                k -= nodes[next_id].subtree_count;
            }
        }
    }

    // --- 部分文字列検索用機能 (Suffix Trie) ---

    // 文字列の全接尾辞を登録する - O(|word|^2)
    void insert_suffixes(std::string_view word) {
        for (int i = 0; i < static_cast<int>(word.size()); ++i) {
            insert(word.substr(i));
        }
    }

    // 部分文字列として含まれているか判定 - O(|pattern|)
    bool contains_substring(std::string_view pattern) const { return find(pattern) != -1; }

    // --- 情報取得 ---

    // 挿入されている単語の総数
    int size() const { return nodes[0].subtree_count; }

    // 作成されたノード総数
    int node_count() const { return static_cast<int>(nodes.size()); }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int i = 0; i < size(); ++i) {
            if (i) std::cerr << ' ';
            std::cerr << '"' << *kth_element(i) << '"';
        }
        std::cerr << "]\n";
#endif
    }
};
