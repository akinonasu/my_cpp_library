#pragma once
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstddef>
#include <functional>
#include <iostream>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

// ------------------- Anti-Hack Custom Hash -------------------
struct FastHash {
    static long splitmix64(long x) {
        unsigned long z = static_cast<unsigned long>(x) + 0x9e3779b97f4a7c15ULL;
        z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
        z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
        return static_cast<long>(z ^ (z >> 31));
    }

    template <class T>
    long operator()(const T& x) const {
        static const unsigned long FIXED_RANDOM = std::chrono::steady_clock::now().time_since_epoch().count();
        if constexpr (std::is_integral_v<T>) {
            return splitmix64(static_cast<unsigned long>(x) + FIXED_RANDOM);
        } else {
            return splitmix64(std::hash<T>{}(x) + FIXED_RANDOM);
        }
    }
};

template <class Key, class Val>
struct UnorderedBucket {
    Key first{};
    Val second{};
    bool occupied = false;
};

// 構造化束縛用設定
namespace std {
template <class K, class V>
struct tuple_size<UnorderedBucket<K, V>> : std::integral_constant<std::size_t, 2> {};
template <class K, class V>
struct tuple_size<const UnorderedBucket<K, V>> : std::integral_constant<std::size_t, 2> {};
template <std::size_t I, class K, class V>
struct tuple_element<I, UnorderedBucket<K, V>> {
    using type = std::conditional_t<I == 0, const K, V>;
};
template <std::size_t I, class K, class V>
struct tuple_element<I, const UnorderedBucket<K, V>> {
    using type = std::conditional_t<I == 0, const K, const V>;
};
}  // namespace std
template <std::size_t I, class K, class V>
decltype(auto) get(UnorderedBucket<K, V>& b) {
    if constexpr (I == 0)
        return (b.first);
    else
        return (b.second);
}
template <std::size_t I, class K, class V>
decltype(auto) get(const UnorderedBucket<K, V>& b) {
    if constexpr (I == 0)
        return (b.first);
    else
        return (b.second);
}

template <std::size_t I, class K, class V>
decltype(auto) get(UnorderedBucket<K, V>&& b) {
    return std::move(get<I>(b));
}

// 線形探索法のハッシュ表。キーにはハッシュと == が必要。再確保時は参照・イテレータが無効。
// 容量 C は 2^30 以下。初期化・空間・全走査・clear は O(C)。
// 均等なハッシュを仮定して検索は期待 O(1)、挿入は償却期待 O(1)、reserve は新容量に比例する期待時間。
template <class Key, class Val, class Hash = FastHash>
class FastUnorderedMap {
   public:
    using Bucket = UnorderedBucket<Key, Val>;

   private:
    int cap_;
    int mask_;
    int num_entries_;
    std::vector<Bucket> table_;
    Hash hasher_;

    void rehash(int new_cap) {
        std::vector<Bucket> old_table = std::move(table_);
        cap_ = new_cap;
        mask_ = cap_ - 1;
        num_entries_ = 0;
        table_.assign(cap_, Bucket{});
        for (auto& b : old_table) {
            if (b.occupied) {
                int idx = hasher_(b.first) & mask_;
                while (table_[idx].occupied)
                    idx = (idx + 1) & mask_;
                table_[idx].occupied = true;
                table_[idx].first = std::move(b.first);
                table_[idx].second = std::move(b.second);
                num_entries_++;
            }
        }
    }

   public:
    FastUnorderedMap(int initial_cap = 8) : num_entries_(0) {
        assert(0 <= initial_cap && initial_cap <= (1 << 30));
        int c = 1;
        while (c < initial_cap)
            c <<= 1;
        cap_ = std::max(8, c);
        mask_ = cap_ - 1;
        table_.resize(cap_);
    }

    void reserve(int expected_size) {
        assert(0 <= expected_size && expected_size <= (1 << 29));
        int target_cap = 8;
        while (target_cap < expected_size * 2L)
            target_cap <<= 1;
        if (target_cap > cap_) rehash(target_cap);
    }

    int size() const { return num_entries_; }
    bool empty() const { return num_entries_ == 0; }
    void clear() {
        for (auto& b : table_)
            b.occupied = false;
        num_entries_ = 0;
    }

    Val& operator[](const Key& key) {
        int idx = hasher_(key) & mask_;
        while (table_[idx].occupied) {
            if (table_[idx].first == key) return table_[idx].second;
            idx = (idx + 1) & mask_;
        }
        Bucket entry{key, Val{}, true};
        if (num_entries_ == cap_ / 2) {
            assert(cap_ < (1 << 30));
            rehash(cap_ * 2);
            idx = hasher_(entry.first) & mask_;
            while (table_[idx].occupied) idx = (idx + 1) & mask_;
        }
        table_[idx] = std::move(entry);
        num_entries_++;
        return table_[idx].second;
    }

    bool contains(const Key& key) const {
        if (num_entries_ == 0) return false;
        int idx = hasher_(key) & mask_;
        while (table_[idx].occupied) {
            if (table_[idx].first == key) return true;
            idx = (idx + 1) & mask_;
        }
        return false;
    }

    Val* find_ptr(const Key& key) {
        if (num_entries_ == 0) return nullptr;
        int idx = hasher_(key) & mask_;
        while (table_[idx].occupied) {
            if (table_[idx].first == key) return &table_[idx].second;
            idx = (idx + 1) & mask_;
        }
        return nullptr;
    }

    struct Iterator {
        Bucket* ptr;
        Bucket* end_ptr;
        void advance() {
            while (ptr != end_ptr && !ptr->occupied)
                ++ptr;
        }
        Iterator(Bucket* p, Bucket* end) : ptr(p), end_ptr(end) { advance(); }
        Bucket& operator*() const { return *ptr; }
        Bucket* operator->() const { return ptr; }
        Iterator& operator++() {
            ++ptr;
            advance();
            return *this;
        }
        bool operator==(const Iterator& o) const { return ptr == o.ptr; }
        bool operator!=(const Iterator& o) const { return ptr != o.ptr; }
    };

    Iterator begin() { return Iterator(table_.data(), table_.data() + cap_); }
    Iterator end() { return Iterator(table_.data() + cap_, table_.data() + cap_); }

    void dump() const {
#ifdef LOCAL
        for (const auto& b : table_) {
            if (b.occupied) std::cerr << b.first << ' ' << b.second << '\n';
        }
#endif
    }
};
