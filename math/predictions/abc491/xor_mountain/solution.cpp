// ABC491向け独自練習問題（公式問題の解答ではありません）。
// Source: https://github.com/akinonasu/my_cpp_library/blob/main/math/predictions/abc491/xor_mountain/solution.cpp
#include <array>
#include <bit>
#include <iostream>
#include <vector>

struct State {
    unsigned used = 0, ones = 0;
    int count = 0;
};
struct StateList {
    std::array<State, 21> s{};
    int len = 1;
    StateList() { s[0].count = 1; }
};

// 頂点を一つ移したとき、新しく必ず通る比較を追加する。
StateList extend(const StateList& prev, unsigned a, unsigned b, bool increasing) {
    StateList next;
    if (a == b) return next;
    unsigned bit = std::bit_floor(a ^ b);
    unsigned one = (increasing ? a : b) & bit;
    for (int i = 0; i < prev.len; ++i) {
        const auto& p = prev.s[i];
        if (((p.ones ^ one) & p.used & bit) != 0) break;
        unsigned used = p.used | bit;
        unsigned ones = p.ones | one;
        auto& last = next.s[next.len - 1];
        if (last.used == used && last.ones == ones) {
            last.count += p.count;
        } else {
            next.s[next.len++] = {used, ones, p.count};
        }
    }
    return next;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, b;
    std::cin >> n >> b;
    std::vector<unsigned> a(n);
    for (auto& x : a) std::cin >> x;
    std::vector<StateList> right(n);
    for (int p = n - 2; p >= 0; --p) {
        right[p] = extend(right[p + 1], a[p], a[p + 1], false);
    }
    StateList left;
    long ans = 0;
    for (int p = 1; p + 1 < n; ++p) {
        left = extend(left, a[p - 1], a[p], true);
        // 添字 0 は空区間なので数えない。
        for (int i = 1; i < left.len; ++i) {
            const auto& l = left.s[i];
            for (int j = 1; j < right[p].len; ++j) {
                const auto& r = right[p].s[j];
                if (((l.ones ^ r.ones) & l.used & r.used) != 0) break;
                int free_bits = b - std::popcount(l.used | r.used);
                ans += long(l.count) * r.count * (1L << free_bits);
            }
        }
    }
    std::cout << ans << '\n';
}
