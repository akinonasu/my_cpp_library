#pragma once
#include <array>
#include <cassert>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

// 複数パターンの一括検索。文字は Base から連続する Sigma 種類（既定は英小文字）。
// add で全パターンを登録後に build を 1 回呼ぶ。配列を渡して構築すれば build まで行う。
// 重複も別 ID とし、空パターンは長さ n の本文の全 n+1 境界に一致する。n+1 は int に収まること。
// 状態数 V、パターン数 k、総長 L。登録・構築の合計は時間 O(L+V×Sigma+k)、空間 O(V×Sigma+k)。
// count は時間 O(n+V+k)、追加空間 O(V+k)。列挙は出力数を z として時間 O(n+z)、追加空間 O(1)。
// next, match_count, state_count は O(1)。状態番号は [0, V)、初期状態は 0。
template <int Sigma = 26, char Base = 'a'>
struct AhoCorasick {
    AhoCorasick() = default;
    explicit AhoCorasick(const std::vector<std::string>& patterns) {
        for (const auto& s : patterns) add(s);
        build();
    }

    int state_count() const { return int(nodes_.size()); }

    // 登録順に 0 から付けた ID を返す。
    int add(std::string_view pattern) {
        assert(order_.empty());
        int v = 0;
        for (char ch : pattern) {
            int c = index(ch);
            if (nodes_[v].to[c] == -1) {
                nodes_[v].to[c] = state_count();
                nodes_.emplace_back();
            }
            v = nodes_[v].to[c];
        }
        int id = int(length_.size());
        nodes_[v].ids.push_back(id);
        length_.push_back(int(pattern.size()));
        return id;
    }

    void build() {
        assert(order_.empty());
        order_.push_back(0);
        for (int i = 0; i < int(order_.size()); ++i) {
            int v = order_[i];
            auto& node = nodes_[v];
            node.matches = int(node.ids.size());
            if (v != 0) {
                const auto& f = nodes_[node.fail];
                node.matches += f.matches;
                node.output = f.ids.empty() ? f.output : node.fail;
            }
            for (int c = 0; c < Sigma; ++c) {
                int& u = node.to[c];
                int fallback = v == 0 ? 0 : nodes_[node.fail].to[c];
                if (u == -1) {
                    u = fallback;
                } else {
                    nodes_[u].fail = fallback;
                    order_.push_back(u);
                }
            }
        }
    }

    int next(int v, char ch) const {
        assert(!order_.empty() && 0 <= v && v < state_count());
        return nodes_[v].to[index(ch)];
    }

    // 現在位置で終わるパターン数。禁止語を避ける DP などに使える。
    int match_count(int v) const {
        assert(!order_.empty() && 0 <= v && v < state_count());
        return nodes_[v].matches;
    }

    // 各 ID の出現回数。出現位置を列挙せず、失敗リンクを通して訪問回数を集計する。
    std::vector<int> count(std::string_view text) const {
        assert(!order_.empty());
        std::vector<int> visits(state_count()), ans(length_.size());
        int v = 0;
        ++visits[0];
        for (char ch : text) {
            v = next(v, ch);
            ++visits[v];
        }
        for (int i = state_count() - 1; i >= 0; --i) {
            int u = order_[i];
            for (int id : nodes_[u].ids) ans[id] = visits[u];
            if (u != 0) visits[nodes_[u].fail] += visits[u];
        }
        return ans;
    }

    // 一致するたびに f(id, l, r) を呼ぶ。区間は [l, r)、右端の昇順。
    template <class F>
    void for_each_match(std::string_view text, F f) const {
        assert(!order_.empty());
        int v = 0;
        for (int r = 0; r <= int(text.size()); ++r) {
            if (r > 0) v = next(v, text[r - 1]);
            for (int u = v; u != -1; u = nodes_[u].output) {
                for (int id : nodes_[u].ids) f(id, r - length_[id], r);
            }
        }
    }

    void dump() const {
#ifdef LOCAL
        for (int v = 0; v < state_count(); ++v) {
            std::cerr << v << " fail=" << nodes_[v].fail << " ids=[";
            for (int i = 0; i < int(nodes_[v].ids.size()); ++i) {
                if (i) std::cerr << ' ';
                std::cerr << nodes_[v].ids[i];
            }
            std::cerr << "]\n";
        }
#endif
    }

private:
    struct Node {
        std::array<int, Sigma> to;
        std::vector<int> ids;
        int fail = 0, output = -1, matches = 0;
        Node() { to.fill(-1); }
    };
    std::vector<Node> nodes_{1};
    std::vector<int> length_, order_;

    static int index(char ch) {
        int c = static_cast<unsigned char>(ch) - static_cast<unsigned char>(Base);
        assert(0 <= c && c < Sigma);
        return c;
    }
};
