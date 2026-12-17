#pragma once

#include <bit>
#include <cassert>
#include <iostream>
#include <limits>
#include <utility>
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
        nodes_.push_back({1, -1, int(values_.size()) - 1, {}});
        return size() - 1;
    }

    int concat(int l, int r) {
        assert(size() < std::numeric_limits<int>::max());
        long a = length(l), b = length(r);
        Node v{add(a, b), l, r, {}};

        // 大きく偏った連結だけを高速化する。長さが親の 7/8 以上の子を重い子とし、
        // 両方なら左を優先。飽和前に重い子の兄弟へ進めば長さは 1/8 以下になる。
        long threshold = v.len - v.len / 8;
        if (a >= threshold || b >= threshold) {
            v.jump.reserve(std::bit_width(unsigned(size())) + 1);
            Jump j = a >= threshold ? Jump{l, 0} : Jump{r, a};
            for (int k = 0;; ++k) {
                v.jump.push_back(j);
                const auto& next = nodes_[j.to].jump;
                if (next.empty()) break;
                // 2^k 辺に満たなければ重い辺の終端まで飛ぶ。末尾は常に終端を指す。
                auto tail = k < int(next.size()) ? next[k] : next.back();
                j = {tail.to, add(j.offset, tail.offset)};
            }
        }
        nodes_.push_back(std::move(v));
        return size() - 1;
    }

    T get(int id, long pos) const {
        assert(0 <= pos && pos < length(id));
        while (true) {
            // pos を含む限り、重い子へ 2^k 回まとめて降りる。
            for (int k = int(nodes_[id].jump.size()) - 1; k >= 0; --k) {
                const auto& jump = nodes_[id].jump;
                if (k >= int(jump.size())) continue;
                auto [to, offset] = jump[k];
                if (pos >= offset && pos - offset < nodes_[to].len) {
                    id = to;
                    pos -= offset;
                    if (nodes_[to].jump.empty()) break;
                }
            }
            const auto& v = nodes_[id];
            if (v.left < 0) return values_[v.right];

            // 残る移動では長さが 7/8 未満になる。例外は両方が条件を満たすときの右移動。
            // その後は pos < cap / 8 なので、同じ例外は二度起こらない。
            long split = nodes_[v.left].len;
            if (pos < split) {
                id = v.left;
            } else {
                id = v.right;
                pos -= split;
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
        int to;
        long offset;
    };
    struct Node {
        long len;
        int left, right;  // 葉では left = -1、right は values_ の添字。
        std::vector<Jump> jump;
    };

    long cap_;
    std::vector<Node> nodes_;
    std::vector<T> values_;

    // 長さだけでなく、何段も右に進むときの開始位置の和も飽和させる。
    long add(long a, long b) const { return a > cap_ - b ? cap_ : a + b; }
};
