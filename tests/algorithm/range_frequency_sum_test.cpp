#include "algorithm/range_frequency_sum.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <cstdint>
#include <random>
#include <string>
#include <utility>
#include <vector>

template <class T, class F>
long brute(const std::vector<T>& a, int l, int r, F score) {
    // < で同値な全要素を数え、各同値類で代表となる位置からだけ加える。
    __int128_t total = 0;
    for (int i = l; i < r; ++i) {
        bool first = true;
        int count = 0;
        for (int j = l; j < r; ++j) {
            if (!(a[j] < a[i]) && !(a[i] < a[j])) {
                if (j < i) first = false;
                ++count;
            }
        }
        if (first) total += score(count);
    }
    return long(total);
}

template <class T, class F>
void check(const std::vector<T>& a, F score, std::mt19937& rng) {
    int n = int(a.size());
    std::vector<std::pair<int, int>> queries;
    for (int l = 0; l <= n; ++l)
        for (int r = l; r <= n; ++r) queries.emplace_back(l, r);
    queries.emplace_back(0, n);
    std::shuffle(queries.begin(), queries.end(), rng);
    auto ans = range_frequency_sum(a, queries, score);
    assert(ans.size() == queries.size());
    for (int i = 0; i < int(queries.size()); ++i) {
        auto [l, r] = queries[i];
        assert(ans[i] == brute(a, l, r, score));
    }
}

struct Key {
    explicit Key(int x) : x(x) {}
    Key(const Key&) = delete;
    Key& operator=(const Key&) = delete;
    Key(Key&&) = default;
    Key& operator=(Key&&) = default;
    bool operator<(const Key& other) const { return x < other.x; }
    int x;
};

int main() {
    auto pairs = [](long c) { return c / 2; };
    auto triples = [](long c) { return c * (c - 1) * (c - 2) / 6; };
    auto signed_score = [](long c) { return (c & 1) ? -c * c : c / 2; };
    std::mt19937 rng(293242);
    assert(range_frequency_sum(std::vector<int>{}, {}, pairs).empty());
    assert((range_frequency_sum(std::vector<int>{}, {{0, 0}}, pairs) == std::vector<long>{0}));

    // 値域 3 の小さな全列と全区間を独立計算で照合する。
    for (int n = 0, kinds = 1; n <= 6; ++n, kinds *= 3) {
        for (int code = 0; code < kinds; ++code) {
            std::vector<int> a(n);
            int v = code;
            for (int& x : a) {
                x = v % 3 - 1;
                v /= 3;
            }
            check(a, pairs, rng);
            check(a, triples, rng);
            check(a, signed_score, rng);
        }
    }
    check(std::vector<long>{LONG_MAX, LONG_MIN, LONG_MAX, 0, LONG_MIN}, signed_score, rng);
    check(std::vector<unsigned long long>{ULLONG_MAX, 0, ULLONG_MAX}, pairs, rng);
    check(std::vector<std::string>{"z", "", "aa", "a", "aa"}, signed_score, rng);
    std::vector<Key> keys;
    for (int x : {4, 1, 4, 0, 2}) keys.emplace_back(x);
    check(keys, signed_score, rng);

    for (int t = 0; t < 1000; ++t) {
        std::vector<int> a(rng() % 32);
        for (int& x : a) x = int(rng() % (1 + t % 35)) - 20;
        check(a, signed_score, rng);
    }

    // score の差分が 64 bit を超える。移動中の窓は問い合わせでなくても計算するので、
    // [0, 1) から [1, 2) へ移る途中の [0, 2) では総和が 64 bit を超えることがある。
    for (bool positive : {false, true}) {
        long extreme = positive ? LONG_MAX : LONG_MIN;
        long other = positive ? LONG_MIN : LONG_MAX;
        auto score = [&](int c) { return c == 1 ? extreme : c == 2 ? other : 0L; };
        auto ans = range_frequency_sum(std::vector<int>{0, 1}, {{0, 1}, {1, 2}}, score);
        assert((ans == std::vector<long>{extreme, extreme}));
        ans = range_frequency_sum(std::vector<int>{7, 7}, {{0, 2}, {0, 1}, {2, 2}}, score);
        assert((ans == std::vector<long>{other, extreme, 0}));
    }

    // 32 bit を超える答え。n, q = 約 20 万。
    constexpr int n = 200000;
    std::vector<int> a(n, 1);
    std::vector<std::pair<int, int>> queries;
    for (int i = n; i >= 0; --i) queries.emplace_back(0, i);
    auto ans = range_frequency_sum(a, queries, triples);
    for (int i = 0; i <= n; ++i) assert(ans[i] == triples(n - i));
}
