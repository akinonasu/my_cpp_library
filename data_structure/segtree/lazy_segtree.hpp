#pragma once

#include <algorithm>
#include <bit>
#include <cassert>
#include <concepts>
#include <format>
#include <iostream>
#include <iterator>
#include <limits>
#include <type_traits>
#include <utility>
#include <vector>

namespace internal::lazy_ops {
template <class T>
struct AddMin;
template <class T>
struct AddMax;
template <class T>
struct Assignment;
template <class T>
struct UpdateMin;
template <class T>
struct UpdateMax;
}  // namespace internal::lazy_ops

// 遅延セグメント木。添字は 0 始まり、区間は半開区間 [l, r)。
// 事前条件:
//   - 0 <= n < 2^30（葉の右端を含めて添字を int で表す）
//   - (S, op, e) がモノイド、F が S 上の準同型写像の集合で id() が恒等写像であること
//   - composition(f, g) は f(g(x))（f が後、g が先）を表すこと
//   - max_right / min_left では g(e()) == true かつ g に単調性があること
//   - 長さ n だけを指定したときは leaf() で初期化する。既定値は e()。空区間の積は e()。
//   - RangeAddSum, RangeUpdateSum, RangeAffineSum の初期値は各要素 0、長さ 1。
// 計算量:
//   - 構築: 時間 O(N), 空間 O(N)
//   - set, get, prod, apply, max_right, min_left, first_at_least, first_at_most: 時間 O(log N)
//   - all_prod: 時間 O(1)
template <class S, auto op, auto e, class F, auto mapping, auto composition, auto id, auto leaf = e>
struct LazySegTree {
   private:
    // std::cmp_less / cmp_greater で比較できる標準の符号付き・符号なし整数型。
    template <class T>
    static constexpr bool search_integer_ =
        std::is_same_v<T, signed char> || std::is_same_v<T, unsigned char> ||
        std::is_same_v<T, short> || std::is_same_v<T, unsigned short> ||
        std::is_same_v<T, int> || std::is_same_v<T, unsigned int> ||
        std::is_same_v<T, long> || std::is_same_v<T, unsigned long> ||
        std::is_same_v<T, long long> || std::is_same_v<T, unsigned long long>;

    template <class Ops, class Action>
    static constexpr bool is_builtin_extreme_ =
        std::is_same_v<LazySegTree, LazySegTree<S, Ops::op, Ops::e, Action, Ops::mapping, Ops::composition, Ops::id>>;

   public:
    LazySegTree() : LazySegTree(0) {}

    explicit LazySegTree(int n) : n_(n) {
        init();
        std::fill_n(d_.begin() + size_, n_, leaf());
        build();
    }

    explicit LazySegTree(const std::vector<S>& v) : n_(int(v.size())) {
        init();
        std::copy(v.begin(), v.end(), d_.begin() + size_);
        build();
    }

    template <class U>
        requires(!std::same_as<U, S> && std::constructible_from<S, U>)
    explicit LazySegTree(const std::vector<U>& v) : n_(int(v.size())) {
        init();
        for (int i = 0; i < n_; ++i) d_[size_ + i] = S(v[i]);
        build();
    }

    int size() const { return n_; }

    void set(int p, S x) {
        assert(0 <= p && p < n_);
        p += size_;
        for (int i = log_; i >= 1; --i)
            push(p >> i);
        d_[p] = x;
        for (int i = 1; i <= log_; ++i)
            update(p >> i);
    }

    S get(int p) {
        assert(0 <= p && p < n_);
        p += size_;
        for (int i = log_; i >= 1; --i)
            push(p >> i);
        return d_[p];
    }

    S prod(int l, int r) {
        assert(0 <= l && l <= r && r <= n_);
        if (l == r) return e();
        l += size_;
        r += size_;
        for (int i = log_; i >= 1; --i) {
            if (((l >> i) << i) != l) push(l >> i);
            if (((r >> i) << i) != r) push((r - 1) >> i);
        }
        S sml = e(), smr = e();
        while (l < r) {
            if (l & 1) sml = op(sml, d_[l++]);
            if (r & 1) smr = op(d_[--r], smr);
            l >>= 1;
            r >>= 1;
        }
        return op(sml, smr);
    }

    S all_prod() const { return d_[1]; }

    void apply(int p, F f) {
        assert(0 <= p && p < n_);
        p += size_;
        for (int i = log_; i >= 1; --i)
            push(p >> i);
        d_[p] = mapping(f, d_[p]);
        for (int i = 1; i <= log_; ++i)
            update(p >> i);
    }

    void apply(int l, int r, F f) {
        assert(0 <= l && l <= r && r <= n_);
        if (l == r) return;
        l += size_;
        r += size_;
        for (int i = log_; i >= 1; --i) {
            if (((l >> i) << i) != l) push(l >> i);
            if (((r >> i) << i) != r) push((r - 1) >> i);
        }
        {
            int l2 = l, r2 = r;
            while (l < r) {
                if (l & 1) all_apply(l++, f);
                if (r & 1) all_apply(--r, f);
                l >>= 1;
                r >>= 1;
            }
            l = l2;
            r = r2;
        }
        for (int i = 1; i <= log_; ++i) {
            if (((l >> i) << i) != l) update(l >> i);
            if (((r >> i) << i) != r) update((r - 1) >> i);
        }
    }

    template <class Pred>
    int max_right(int l, Pred g) {
        assert(0 <= l && l <= n_);
        assert(g(e()));
        if (l == n_) return n_;
        l += size_;
        for (int i = log_; i >= 1; --i)
            push(l >> i);
        S sm = e();
        do {
            while ((l & 1) == 0)
                l >>= 1;
            if (!g(op(sm, d_[l]))) {
                while (l < size_) {
                    push(l);
                    l = 2 * l;
                    if (g(op(sm, d_[l]))) {
                        sm = op(sm, d_[l]);
                        ++l;
                    }
                }
                return l - size_;
            }
            sm = op(sm, d_[l]);
            ++l;
        } while ((l & -l) != l);
        return n_;
    }

    // 整数の RangeAddMax / RangeUpdateMax 用。[l, r) で値が x 以上の最初の添字。なければ r。
    template <class T>
        requires (search_integer_<S> && search_integer_<T> &&
                  ((std::is_signed_v<S> && is_builtin_extreme_<internal::lazy_ops::AddMax<S>, S>) ||
                   is_builtin_extreme_<internal::lazy_ops::UpdateMax<S>, internal::lazy_ops::Assignment<S>>))
    int first_at_least(int l, int r, T x) {
        assert(0 <= l && l <= r && r <= n_);
        // 単位元も条件を満たすなら、どの要素も条件を満たす。
        if (l == r || !std::cmp_less(e(), x)) return l;
        return std::min(r, max_right(l, [x](S value) { return std::cmp_less(value, x); }));
    }

    // 整数の RangeAddMin / RangeUpdateMin 用。[l, r) で値が x 以下の最初の添字。なければ r。
    template <class T>
        requires (search_integer_<S> && search_integer_<T> &&
                  ((std::is_signed_v<S> && is_builtin_extreme_<internal::lazy_ops::AddMin<S>, S>) ||
                   is_builtin_extreme_<internal::lazy_ops::UpdateMin<S>, internal::lazy_ops::Assignment<S>>))
    int first_at_most(int l, int r, T x) {
        assert(0 <= l && l <= r && r <= n_);
        // 単位元も条件を満たすなら、どの要素も条件を満たす。
        if (l == r || !std::cmp_greater(e(), x)) return l;
        return std::min(r, max_right(l, [x](S value) { return std::cmp_greater(value, x); }));
    }

    template <class Pred>
    int min_left(int r, Pred g) {
        assert(0 <= r && r <= n_);
        assert(g(e()));
        if (r == 0) return 0;
        r += size_;
        for (int i = log_; i >= 1; --i)
            push((r - 1) >> i);
        S sm = e();
        do {
            --r;
            while (r > 1 && (r & 1))
                r >>= 1;
            if (!g(op(d_[r], sm))) {
                while (r < size_) {
                    push(r);
                    r = 2 * r + 1;
                    if (g(op(d_[r], sm))) {
                        sm = op(d_[r], sm);
                        --r;
                    }
                }
                return r + 1 - size_;
            }
            sm = op(d_[r], sm);
        } while ((r & -r) != r);
        return 0;
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << "LazySegTree (n=" << n_ << "): [";
        for (int i = 0; i < n_; ++i) {
            if (i > 0) std::cerr << ", ";
            int p = size_ + i;
            S val = d_[p];
            for (int k = 1; k <= log_; ++k)
                val = mapping(lz_[p >> k], val);
            std::cerr << val;
        }
        std::cerr << "]\n";
#endif
    }

   private:
    int n_;
    int size_;
    int log_;
    std::vector<S> d_;
    std::vector<F> lz_;

    void init() {
        assert(0 <= n_ && n_ < (1 << 30));
        size_ = static_cast<int>(std::bit_ceil(static_cast<unsigned>(n_)));
        log_ = std::countr_zero(static_cast<unsigned>(size_));
        d_.assign(2L * size_, e());
        lz_.assign(size_, id());
    }

    void build() {
        for (int i = size_ - 1; i >= 1; --i) update(i);
    }

    void update(int k) { d_[k] = op(d_[2 * k], d_[2 * k + 1]); }

    void all_apply(int k, F f) {
        d_[k] = mapping(f, d_[k]);
        if (k < size_) lz_[k] = composition(f, lz_[k]);
    }

    void push(int k) {
        all_apply(2 * k, lz_[k]);
        all_apply(2 * k + 1, lz_[k]);
        lz_[k] = id();
    }
};

// 区間和クエリ用ノード
template <class T>
struct SumNode {
    T sum = 0;
    T size = 0;
    SumNode() = default;
    static SumNode zero_leaf() { return {0, 1}; }
    SumNode(T val) : sum(val), size(1) {}
    SumNode(T sum, T size) : sum(sum), size(size) {}
    operator T() const { return sum; }
    friend std::ostream& operator<<(std::ostream& os, const SumNode& node) { return os << node.sum; }
};

template <class T>
struct std::formatter<SumNode<T>> : std::formatter<T> {
    auto format(const SumNode<T>& node, auto& ctx) const { return std::formatter<T>::format(node.sum, ctx); }
};

// アフィン変換用作用素 f(x) = a * x + b
template <class T>
struct Affine {
    T a = 1;
    T b = 0;
};

namespace internal::lazy_ops {

template <class T>
struct AddMin {
    static constexpr T inf = std::numeric_limits<T>::max() / 4;
    static constexpr T op(T a, T b) { return std::min(a, b); }
    static constexpr T e() { return inf; }
    static constexpr T mapping(T f, T s) { return (s >= inf ? inf : s + f); }
    static constexpr T composition(T f, T g) { return f + g; }
    static constexpr T id() { return 0; }
};

template <class T>
struct AddMax {
    static constexpr T inf = std::numeric_limits<T>::max() / 4;
    static constexpr T op(T a, T b) { return std::max(a, b); }
    static constexpr T e() { return -inf; }
    static constexpr T mapping(T f, T s) { return (s <= -inf ? -inf : s + f); }
    static constexpr T composition(T f, T g) { return f + g; }
    static constexpr T id() { return 0; }
};

template <class T>
struct AddSum {
    using S = SumNode<T>;
    static constexpr S op(S a, S b) { return {a.sum + b.sum, a.size + b.size}; }
    static constexpr S e() { return {0, 0}; }
    static constexpr S mapping(T f, S s) { return {s.sum + f * s.size, s.size}; }
    static constexpr T composition(T f, T g) { return f + g; }
    static constexpr T id() { return 0; }
};

// 組み込みの区間代入では空の作用と値 0 の代入を区別する。
template <class T>
struct Assignment {
    T value{};
    bool active = false;
    constexpr Assignment() = default;
    template <class U>
    constexpr Assignment(const U& x) : value(x), active(true) {}
};

template <class T>
struct UpdateMin {
    static constexpr T inf = std::numeric_limits<T>::max();
    using F = Assignment<T>;
    static constexpr T op(T a, T b) { return std::min(a, b); }
    static constexpr T e() { return inf; }
    static constexpr T mapping(F f, T s) { return f.active ? f.value : s; }
    static constexpr F composition(F f, F g) { return f.active ? f : g; }
    static constexpr F id() { return {}; }
};

template <class T>
struct UpdateMax {
    using F = Assignment<T>;
    static constexpr T op(T a, T b) { return std::max(a, b); }
    static constexpr T e() { return std::numeric_limits<T>::lowest(); }
    static constexpr T mapping(F f, T s) { return f.active ? f.value : s; }
    static constexpr F composition(F f, F g) { return f.active ? f : g; }
    static constexpr F id() { return {}; }
};

template <class T>
struct UpdateSum {
    using S = SumNode<T>;
    using F = Assignment<T>;
    static constexpr S op(S a, S b) { return {a.sum + b.sum, a.size + b.size}; }
    static constexpr S e() { return {0, 0}; }
    static constexpr S mapping(F f, S s) { return f.active ? S{f.value * s.size, s.size} : s; }
    static constexpr F composition(F f, F g) { return f.active ? f : g; }
    static constexpr F id() { return {}; }
};

template <class T>
struct AffineSum {
    using S = SumNode<T>;
    using F = Affine<T>;
    static constexpr S op(S a, S b) { return {a.sum + b.sum, a.size + b.size}; }
    static constexpr S e() { return {0, 0}; }
    static constexpr S mapping(F f, S s) { return {s.sum * f.a + f.b * s.size, s.size}; }
    static constexpr F composition(F f, F g) { return {f.a * g.a, f.a * g.b + f.b}; }
    static constexpr F id() { return {1, 0}; }
};

}  // namespace internal::lazy_ops

// 頻出 Lazy Segment Tree エイリアス（既定は long）。途中の積と和は T に収まること。
// RangeAddMin, RangeAddMax の要素の絶対値は更新後も numeric_limits<T>::max() / 4 未満とする。
// RangeUpdate 系は apply(l, r, x) で区間代入、空の作用は {}。
// Max 系の first_at_least、Min 系の first_at_most は、空区間・該当なしなら r を返す。
// 探索は標準整数型に対応。RangeAddMin/Max の探索では要素型は符号付き整数に限る。
// しきい値は符号付き・符号なし両方可。

// 区間加算・区間最小値
template <class T = long>
using RangeAddMin =
    LazySegTree<T, internal::lazy_ops::AddMin<T>::op, internal::lazy_ops::AddMin<T>::e, T, internal::lazy_ops::AddMin<T>::mapping,
                internal::lazy_ops::AddMin<T>::composition, internal::lazy_ops::AddMin<T>::id>;

// 区間加算・区間最大値
template <class T = long>
using RangeAddMax =
    LazySegTree<T, internal::lazy_ops::AddMax<T>::op, internal::lazy_ops::AddMax<T>::e, T, internal::lazy_ops::AddMax<T>::mapping,
                internal::lazy_ops::AddMax<T>::composition, internal::lazy_ops::AddMax<T>::id>;

// 区間加算・区間和
template <class T = long>
using RangeAddSum =
    LazySegTree<SumNode<T>, internal::lazy_ops::AddSum<T>::op, internal::lazy_ops::AddSum<T>::e, T, internal::lazy_ops::AddSum<T>::mapping,
                internal::lazy_ops::AddSum<T>::composition, internal::lazy_ops::AddSum<T>::id, SumNode<T>::zero_leaf>;

// 区間変更・区間最小値
template <class T = long>
using RangeUpdateMin = LazySegTree<T, internal::lazy_ops::UpdateMin<T>::op, internal::lazy_ops::UpdateMin<T>::e, internal::lazy_ops::Assignment<T>,
                                   internal::lazy_ops::UpdateMin<T>::mapping, internal::lazy_ops::UpdateMin<T>::composition,
                                   internal::lazy_ops::UpdateMin<T>::id>;

// 区間変更・区間最大値
template <class T = long>
using RangeUpdateMax = LazySegTree<T, internal::lazy_ops::UpdateMax<T>::op, internal::lazy_ops::UpdateMax<T>::e, internal::lazy_ops::Assignment<T>,
                                   internal::lazy_ops::UpdateMax<T>::mapping, internal::lazy_ops::UpdateMax<T>::composition,
                                   internal::lazy_ops::UpdateMax<T>::id>;

// 区間変更・区間和
template <class T = long>
using RangeUpdateSum = LazySegTree<SumNode<T>, internal::lazy_ops::UpdateSum<T>::op, internal::lazy_ops::UpdateSum<T>::e, internal::lazy_ops::Assignment<T>,
                                   internal::lazy_ops::UpdateSum<T>::mapping, internal::lazy_ops::UpdateSum<T>::composition,
                                   internal::lazy_ops::UpdateSum<T>::id, SumNode<T>::zero_leaf>;

// 区間アフィン変換 (a * x + b)・区間和
template <class T = long>
using RangeAffineSum = LazySegTree<SumNode<T>, internal::lazy_ops::AffineSum<T>::op, internal::lazy_ops::AffineSum<T>::e, Affine<T>,
                                   internal::lazy_ops::AffineSum<T>::mapping, internal::lazy_ops::AffineSum<T>::composition,
                                   internal::lazy_ops::AffineSum<T>::id, SumNode<T>::zero_leaf>;
