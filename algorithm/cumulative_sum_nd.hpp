#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

// D 次元の密な配列の累積和。D >= 1、各辺の長さは非負。set / add の後に一度だけ build() し、sum / get を使う。
// sum(lo, hi) は各軸の半開区間 [lo[i], hi[i]) の直積の和。空なら T{}。
// T{} は加法の零元。+=, -= が使え、途中の和・差も T に収まること。
// P = ∏(shape[i] + 1) として初期化・空間 O(D + P)、set / add O(D)、build O(DP)、sum / get O(2^D)、再帰は深さ O(D)。
// 非空なら P >= 2^D なので小さい D 向け。P が vector の上限を超えるときは乗算前に length_error。
// 長さ 0 の軸があれば配列を確保せず、初期化・空間・build・sum は O(D)。
template <int D, class T = long>
struct CumulativeSumND {
    static_assert(D >= 1);
    using Index = std::array<int, D>;

    explicit CumulativeSumND(const Index& shape) : shape_(shape) {
        bool empty = false;
        for (int n : shape_) {
            assert(0 <= n);
            if (n == 0) empty = true;
        }
        if (empty) return;

        std::size_t size = 1;
        for (int d = D - 1; d >= 0; --d) {
            stride_[d] = size;
            std::size_t width = std::size_t(shape_[d]) + 1;
            if (size > data_.max_size() / width) throw std::length_error("CumulativeSumND");
            size *= width;
        }
        data_.resize(size);
    }

    void set(const Index& p, T value) {
        assert(!built_);
        data_[index(p)] = value;
    }

    void add(const Index& p, T value) {
        assert(!built_);
        data_[index(p)] += value;
    }

    void build() {
        assert(!built_);
        // 各軸の座標 0 は番兵。同じブロックの中でその軸の一つ前の値を足す。
        for (int d = 0; d < D; ++d) {
            std::size_t step = stride_[d], block = step * (std::size_t(shape_[d]) + 1);
            for (std::size_t base = 0; base < data_.size(); base += block)
                for (std::size_t i = base + step; i < base + block; ++i) data_[i] += data_[i - step];
        }
        built_ = true;
    }

    T sum(const Index& lo, const Index& hi) const {
        assert(built_);
        bool empty = false;
        for (int d = 0; d < D; ++d) {
            assert(0 <= lo[d] && lo[d] <= hi[d] && hi[d] <= shape_[d]);
            if (lo[d] == hi[d]) empty = true;
        }
        return empty ? T{} : sum_impl(lo, hi, 0, 0);
    }

    T get(const Index& p) const {
        assert(built_);
        Index hi;
        for (int d = 0; d < D; ++d) {
            assert(0 <= p[d] && p[d] < shape_[d]);
            hi[d] = p[d] + 1;
        }
        return sum_impl(p, hi, 0, 0);
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << "CumulativeSumND (shape=[";
        for (int d = 0; d < D; ++d) std::cerr << (d ? " " : "") << shape_[d];
        std::cerr << "], built=" << built_ << ")\n";
        if constexpr (requires(const T& x) { std::cerr << x; }) {
            if (data_.empty()) return;
            Index p{};
            while (true) {
                std::cerr << (p.back() ? ' ' : '[') << (built_ ? get(p) : data_[index(p)]);
                if (p.back() + 1 == shape_.back()) std::cerr << "]\n";
                int d = D - 1;
                while (d >= 0 && ++p[d] == shape_[d]) p[d--] = 0;
                if (d < 0) break;
            }
        }
#endif
    }

   private:
    Index shape_;
    std::array<std::size_t, D> stride_{};
    std::vector<T> data_;
    bool built_ = false;

    std::size_t index(const Index& p) const {
        std::size_t id = 0;
        for (int d = 0; d < D; ++d) {
            assert(0 <= p[d] && p[d] < shape_[d]);
            id += (p[d] + 1) * stride_[d];
        }
        return id;
    }

    // 各軸について上端と下端の差を取る。決定済みの軸の添字を使い回し、下端が 0 の項は省く。
    T sum_impl(const Index& lo, const Index& hi, int d, std::size_t id) const {
        if (d == D) return data_[id];
        T res = sum_impl(lo, hi, d + 1, id + hi[d] * stride_[d]);
        if (lo[d]) res -= sum_impl(lo, hi, d + 1, id + lo[d] * stride_[d]);
        return res;
    }
};
