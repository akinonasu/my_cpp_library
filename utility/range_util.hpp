#pragma once
#include <algorithm>
#include <array>
#include <concepts>
#include <cstddef>
#include <iterator>
#include <ranges>
#include <tuple>
#include <utility>
#include <vector>

// 昇順配列から値の範囲を二分探索し、添字の半開区間 [left, right) を返す。
// 該当要素がなければ left == right。時間 O(log(n + 1))、追加空間 O(1)。
struct IndexRange {
    int left;
    int right;

    // 条件を満たす要素の個数
    int count() const noexcept { return right - left; }

    // 条件を満たす要素が存在するか
    bool empty() const noexcept { return left >= right; }
};

// 内部実装用ヘルパー
namespace internal {
template <class T, class Val>
IndexRange get_range(const std::vector<T>& v, Val a, Val b, bool left_closed, bool right_closed) {
    auto it_l = left_closed ? std::ranges::lower_bound(v, a) : std::ranges::upper_bound(v, a);
    auto it_r = right_closed ? std::ranges::upper_bound(v, b) : std::ranges::lower_bound(v, b);

    int l = static_cast<int>(std::distance(v.begin(), it_l));
    int r = static_cast<int>(std::distance(v.begin(), it_r));

    if (l > r) r = l;  // a > b などの逆転防止
    return IndexRange{l, r};
}
}  // namespace internal

// 1. (a, b) : a < x < b
template <class T, class Val>
IndexRange range_open(const std::vector<T>& v, Val a, Val b) {
    return internal::get_range(v, a, b, false, false);
}

// 2. [a, b] : a <= x <= b
template <class T, class Val>
IndexRange range_closed(const std::vector<T>& v, Val a, Val b) {
    return internal::get_range(v, a, b, true, true);
}

// 3. [a, b) : a <= x < b
template <class T, class Val>
IndexRange range_left_closed(const std::vector<T>& v, Val a, Val b) {
    return internal::get_range(v, a, b, true, false);
}

// 4. (a, b] : a < x <= b
template <class T, class Val>
IndexRange range_right_closed(const std::vector<T>& v, Val a, Val b) {
    return internal::get_range(v, a, b, false, true);
}

// 短縮記法 (数学の区間表記 [a, b], (a, b), [a, b), (a, b] に対応)
template <class T, class Val>
IndexRange range_oo(const std::vector<T>& v, Val a, Val b) {
    return range_open(v, a, b);
}
template <class T, class Val>
IndexRange range_cc(const std::vector<T>& v, Val a, Val b) {
    return range_closed(v, a, b);
}
template <class T, class Val>
IndexRange range_co(const std::vector<T>& v, Val a, Val b) {
    return range_left_closed(v, a, b);
}
template <class T, class Val>
IndexRange range_oc(const std::vector<T>& v, Val a, Val b) {
    return range_right_closed(v, a, b);
}

namespace internal {

template <std::size_t K, std::integral Int>
    requires(K > 0)
class IndexCombinationView : public std::ranges::view_interface<IndexCombinationView<K, Int>> {
   private:
    Int first_{0};
    Int last_{0};

    class iterator {
       private:
        Int last_{0};
        std::array<Int, K> idx_{};
        bool is_end_ = false;

       public:
        using iterator_concept = std::forward_iterator_tag;
        using iterator_category = std::forward_iterator_tag;
        constexpr auto operator*() const {
            return std::apply([](auto... index) { return std::make_tuple(index...); }, idx_);
        }
        using value_type = decltype(*std::declval<const iterator&>());
        using difference_type = std::ptrdiff_t;

        iterator() = default;

        constexpr iterator(Int first, Int last) : last_(last) {
            for (auto& index : idx_) {
                if (first >= last) {
                    is_end_ = true;
                    return;
                }
                index = first++;
            }
        }

        constexpr iterator& operator++() noexcept {
            for (std::size_t i = K; i-- > 0;) {
                // 右隣まで余裕のある桁を進め、その右側を最小値に戻す。
                Int limit = (i + 1 == K) ? last_ : idx_[i + 1];
                if (idx_[i] + 1 < limit) {
                    ++idx_[i];
                    for (std::size_t j = i + 1; j < K; ++j) {
                        idx_[j] = idx_[j - 1] + 1;
                    }
                    return *this;
                }
            }
            is_end_ = true;
            return *this;
        }

        constexpr iterator operator++(int) noexcept {
            auto tmp = *this;
            ++(*this);
            return tmp;
        }

        constexpr bool operator==(std::default_sentinel_t) const noexcept { return is_end_; }
        constexpr bool operator==(const iterator& other) const noexcept {
            if (is_end_ && other.is_end_) return true;
            if (is_end_ != other.is_end_) return false;
            return idx_ == other.idx_;
        }
    };

   public:
    constexpr IndexCombinationView() = default;
    constexpr explicit IndexCombinationView(Int n) : first_(0), last_(n) {}
    constexpr IndexCombinationView(Int first, Int last) : first_(first), last_(last) {}

    constexpr auto begin() const { return iterator(first_, last_); }
    constexpr auto end() const { return std::default_sentinel; }
};

}  // namespace internal

// [0, n) または [first, last) から K 個選ぶ添字の組を辞書順に列挙する。K > 0。
// 要素数が K 未満なら空。開始・1 組の取得・更新は O(K)、追加空間 O(K)。
template <std::size_t K, std::integral Int>
constexpr auto combinations(Int n) {
    return internal::IndexCombinationView<K, Int>(n);
}

// first <= i < j < k < last
template <std::size_t K, std::integral Int>
constexpr auto combinations(Int first, Int last) {
    return internal::IndexCombinationView<K, Int>(first, last);
}

// 別名としても使えるようにエイリアス関数も提供
template <std::size_t K, std::integral Int>
constexpr auto index_combinations(Int n) {
    return combinations<K, Int>(n);
}

template <std::size_t K, std::integral Int>
constexpr auto index_combinations(Int first, Int last) {
    return combinations<K, Int>(first, last);
}
