#include "algorithm/bounded_interval_add.hpp"

#include <algorithm>
#include <cassert>
#include <deque>
#include <limits>
#include <random>
#include <type_traits>
#include <utility>
#include <vector>

// 全て正の区間を1ずつ減らす、独立な全状態DP。
void exhaustive() {
    for (int n = 0; n <= 7; ++n) {
        int states = 1 << (2 * n);
        for (int k = 1; k <= n + 1; ++k) {
            std::vector<int> best(states, 3 * n + 1);
            best[0] = 0;
            for (int s = 0; s < states; ++s) {
                std::vector<int> a(n);
                for (int i = 0; i < n; ++i) a[i] = (s >> (2 * i)) & 3;
                for (int l = 0; l < n; ++l) {
                    int delta = 0;
                    for (int r = l; r < n && r - l < k && a[r] > 0; ++r) {
                        delta += 1 << (2 * r);
                        best[s] = std::min(best[s], best[s - delta] + 1);
                    }
                }
                assert(min_bounded_interval_add_count(a, k) == best[s]);
            }
        }
    }
}

// 現在伸ばしている区間を開始位置ごとに管理する、FIFO貪欲法。
long deque_oracle(const std::vector<long>& a, int k) {
    std::deque<std::pair<int, long>> q;
    long live = 0, ans = 0;
    for (int i = 0; i < int(a.size()); ++i) {
        while (!q.empty() && i - q.front().first >= k) {
            live -= q.front().second;
            q.pop_front();
        }
        while (live > a[i]) {
            long d = std::min(live - a[i], q.front().second);
            q.front().second -= d;
            live -= d;
            if (q.front().second == 0) q.pop_front();
        }
        if (live < a[i]) {
            long d = a[i] - live;
            q.emplace_back(i, d);
            ans += d;
            live = a[i];
        }
    }
    return ans;
}

int main() {
    static_assert(std::is_same_v<decltype(min_bounded_interval_add_count(std::vector<int>{}, 1)), long>);
    constexpr int ki = std::numeric_limits<int>::max();
    constexpr long hi = std::numeric_limits<long>::max();
    auto check = [](const std::vector<long>& a, int k, long want) {
        assert(min_bounded_interval_add_count(a, k) == want);
    };
    check({}, 1, 0);
    check({}, ki, 0);
    check({0, 0, 0}, 1, 0);
    check({0, 0, 0}, ki, 0);
    check({hi}, 1, hi);
    check({hi}, ki, hi);
    check({1, 0, 1}, 3, 2);
    check({1, 2, 1, 2}, 3, 3);
    check({2, 1, 2}, 3, 3);
    check({1, 2, 3, 3, 2, 1}, 3, 4);
    check({3, 3, 3, 3, 3}, 2, 9);
    check({hi, hi}, 2, hi);
    check({hi, hi}, ki, hi);
    check({hi - 2, hi, hi - 1, hi - 2}, 4, hi);
    check({hi / 2, hi / 2, hi / 2}, 2, hi - 1);
    check({hi / 2, 0, hi / 2 + 1}, 1, hi);
    check({hi / 2, 0, hi / 2 + 1}, ki, hi);
    assert(min_bounded_interval_add_count(std::vector<int>{ki, ki}, 1) == 2L * ki);
    assert(min_bounded_interval_add_count(std::vector<int>{ki, ki}, ki) == ki);

    exhaustive();
    std::mt19937_64 rng(490);
    for (int t = 0; t < 10000; ++t) {
        int n = int(rng() % 257);
        int k = t % 7 == 0 ? ki : 1 + int(rng() % (n + 2));
        std::vector<long> a(n);
        for (long& x : a) x = rng() % 5 == 0 ? 0 : long(rng() % 1000000000000000ULL);
        check(a, k, deque_oracle(a, k));
    }
    int n = 200000;
    std::vector<long> a(n);
    for (long& x : a) x = long(rng() % 1000000001);
    for (int k : {1, 2, 20, 1000, n / 2, n, ki}) check(a, k, deque_oracle(a, k));
    std::fill(a.begin(), a.end(), 1000000000L);
    for (int k : {1, 2, 19, 1000, n - 1, n, ki}) check(a, k, ((n - 1L) / k + 1) * 1000000000L);
    std::fill(a.begin(), a.end(), hi);
    check(a, n, hi);
    check(a, ki, hi);
}
