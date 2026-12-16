#include "math/convolution/relaxed_convolution.hpp"

#include <cassert>
#include <climits>
#include <random>
#include <vector>

namespace {
constexpr int mod = 998244353;

void check(const std::vector<int>& a, const std::vector<int>& b) {
    RelaxedConvolution conv;
    assert(conv.size() == 0);
    for (int i = 0; i < int(a.size()); ++i) {
        long sum = 0;
        for (int j = 0; j <= i; ++j) sum = (sum + long(a[j]) * b[i - j]) % mod;
        assert(conv.push(a[i], b[i]) == (sum + mod) % mod);
        assert(conv.size() == i + 1);
    }
}
} // namespace

int main() {
    RelaxedConvolution small;
    small.dump();
    assert(small.push(2, 3) == 6);
    assert(small.push(1, 4) == 11);
    assert(small.push(5, 0) == 19);
    small.dump();

    check({INT_MIN, INT_MAX, 0, mod, -1}, {INT_MIN, -1, -mod, 0, INT_MAX});
    std::mt19937 rng(315);
    for (int t = 0; t < 80; ++t) {
        int n = (t == 0 ? 2049 : int(rng() % 400));
        std::vector<int> a(n), b(n);
        for (int& x : a) x = int(rng());
        for (int& x : b) x = int(rng());
        check(a, b);
        check(a, a);
    }

    // 2 冪の前後をまたいで、過去の出力で次の入力を決める。C_{i+1} = Σ C_j C_{i-j}。
    RelaxedConvolution catalan;
    int c = 1;
    for (int i = 0; i <= (1 << 15); ++i) {
        int next = catalan.push(c, c);
        assert(long(i + 2) * next % mod == long(4 * i + 2) * c % mod);
        c = next;
    }
}
