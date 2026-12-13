#pragma once
#include <cstddef>
#include <iostream>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

template <class Key, class Val>
struct OrderedNode {
    Key first{};
    Val second{};
    int forward[20]{};  // レベルごとの次ノードのインデックス
};

// 構造化束縛用設定
namespace std {
template <class K, class V>
struct tuple_size<OrderedNode<K, V>> : std::integral_constant<std::size_t, 2> {};
template <class K, class V>
struct tuple_size<const OrderedNode<K, V>> : std::integral_constant<std::size_t, 2> {};
template <std::size_t I, class K, class V>
struct tuple_element<I, OrderedNode<K, V>> {
    using type = std::conditional_t<I == 0, const K, V>;
};
template <std::size_t I, class K, class V>
struct tuple_element<I, const OrderedNode<K, V>> {
    using type = std::conditional_t<I == 0, const K, const V>;
};
}  // namespace std
template <std::size_t I, class K, class V>
decltype(auto) get(OrderedNode<K, V>& b) {
    if constexpr (I == 0)
        return (b.first);
    else
        return (b.second);
}
template <std::size_t I, class K, class V>
decltype(auto) get(const OrderedNode<K, V>& b) {
    if constexpr (I == 0)
        return (b.first);
    else
        return (b.second);
}

template <std::size_t I, class K, class V>
decltype(auto) get(OrderedNode<K, V>&& b) {
    return std::move(get<I>(b));
}

// スキップリストによる順序付き連想配列。キーには < と == が必要。挿入時に参照が無効になり得る。
// 初期化 O(1)、空間は最大登録数に比例。最大レベル 20 で検索・挿入は期待 O(log(n+2) + n/2^19)、
// 最悪 O(n)。挿入の再確保は償却、全走査・clear は O(n)。
template <class Key, class Val>
class FastOrderedMap {
   public:
    using Node = OrderedNode<Key, Val>;
    static constexpr int MAX_LEVEL = 20;

   private:
    std::vector<Node> pool_;
    int num_entries_ = 0;

    static unsigned long xor_shift() {
        static unsigned long x = 88172645463325252ULL;
        x ^= x << 13;
        x ^= x >> 7;
        x ^= x << 17;
        return x;
    }

    int random_level() {
        int lvl = 1;
        while ((xor_shift() & 1) && lvl < MAX_LEVEL)
            ++lvl;
        return lvl;
    }

   public:
    FastOrderedMap() {
        pool_.reserve(1024);
        pool_.emplace_back();  // index 0 をダミーヘッドノードとして使用
    }

    int size() const { return num_entries_; }
    bool empty() const { return num_entries_ == 0; }
    void clear() {
        pool_.clear();
        pool_.emplace_back();
        num_entries_ = 0;
    }

    Val& operator[](const Key& key) {
        int cur = 0;
        int update[MAX_LEVEL];
        for (int i = MAX_LEVEL - 1; i >= 0; --i) {
            while (pool_[cur].forward[i] != 0 && pool_[pool_[cur].forward[i]].first < key) {
                cur = pool_[cur].forward[i];
            }
            update[i] = cur;
        }

        int next = pool_[cur].forward[0];
        if (next != 0 && pool_[next].first == key) {
            return pool_[next].second;  // 既存キー
        }

        // 新規ノード挿入
        int lvl = random_level();
        int new_idx = static_cast<int>(pool_.size());
        pool_.push_back(Node{key, Val{}});

        for (int i = 0; i < lvl; ++i) {
            pool_[new_idx].forward[i] = pool_[update[i]].forward[i];
            pool_[update[i]].forward[i] = new_idx;
        }
        num_entries_++;
        return pool_[new_idx].second;
    }

    bool contains(const Key& key) const {
        int cur = 0;
        for (int i = MAX_LEVEL - 1; i >= 0; --i) {
            while (pool_[cur].forward[i] != 0 && pool_[pool_[cur].forward[i]].first < key) {
                cur = pool_[cur].forward[i];
            }
        }
        int next = pool_[cur].forward[0];
        return (next != 0 && pool_[next].first == key);
    }

    // イテレータ (レベル0を辿ることで自動的にソート順になる)
    struct Iterator {
        int idx;
        std::vector<Node>* p_pool;

        Node& operator*() const { return (*p_pool)[idx]; }
        Node* operator->() const { return &(*p_pool)[idx]; }
        Iterator& operator++() {
            idx = (*p_pool)[idx].forward[0];
            return *this;
        }
        bool operator==(const Iterator& o) const { return idx == o.idx; }
        bool operator!=(const Iterator& o) const { return idx != o.idx; }
    };

    Iterator begin() { return Iterator(pool_[0].forward[0], &pool_); }
    Iterator end() { return Iterator(0, &pool_); }

    // 二分探索: key 以上の最小要素を指すイテレータを返す
    Iterator lower_bound(const Key& key) {
        int cur = 0;
        for (int i = MAX_LEVEL - 1; i >= 0; --i) {
            while (pool_[cur].forward[i] != 0 && pool_[pool_[cur].forward[i]].first < key) {
                cur = pool_[cur].forward[i];
            }
        }
        return Iterator(pool_[cur].forward[0], &pool_);
    }

    void dump() const {
#ifdef LOCAL
        for (int i = pool_[0].forward[0]; i != 0; i = pool_[i].forward[0])
            std::cerr << pool_[i].first << ' ' << pool_[i].second << '\n';
#endif
    }
};
