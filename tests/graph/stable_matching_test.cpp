#include "graph/matching/stable_matching.hpp"

#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <vector>

using Lists = std::vector<std::vector<int>>;

int rank_of(const std::vector<int>& order, int x) {
    return int(std::find(order.begin(), order.end(), x) - order.begin());
}

bool stable(const Lists& left, const Lists& right, const std::vector<int>& mate) {
    int n = int(left.size()), m = int(right.size());
    assert(int(mate.size()) == n);
    std::vector<int> partner(m, -1);
    for (int i = 0; i < n; ++i) {
        int j = mate[i];
        if (j == -1) continue;
        assert(0 <= j && j < m && partner[j] == -1);
        partner[j] = i;
    }
    // お互いに現在の相手より好む組があれば不安定。
    for (int i = 0; i < n; ++i) {
        for (int j : left[i]) {
            if (j == mate[i]) break;
            if (rank_of(right[j], i) < rank_of(right[j], partner[j])) return false;
        }
    }
    return true;
}

void check(const Lists& left, const Lists& right) {
    int n = int(left.size()), m = int(right.size());
    auto mate = stable_matching(left, right);
    assert(stable(left, right, mate));
    std::vector<int> p(std::max(n, m)), other(n);
    std::iota(p.begin(), p.end(), 0);
    do {
        for (int i = 0; i < n; ++i) other[i] = p[i] < m ? p[i] : -1;
        if (!stable(left, right, other)) continue;
        for (int i = 0; i < n; ++i) assert(rank_of(left[i], mate[i]) <= rank_of(left[i], other[i]));
    } while (std::next_permutation(p.begin(), p.end()));
}

int main() {
    check({}, {});
    check({{}, {}}, {});
    check({}, {{}, {}});
    check({{0}}, {{0}});
    check({{0, 1}, {1, 0}}, {{1, 0}, {0, 1}});

    // 3 対 3 の希望順を全列挙。
    Lists a(6, {0, 1, 2});
    while (true) {
        check({a[0], a[1], a[2]}, {a[3], a[4], a[5]});
        int i = 0;
        while (i < 6 && !std::next_permutation(a[i].begin(), a[i].end())) ++i;
        if (i == 6) break;
    }

    std::mt19937 rng(314159);
    auto lists = [&](int n, int m) {
        Lists order(n, std::vector<int>(m));
        for (auto& v : order) {
            std::iota(v.begin(), v.end(), 0);
            std::shuffle(v.begin(), v.end(), rng);
        }
        return order;
    };
    for (int rep = 0; rep < 1000; ++rep) {
        int n = int(rng() % 7), m = int(rng() % 7);
        auto left = lists(n, m), right = lists(m, n);
        check(left, right);
    }
}
