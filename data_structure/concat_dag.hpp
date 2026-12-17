#pragma once

#include <bit>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <limits>
#include <vector>

// 列を展開せず、連結元を共有して任意の位置の要素を取り出す。
// singleton(x) は 1 要素の列、concat(l, r) は既存の 2 列を順に並べた列を登録し、
// 追加順に 0 から振った ID を返す。各列は先頭 cap 要素まで保持する（cap >= 1）。
// size() は登録数 N（int に収まること）、length(id) は保持した長さ。get の位置は 0 始まり。
// 構築・size・length は O(1)、singleton は償却 O(1)、concat は償却 O(log N)、
// get は O(log(N+1) log(cap+1))。空間 O(N log(N+1))。T のコピーは O(1) とする。
template <class T>
struct ConcatDag {
    explicit ConcatDag(long cap = std::numeric_limits<long>::max()) : cap_(cap) {
        assert(cap >= 1);
    }

    int size() const { return int(nodes_.size()); }

    long length(int id) const {
        assert(0 <= id && id < size());
        return nodes_[id].len;
    }

    int singleton(const T& x) {
        assert(size() < std::numeric_limits<int>::max());
        values_.push_back(x);
        nodes_.push_back({1, 0, 0, -1, int(values_.size()) - 1, 0});
        return size() - 1;
    }

    int concat(int l, int r) {
        assert(size() < std::numeric_limits<int>::max());
        long a = length(l), b = length(r);
        Node v{add(a, b), a, jumps_.size(), l, r, 0};

        // 長さの最上位ビットが親と同じ子を重い子とする。両方なら左を優先。
        long unit = long(std::bit_floor(static_cast<unsigned long>(v.len)));
        if (a >= unit || b >= unit) {
            int heavy = a >= unit ? l : r;
            long offset = heavy == l ? 0 : a;
            Jump j = make_jump(heavy, offset);
            const auto& h = nodes_[heavy];
            for (int k = 0;; ++k) {
                jumps_.push_back(j);
                ++v.levels;
                const auto& next = nodes_[j.to];
                if (!next.levels) break;
                // 2^k 辺に満たなければ重い辺の終端まで飛ぶ。末尾は常に終端を指す。
                auto tail = jumps_[next.first + (k < next.levels ? k : next.levels - 1)];
                j = make_jump(tail.to, add(j.offset, tail.offset));
            }
            // 終端の直前で分岐する位置も、列の全長にかかわらず一度で判定できる。
            if (h.levels) {
                auto pred = jumps_[h.first + h.levels];
                jumps_.push_back(make_jump(pred.to, add(offset, pred.offset)));
            } else {
                jumps_.push_back(make_jump(size(), 0, v.len));
            }
        }
        nodes_.push_back(v);
        return size() - 1;
    }

    T get(int id, long pos) const {
        assert(0 <= pos && pos < length(id));
        while (true) {
            const Node* v = &nodes_[id];
            if (v->levels) {
                const Jump* row = jumps_.data() + v->first;
                auto jump = [&](const Jump& j) {
                    if (j.offset <= pos && pos < j.end) {
                        pos -= j.offset;
                        v = &nodes_[j.to];
                        return true;
                    }
                    return false;
                };
                int k = v->levels - 1;
                if (!jump(row[k]) && !jump(row[k + 1])) {
                    // pos を含む限り、重い子へ 2^k 回まとめて降りる。
                    while (--k >= 0) {
                        if (jump(row[k])) {
                            row = jumps_.data() + v->first;
                            if (k > v->levels) k = v->levels;
                        }
                    }
                }
            }
            if (v->left < 0) return values_[v->right];

            // 残る移動では長さの最上位ビットが下がる。両方が同じで右に行く場合だけは
            // 例外だが、移動後は pos < unit となり同じ桁では二度起こらない。
            if (pos < v->split) {
                id = v->left;
            } else {
                id = v->right;
                pos -= v->split;
            }
        }
    }

    // 展開せず、各列の長さと連結元または要素を表示する。
    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int id = 0; id < size(); ++id) {
            if (id) std::cerr << ' ';
            const auto& v = nodes_[id];
            std::cerr << id << ':' << v.len << '=';
            if (v.left >= 0) {
                std::cerr << '(' << v.left << ',' << v.right << ')';
            } else if constexpr (requires { std::cerr << values_[v.right]; }) {
                std::cerr << values_[v.right];
            } else {
                std::cerr << "leaf";
            }
        }
        std::cerr << "]\n";
#endif
    }

   private:
    struct Jump {
        long offset, end;
        int to;
    };
    struct Node {
        long len, split;
        std::size_t first;
        int left, right;  // 葉では left = -1、right は values_ の添字。
        int levels;
    };

    long cap_;
    std::vector<Node> nodes_;
    std::vector<Jump> jumps_;
    std::vector<T> values_;

    // 長さだけでなく、何段も右に進むときの開始位置の和も飽和させる。
    long add(long a, long b) const { return a > cap_ - b ? cap_ : a + b; }

    Jump make_jump(int to, long offset, long len) const {
        return {offset, add(offset, len), to};
    }

    Jump make_jump(int to, long offset) const {
        return make_jump(to, offset, nodes_[to].len);
    }
};
