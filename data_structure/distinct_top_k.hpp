#pragma once
#include <array>
#include <cassert>
#include <iostream>
#include <utility>

namespace monoid {

// キーごとの最大値を、値の降順（同値ならキーの昇順）に上位 K 件だけ持つ可換モノイド。
// K は小さな正整数。T, Key はデフォルト構築・コピーができ、== と < で全順序をなすこと。
// {} と e() は空。add(key, value) は候補を追加し、既存の最大値を下げない。
// 構築・add は O(K)、op は O(K^2)、size・添字アクセスは O(1)。空間 O(K)。
template <int K, class T = long, class Key = int>
struct DistinctTopK {
    static_assert(K > 0);
    using S = DistinctTopK;
    using Entry = std::pair<Key, T>;
    static constexpr bool commutative = true;

    DistinctTopK() = default;
    DistinctTopK(Key key, T value) : size_(1) { data_[0] = {key, value}; }

    int size() const { return size_; }
    auto begin() const { return data_.begin(); }
    auto end() const { return begin() + size_; }

    const Entry& operator[](int i) const {
        assert(0 <= i && i < size_);
        return data_[i];
    }

    void add(Key key, T value) {
        Entry x{key, value};
        int i = 0;
        while (i < size_ && data_[i].first != key) ++i;
        if (i >= K) i = K - 1; // 満杯で新しいキーなら最下位と比較する。
        if (i < size_ && !better(x, data_[i])) return;
        if (i == size_) ++size_;
        while (i > 0 && better(x, data_[i - 1])) {
            data_[i] = data_[i - 1];
            --i;
        }
        data_[i] = x;
    }

    // 片側で落ちた候補には、併合後もそれより上位の異なるキーが K 個ある。
    static S op(S a, const S& b) {
        for (const auto& [key, value] : b) a.add(key, value);
        return a;
    }

    static S e() { return {}; }

    void dump() const {
#ifdef LOCAL
        if constexpr (requires(const Key& k, const T& v) { std::cerr << k << v; }) {
            std::cerr << '[';
            for (int i = 0; i < size_; ++i) {
                if (i) std::cerr << ' ';
                std::cerr << '(' << data_[i].first << ", " << data_[i].second << ')';
            }
            std::cerr << "]\n";
        } else {
            std::cerr << "DistinctTopK (size=" << size_ << ")\n";
        }
#endif
    }

   private:
    int size_ = 0;
    std::array<Entry, K> data_;

    static bool better(const Entry& a, const Entry& b) {
        return a.second == b.second ? a.first < b.first : b.second < a.second;
    }
};

} // namespace monoid
