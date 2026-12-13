#include "algorithm/parallel_binary_search.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <vector>

int main() {
    std::mt19937 rng(18724);
    for (int rep = 0; rep < 3000; ++rep) {
        int m = int(rng() % 50), q = int(rng() % 70), colors = int(rng() % 8) + 1;
        std::vector<int> c(m), amount(m), col(q), target(q), cur(colors);
        for (int& x : c) x = int(rng() % colors);
        for (int& x : amount) x = int(rng() % 7);
        for (int& x : col) x = int(rng() % colors);
        for (int& x : target) x = int(rng() % 65) - 5;
        int time = -1;
        auto got = parallel_binary_search(m, q, [&] { std::fill(cur.begin(), cur.end(), 0); time = 0; }, [&](int i) { assert(time == i); ++time; cur[c[i]] += amount[i]; }, [&](int j) { assert(time >= 0); return cur[col[j]] >= target[j]; });
        for (int j = 0; j < q; ++j) {
            int sum = 0, exp = target[j] <= 0 ? 0 : -1;
            for (int i = 0; i < m && exp == -1; ++i) {
                if (c[i] == col[j]) sum += amount[i];
                if (sum >= target[j]) exp = i + 1;
            }
            assert(got[j] == exp);
        }
    }
    int time = 0;
    const int m = 200'000;
    auto all = parallel_binary_search(m, m + 2, [&] { time = 0; }, [&](int i) { assert(time == i); ++time; }, [&](int j) { return time >= j; });
    for (int j = 0; j <= m; ++j) assert(all[j] == j);
    assert(all.back() == -1);
}
