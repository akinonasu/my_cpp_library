#pragma once
#include <array>
#include <cassert>
#include <deque>
#include <iostream>

// 両端の追加・削除に対応する回文木。空でない回文の種類数と両端の最長回文長を返す（空なら全て 0）。
// 文字は Base から連続する Sigma 種類。削除は非空時のみ。これまでの追加回数 + 2 は int に収まること。
// 初期化は O(Sigma)、追加は償却 O(Sigma)、削除・問い合わせは O(1)。削除後も遷移を再利用する。
// これまでの最大長 n、これまでに現れた回文の種類数 D に対し空間 O(n+(D+2)×Sigma)。
template <int Sigma = 26, char Base = 'a'>
struct PalindromicDeque {
    static_assert(Sigma > 0 && static_cast<unsigned char>(Base) + long(Sigma) <= 256);

    PalindromicDeque() : nodes_(2) { nodes_[0].len = -1; }

    int size() const { return int(text_.size()); }
    bool empty() const { return text_.empty(); }
    int distinct_count() const { return distinct_; }
    int longest_prefix_length() const { return nodes_[longest(0)].len; }
    int longest_suffix_length() const { return nodes_[longest(1)].len; }

    void push_front(char ch) { push(0, ch); }
    void push_back(char ch) { push(1, ch); }
    void pop_front() { pop(0); }
    void pop_back() { pop(1); }

    void dump() const {
#ifdef LOCAL
        for (const auto& p : text_) std::cerr << p.ch;
        std::cerr << '\n';
#endif
    }

   private:
    // 0 は長さ -1 の仮想根、1 は空文字列。to[c] は両端を c で囲んだ回文。
    struct Node {
        std::array<int, Sigma> to{}, direct{};
        int len = 0, link = 0, refs = 0;
    };
    // 始点・終点のどちらを固定しても最長となる回文だけを、その両端に記録する。
    struct Position {
        char ch;
        int surface[2] = {1, 1};
    };
    std::deque<Node> nodes_;
    std::deque<Position> text_;
    int distinct_ = 0;

    static int symbol(char ch) {
        int c = static_cast<unsigned char>(ch) - static_cast<unsigned char>(Base);
        assert(0 <= c && c < Sigma);
        return c;
    }

    // side = 0 は先頭、1 は末尾。操作する端を先頭とみなして左右を共通化する。
    Position& at(int side, int i) { return text_[side == 0 ? i : size() - 1 - i]; }

    int longest(int side) const {
        if (empty()) return 1;
        return (side == 0 ? text_.front() : text_.back()).surface[side];
    }

    int extend(int side, int inner, int c) {
        if (nodes_[inner].to[c]) return nodes_[inner].to[c];
        int id = int(nodes_.size());
        Node& v = nodes_.emplace_back();
        v.len = nodes_[inner].len + 2;
        v.link = inner == 0 ? 1 : nodes_[nodes_[inner].direct[c]].to[c];
        // direct[x] は直後に x が続く最長の真の回文接頭辞。link 自身の分だけ上書きする。
        const Node& w = nodes_[v.link];
        v.direct = w.direct;
        v.direct[symbol(at(side, w.len).ch)] = v.link;
        nodes_[inner].to[c] = id;
        return id;
    }

    void push(int side, char ch) {
        int c = symbol(ch);
        int inner = longest(side);
        int len = nodes_[inner].len;
        if (len == size() || at(side, len).ch != ch) inner = nodes_[inner].direct[c];
        if (side == 0)
            text_.push_front({ch});
        else
            text_.push_back({ch});

        int v = extend(side, inner, c);
        int w = nodes_[v].link;
        int n = nodes_[v].len;
        at(side, 0).surface[side] = v;
        at(side, n - 1).surface[1 - side] = v;
        // v と終点を共有する真の回文のうち、直前まで表に出ていた可能性があるのは w だけ。
        if (w != 1) {
            int& old = at(side, n - nodes_[w].len).surface[side];
            if (old == w) old = 1;
        }

        // refs は各位置で始まる回文のうち v が最長となる回数と、v に link する現存節点数の和。
        // 前者は v の出現数からそれらの子の出現数を引いた値なので、左右どちらから数えても同じ。
        if (nodes_[v].refs++ == 0) {
            ++distinct_;
            ++nodes_[w].refs;
        }
    }

    void pop(int side) {
        assert(!empty());
        int v = longest(side);
        int w = nodes_[v].link;
        int n = nodes_[v].len;
        int& end = at(side, n - 1).surface[1 - side];
        end = 1;
        if (w != 1) {
            // w の始点からさらに長い回文が伸びていなければ、隠れていた w を両端に復元する。
            int& start = at(side, n - nodes_[w].len).surface[side];
            if (start == 1) start = end = w;
        }
        // w は v の反対端にも出現するので、消え得るのは v だけ。
        if (--nodes_[v].refs == 0) {
            --distinct_;
            --nodes_[w].refs;
        }
        if (side == 0)
            text_.pop_front();
        else
            text_.pop_back();
    }
};
