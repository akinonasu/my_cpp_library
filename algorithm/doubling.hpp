#pragma once
#include <bit>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <type_traits>
#include <utility>
#include <vector>

// 遷移先は [0, n) または -1（遷移なし）。0 <= k <= max_k。
// 配列からは構築済み。頂点数から作る場合と set_next 後は、問い合わせ前に build() する。
// 重み付きでは op は結合的、e は単位元。辺の重みを移動順に合成する。
// L = 1 + log(max_k + 1)。構築・空間 O(nL)、設定 O(1)、問い合わせ O(L)。
template <class S = void, class Op = std::nullptr_t>
struct Doubling {
   private:
    static constexpr bool weighted = !std::is_void_v<S>;
    using Value = std::conditional_t<weighted, S, std::nullptr_t>;

    long max_k_;
    std::vector<std::vector<int>> next_;
    std::vector<std::vector<Value>> prod_;
    Op op_;
    Value e_;
    bool built_ = false;

   public:
    struct JumpResult {
        int to;
        Value val;
    };

    struct MaxJumpResult {
        int to;
        Value val;
        long step;
    };

    Doubling(int n, long max_k, Op op, Value e) : max_k_(max_k), op_(op), e_(e) {
        assert(n >= 0 && max_k >= 0);
        int levels = max_k == 0 ? 1 : std::bit_width(static_cast<unsigned long>(max_k));
        next_.assign(levels, std::vector<int>(n, -1));
        if constexpr (weighted) prod_.assign(levels, std::vector<Value>(n, e));
    }

    Doubling() : Doubling(0, 0) {}
    Doubling(int n, long max_k) : Doubling(n, max_k, nullptr, nullptr) {}

    template <class I = int>
    Doubling(const std::vector<I>& next, long max_k) : Doubling(int(next.size()), max_k) {
        for (int i = 0; i < int(next.size()); ++i)
            set_next(i, next[i]);
        build();
    }

    template <class I = int>
    Doubling(const std::vector<I>& next, const std::vector<Value>& val, long max_k, Op op, Value e)
        : Doubling(int(next.size()), max_k, op, e) {
        assert(next.size() == val.size());
        for (int i = 0; i < int(next.size()); ++i)
            set_next(i, next[i], val[i]);
        build();
    }

    void set_next(int from, int to, Value val) {
        assert(0 <= from && from < int(next_[0].size()));
        assert(-1 <= to && to < int(next_[0].size()));
        next_[0][from] = to;
        if constexpr (weighted) prod_[0][from] = val;
        built_ = false;
    }

    void set_next(int from, int to) { set_next(from, to, e_); }

    void build() {
        for (int b = 1; b < int(next_.size()); ++b) {
            for (int v = 0; v < int(next_[0].size()); ++v) {
                int mid = next_[b - 1][v];
                next_[b][v] = mid == -1 ? -1 : next_[b - 1][mid];
                if constexpr (weighted) {
                    if (next_[b][v] != -1) prod_[b][v] = op_(prod_[b - 1][v], prod_[b - 1][mid]);
                }
            }
        }
        built_ = true;
    }

    // k 歩先の頂点（重み付きは {頂点, 積}）。進めなければ -1 または {-1, e}。
    auto jump(int u, long k) const {
        assert(built_ && 0 <= u && u < int(next_[0].size()));
        assert(0 <= k && k <= max_k_);
        Value acc = e_;
        for (int b = 0; k > 0; ++b, k >>= 1) {
            if (!(k & 1)) continue;
            int v = next_[b][u];
            if (v == -1) {
                u = -1;
                acc = e_;
                break;
            }
            if constexpr (weighted) acc = op_(acc, prod_[b][u]);
            u = v;
        }
        if constexpr (weighted)
            return JumpResult{u, acc};
        else
            return u;
    }

    // pred(到達頂点) または pred(積) が真となる最大歩数まで進む。上限省略時は max_k。
    // 判定は真から偽へ単調。重み付きは pred(e) が真であること。
    // 戻り値は {頂点, 歩数}、重み付きは {頂点, 積, 歩数}。
    template <class F>
    auto max_jump(int u, long limit, F pred) const {
        assert(built_ && 0 <= u && u < int(next_[0].size()));
        assert(0 <= limit && limit <= max_k_);
        if constexpr (weighted) {
            assert(pred(e_));
        } else {
            if (!pred(u)) return std::pair<int, long>{u, 0};
        }
        long step = 0;
        Value acc = e_;
        for (int b = int(next_.size()) - 1; b >= 0; --b) {
            long width = 1L << b;
            int v = next_[b][u];
            if (v == -1 || width > limit - step) continue;
            if constexpr (weighted) {
                Value val = op_(acc, prod_[b][u]);
                if (!pred(val)) continue;
                acc = val;
            } else if (!pred(v)) {
                continue;
            }
            u = v;
            step += width;
        }
        if constexpr (weighted)
            return MaxJumpResult{u, acc, step};
        else
            return std::pair<int, long>{u, step};
    }

    template <class F>
    auto max_jump(int u, F pred) const {
        return max_jump(u, max_k_, pred);
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int i = 0; i < int(next_[0].size()); ++i) {
            if (i) std::cerr << ' ';
            std::cerr << next_[0][i];
            if constexpr (weighted) std::cerr << '(' << prod_[0][i] << ')';
        }
        std::cerr << "]\n";
#endif
    }
};

template <class Op, class S>
Doubling(int, long, Op, S) -> Doubling<S, Op>;

template <class I, class S, class Op>
Doubling(const std::vector<I>&, const std::vector<S>&, long, Op, std::type_identity_t<S>) -> Doubling<S, Op>;

// 旧 DoublingMonoid の戻り値と max_step に対応。構築・計算量は Doubling と同じ。
template <class S, class Op>
struct DoublingMonoid : Doubling<S, Op> {
    using Doubling<S, Op>::Doubling;

    struct StepResult {
        long step;
        int to;
        S prod;
    };

    std::pair<int, S> jump(int u, long k) const {
        auto [to, val] = Doubling<S, Op>::jump(u, k);
        return {to, val};
    }

    template <class F>
    StepResult max_step(int u, long limit, F pred) const {
        auto [to, val, step] = this->max_jump(u, limit, pred);
        return {step, to, val};
    }
};

template <class I, class S, class Op>
DoublingMonoid(const std::vector<I>&, const std::vector<S>&, long, Op, std::type_identity_t<S>) -> DoublingMonoid<S, Op>;
