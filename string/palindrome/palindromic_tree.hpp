#pragma once
#include <array>
#include <cassert>
#include <iostream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// 回文木 (Eertree)。異なる空でない回文部分文字列に初出順で ID 0, 1, ... を付ける。
// 文字は Base から連続する Sigma 種類（既定は英小文字）。文字列長 n に対し n+2 が int に収まること。
// D 種類の回文を持つとき、構築時間・空間 O(n+(D+2)×Sigma)。push_back は償却 O(Sigma)。
// occurrences は時間・追加空間 O(D)、他の問い合わせは O(1)。
template <int Sigma = 26, char Base = 'a'>
struct PalindromicTree {
    static_assert(Sigma > 0 && static_cast<unsigned char>(Base) + long(Sigma) <= 256);

    PalindromicTree() : nodes_(2) {
        // 内部の 0 は長さ -1 の仮想根、1 は空文字列。公開 ID は根を除いて振る。
        nodes_[0].len = -1;
    }

    explicit PalindromicTree(std::string_view s) : PalindromicTree() {
        for (char ch : s) push_back(ch);
    }

    int distinct_count() const { return int(nodes_.size()) - 2; }
    int longest_suffix() const { return last_ - 2; }  // 最長回文接尾辞の ID。空なら -1。

    // 末尾に 1 文字追加し、追加後の最長回文接尾辞の ID を返す。
    int push_back(char ch) {
        int c = static_cast<unsigned char>(ch) - static_cast<unsigned char>(Base);
        assert(0 <= c && c < Sigma);
        int i = int(s_.size());
        s_.push_back(ch);
        // 直前の回文接尾辞のうち、両端を ch で囲める最長のものを探す。
        auto extendable = [&](int v) {
            while (true) {
                int l = i - 1 - nodes_[v].len;
                if (l >= 0 && s_[l] == ch) return v;
                v = nodes_[v].link;
            }
        };
        int v = extendable(last_);
        if (!nodes_[v].to[c]) {
            int len = nodes_[v].len + 2;
            int link = len == 1 ? 1 : nodes_[extendable(nodes_[v].link)].to[c];
            nodes_[v].to[c] = int(nodes_.size());
            nodes_.push_back(Node{{}, len, link, i + 1});
        }
        last_ = nodes_[v].to[c];
        ++nodes_[last_].hits;
        return longest_suffix();
    }

    int length(int id) const { return node(id).len; }

    // 初出区間 [l, r)。
    std::pair<int, int> first_occurrence(int id) const {
        const auto& p = node(id);
        return {p.end - p.len, p.end};
    }

    // 自身を除く最長の空でない回文接尾辞の ID。なければ -1。
    int suffix_link(int id) const { return node(id).link - 2; }

    // ID ごとに重なりを含む出現回数を返す。集計後も文字の追加・再集計が可能。
    std::vector<int> occurrences() const {
        std::vector<int> count(distinct_count());
        // 接尾辞リンクは必ず小さい ID を指すので、逆順で各終端の寄与を伝播できる。
        for (int id = distinct_count() - 1; id >= 0; --id) {
            count[id] += node(id).hits;
            int p = suffix_link(id);
            if (p != -1) count[p] += count[id];
        }
        return count;
    }

    void dump() const {
#ifdef LOCAL
        auto count = occurrences();
        for (int id = 0; id < distinct_count(); ++id) {
            auto [l, r] = first_occurrence(id);
            std::cerr << id << " [" << l << ", " << r << ") link=" << suffix_link(id)
                      << " count=" << count[id] << '\n';
        }
#endif
    }

private:
    struct Node {
        std::array<int, Sigma> to{};
        int len = 0, link = 0, end = 0, hits = 0;
    };
    std::vector<Node> nodes_;
    std::string s_;
    int last_ = 1;

    const Node& node(int id) const {
        assert(0 <= id && id < distinct_count());
        return nodes_[id + 2];
    }
};
