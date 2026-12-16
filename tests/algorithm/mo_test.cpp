#include "algorithm/mo.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <utility>
#include <vector>

void check(int n, const std::vector<std::pair<int, int>>& queries) {
    // 各操作の時点で正しい側の添字を受け取ることを確かめる。
    int l = 0, r = 0;
    auto add_left = [&](int i) {
        --l;
        assert(i == l && l >= 0);
    };
    auto add_right = [&](int i) {
        assert(i == r && r < n);
        ++r;
    };
    auto remove_left = [&](int i) {
        assert(i == l && l < r);
        ++l;
    };
    auto remove_right = [&](int i) {
        --r;
        assert(i == r && l <= r);
    };
    std::vector<int> visits(queries.size());
    mo(n, queries, add_left, add_right, remove_left, remove_right, [&](int id) {
        assert(0 <= id && id < int(queries.size()));
        assert(queries[id] == std::make_pair(l, r));
        ++visits[id];
    });
    for (int count : visits) assert(count == 1);

    // 左右共通の操作で、区間内の添字の二乗和を求めて愚直解と照合する。
    long sum = 0;
    std::vector<long> result(queries.size(), -1);
    auto add = [&](int i) { sum += long(i) * i; };
    auto remove = [&](int i) { sum -= long(i) * i; };
    mo(n, queries, add, remove, [&](int id) { result[id] = sum; });
    for (int j = 0; j < int(queries.size()); ++j) {
        auto [x, y] = queries[j];
        long expected = 0;
        for (int i = x; i < y; ++i) expected += long(i) * i;
        assert(result[j] == expected);
    }
}

int main() {
    check(0, {});
    check(0, {{0, 0}, {0, 0}});
    check(1, {{1, 1}, {0, 1}, {0, 0}, {0, 1}});
    check(100000, {{0, 100000}});
    check(100, {{90, 100}, {5, 8}, {70, 71}, {0, 0}, {100, 100}, {2, 90}});
    std::mt19937 rng(242);
    for (int rep = 0; rep < 1000; ++rep) {
        int n = int(rng() % 51), q = int(rng() % 101);
        std::vector<std::pair<int, int>> queries(q);
        for (auto& [l, r] : queries) {
            l = int(rng() % (n + 1));
            r = int(rng() % (n + 1));
            if (l > r) std::swap(l, r);
        }
        check(n, queries);
    }
}
