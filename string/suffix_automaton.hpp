#pragma once
#include <array>
#include <cassert>
#include <iostream>
#include <string_view>
#include <vector>

// 接尾辞オートマトン。末尾に文字を追加しながら空でない部分文字列の種類数や出現位置を調べる。
// 本文は Base から連続する Sigma 種類（既定は英小文字）。本文長 n の 2 倍が int に収まること。
// 構築時間・空間 O((n+1)×Sigma)、push_back は償却 O(Sigma)、distinct_count は O(1)。
// 長さ m のパターンの find・contains・count は O(m+1)。構築・追加後の初回の出現回数集計に
// 別途 O(n+1) 時間・空間が必要。空パターンの初出は 0、出現回数は n+1。
template <int Sigma = 26, char Base = 'a'>
struct SuffixAutomaton {
    static_assert(Sigma > 0 && static_cast<unsigned char>(Base) + long(Sigma) <= 256);

    SuffixAutomaton() : nodes_(1) {}
    explicit SuffixAutomaton(std::string_view s) : SuffixAutomaton() {
        for (char ch : s) push_back(ch);
    }

    void push_back(char ch) {
        int c = index(ch);
        assert(0 <= c && c < Sigma);
        int p = last_, cur = int(nodes_.size()), n = nodes_[p].len + 1;
        nodes_.push_back(Node{{}, n, 0, n});
        while (p != -1 && !nodes_[p].to[c]) {
            nodes_[p].to[c] = cur;
            p = nodes_[p].link;
        }
        if (p != -1) {
            int q = nodes_[p].to[c];
            if (nodes_[p].len + 1 == nodes_[q].len) {
                nodes_[cur].link = q;
            } else {
                // q の短い文字列を切り出す。初出の右端は q と共通。
                int clone = int(nodes_.size());
                nodes_.push_back(nodes_[q]);
                nodes_[clone].len = nodes_[p].len + 1;
                while (p != -1 && nodes_[p].to[c] == q) {
                    nodes_[p].to[c] = clone;
                    p = nodes_[p].link;
                }
                nodes_[q].link = nodes_[cur].link = clone;
            }
        }
        distinct_ += n - nodes_[nodes_[cur].link].len;
        last_ = cur;
    }

    long distinct_count() const { return distinct_; }

    // 初出の開始位置。見つからない場合や文字種の範囲外を含む場合は -1。
    int find(std::string_view pattern) const {
        int v = state(pattern);
        return v == -1 ? -1 : nodes_[v].end - int(pattern.size());
    }

    bool contains(std::string_view pattern) const { return state(pattern) != -1; }

    // 重なりも含む。集計後も文字を追加できる。
    int count(std::string_view pattern) const {
        int v = state(pattern);
        if (v == -1) return 0;
        aggregate();
        return freq_[v];
    }

    void dump() const {
#ifdef LOCAL
        aggregate();
        for (int v = 0; v < int(nodes_.size()); ++v)
            std::cerr << v << " len=" << nodes_[v].len << " link=" << nodes_[v].link
                      << " count=" << freq_[v] << '\n';
#endif
    }

private:
    struct Node {
        std::array<int, Sigma> to{};  // 0 は遷移なし（根には遷移しない）
        int len = 0, link = -1, end = 0;
    };
    std::vector<Node> nodes_;
    int last_ = 0;
    long distinct_ = 0;
    mutable std::vector<int> freq_;

    static int index(char ch) {
        return static_cast<unsigned char>(ch) - static_cast<unsigned char>(Base);
    }

    int state(std::string_view pattern) const {
        int v = 0;
        for (char ch : pattern) {
            int c = index(ch);
            if (c < 0 || c >= Sigma || !nodes_[v].to[c]) return -1;
            v = nodes_[v].to[c];
        }
        return v;
    }

    void aggregate() const {
        // 追加するたびに状態数が増えるので、前回と同じなら再集計は不要。
        if (freq_.size() == nodes_.size()) return;
        int size = int(nodes_.size());
        std::vector<int> pos(nodes_[last_].len + 1), order(size);
        for (const auto& v : nodes_) ++pos[v.len];
        for (int i = 1; i < int(pos.size()); ++i) pos[i] += pos[i - 1];
        freq_.resize(size);
        for (int v = 0; v < size; ++v) {
            order[--pos[nodes_[v].len]] = v;
            // 空を含む各接頭辞から 1 回ずつ寄与。複製された状態だけは len < end。
            freq_[v] = nodes_[v].len == nodes_[v].end;
        }
        for (int i = size - 1; i > 0; --i) {
            int v = order[i];
            freq_[nodes_[v].link] += freq_[v];
        }
    }
};
