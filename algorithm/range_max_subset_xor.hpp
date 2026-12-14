#pragma once
#include <array>
#include <bit>
#include <cassert>
#include <limits>
#include <type_traits>
#include <utility>
#include <vector>

template <class T>
struct RangeSubsetXorQuery {
    int l, r;
    T seed = 0;
};

// 各 [l, r) の要素を任意個選び、seed と合わせた XOR の最大値を入力順に返す。
// 何も選ばなくてもよい。空区間の答えは seed。T は符号付き・符号なし整数型（bool を除く）。
// 全要素と seed は非負。n = a.size(), q = queries.size() は int に収まること。
// B を T の符号を除くビット数として、時間 O((n+q+1)B)、追加空間 O(n+q+B)。
template <class T>
std::vector<T> range_max_subset_xor(const std::vector<T>& a,
                                    const std::vector<RangeSubsetXorQuery<T>>& queries) {
    int n = int(a.size()), q = int(queries.size());
    if (q == 0) return {};
    std::vector<T> ans(q);
    std::vector<int> head(n, -1), next(q);
    for (int j = 0; j < q; ++j) {
        auto [l, r, seed] = queries[j];
        assert(0 <= l && l <= r && r <= n && seed >= 0);
        ans[j] = seed;
        if (l == r) continue;
        next[j] = head[r - 1];
        head[r - 1] = j;
    }

    constexpr int bits = std::numeric_limits<T>::digits;
    std::array<T, bits> basis{};
    std::array<int, bits> pos;
    pos.fill(-1);
    for (int i = 0; i < n; ++i) {
        T x = a[i];
        assert(x >= 0);
        int p = i;
        // 同じ最上位ビットなら、より右から作れる方を残し、もう一方を消去する。
        while (x) {
            int b = std::bit_width(std::make_unsigned_t<T>(x)) - 1;
            if (pos[b] < p) {
                std::swap(pos[b], p);
                std::swap(basis[b], x);
            }
            if (x) x ^= basis[b];
        }
        // pos[b] >= l の行だけで [l, i+1) の基底になる。
        for (int j = head[i]; j != -1; j = next[j]) {
            for (int b = bits - 1; b >= 0; --b) {
                if (pos[b] >= queries[j].l && (ans[j] ^ basis[b]) > ans[j]) ans[j] ^= basis[b];
            }
        }
    }
    return ans;
}
