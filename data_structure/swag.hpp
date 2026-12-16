#pragma once
#include <cassert>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>
#include "monoid.hpp"

// 両端で追加・削除できる列の総積。op は結合的で e() は単位元。空の prod も e()。
// 初期化 O(1)、追加・削除は償却 O(1)、参照・総積 O(1)、clear O(n)。空間は最大要素数に比例。
// front, back, pop_front, pop_back は空でないときに使う。
template <class S, auto op, auto e>
class AggregateDeque {
    struct Entry {
        S value, aggregate;
    };
    std::vector<Entry> left_, right_;
    void rebalance(bool need_left) {
        if (need_left ? !left_.empty() : !right_.empty()) return;
        std::vector<S> values;
        values.reserve(size());
        for (auto it = left_.rbegin(); it != left_.rend(); ++it)
            values.push_back(it->value);
        for (const auto& entry : right_)
            values.push_back(entry.value);
        left_.clear();
        right_.clear();
        int n = int(values.size()), split = n / 2 + (need_left && n % 2);
        for (int i = split; i > 0; --i)
            push_front(values[i - 1]);
        for (int i = split; i < n; ++i)
            push_back(values[i]);
    }

   public:
    AggregateDeque() = default;
    AggregateDeque(const AggregateDeque&) = default;
    AggregateDeque& operator=(const AggregateDeque&) = default;
    AggregateDeque(AggregateDeque&& other) noexcept : left_(std::move(other.left_)), right_(std::move(other.right_)) {
        other.left_.clear();
        other.right_.clear();
    }
    AggregateDeque& operator=(AggregateDeque&& other) noexcept {
        if (this != &other) {
            left_ = std::move(other.left_);
            right_ = std::move(other.right_);
            other.left_.clear();
            other.right_.clear();
        }
        return *this;
    }
    int size() const { return static_cast<int>(left_.size() + right_.size()); }
    bool empty() const { return left_.empty() && right_.empty(); }
    void push_front(const S& value) {
        assert(size() < std::numeric_limits<int>::max());
        left_.push_back({value, left_.empty() ? value : op(value, left_.back().aggregate)});
    }
    void push_back(const S& value) {
        assert(size() < std::numeric_limits<int>::max());
        right_.push_back({value, right_.empty() ? value : op(right_.back().aggregate, value)});
    }
    void pop_front() {
        assert(!empty());
        rebalance(true);
        left_.pop_back();
    }
    void pop_back() {
        assert(!empty());
        rebalance(false);
        right_.pop_back();
    }
    S front() const {
        assert(!empty());
        return left_.empty() ? right_.front().value : left_.back().value;
    }
    S back() const {
        assert(!empty());
        return right_.empty() ? left_.front().value : right_.back().value;
    }
    S prod() const { return op(left_.empty() ? e() : left_.back().aggregate, right_.empty() ? e() : right_.back().aggregate); }
    S all_prod() const { return prod(); }
    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        int n = int(left_.size());
        for (int i = 0; i < size(); ++i) {
            if (i) std::cerr << ' ';
            std::cerr << (i < n ? left_[n - i - 1].value : right_[i - n].value);
        }
        std::cerr << "]\n";
#endif
    }
    void clear() {
        std::vector<Entry>().swap(left_);
        std::vector<Entry>().swap(right_);
    }
};

// 例: MonoidAggregateDeque<monoid::Gcd<>>。自作の M も S, op, e を定義すれば使える。
template <class M>
using MonoidAggregateDeque = AggregateDeque<typename M::S, M::op, M::e>;
