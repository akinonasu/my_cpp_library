#include "data_structure/k_smallest_sum.hpp"

#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <vector>

int main() {
    std::mt19937 rng(306);
    for (int n = 0; n <= 30; ++n) {
        std::vector<int> a(n);
        for (int& x : a) x = int(rng() % 11) - 5;
        KSmallestSum small(n / 2, a);
        KLargestSum large(n / 2, a);
        assert(!small.replace(6, 1) && !large.replace(6, 1));
        for (int step = 0; step < 500; ++step) {
            auto b = a;
            std::sort(b.begin(), b.end());
            int k = std::min(n, small.k());
            assert(small.sum() == std::accumulate(b.begin(), b.begin() + k, 0L));
            assert(large.sum() == std::accumulate(b.end() - k, b.end(), 0L));
            if (n == 0 || rng() % 3 == 0) {
                int next = int(rng() % (n + 3));
                small.set_k(next);
                large.set_k(next);
            } else {
                int i = int(rng() % n), x = int(rng() % 11) - 5;
                assert(small.replace(a[i], x) && large.replace(a[i], x));
                a[i] = x;
            }
        }
    }
    KLargestSum top(2, std::vector<long>{5000000000L, -1, -1});
    assert(top.replace(-1, 1) && top.sum() == 5000000001L);
    top.dump();
}
