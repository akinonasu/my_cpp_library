#pragma once
#include <cassert>
#include <iostream>
#include <vector>

// 正整数の多重集合から和が s (0 <= s <= limit) となる選び方を数える。初期状態は空。
// 同じ値の要素も区別し、空集合も数える。erase(x) は存在する要素を 1 個取り除く。
// T は ModInt など加減算できる型。整数なら途中の個数も T に収まること。
// 構築・空間 O(limit+1)、追加・削除 O(limit+1) (x > limit なら O(1))、count O(1)。
template <class T>
struct DynamicSubsetSum {
    explicit DynamicSubsetSum(int limit) : limit_(limit) {
        assert(limit >= 0);
        dp_.assign(long(limit) + 1, T(0));
        dp_[0] = T(1);
    }

    void add(long x) {
        assert(x > 0);
        for (int s = limit_; s >= x; --s) dp_[s] += dp_[s - x];
    }

    void erase(long x) {
        assert(x > 0);
        // 小さい和から順に戻すと、右辺はすでに x を取り除いた後の個数。
        for (int s = 0; s <= limit_ - x; ++s) dp_[s + x] -= dp_[s];
    }

    T count(int s) const {
        assert(0 <= s && s <= limit_);
        return dp_[s];
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int s = 0; s < limit_; ++s) std::cerr << dp_[s] << ' ';
        std::cerr << dp_[limit_] << "]\n";
#endif
    }

   private:
    int limit_;
    std::vector<T> dp_;
};
