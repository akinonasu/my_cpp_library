#include "math/binomial_prefix_sum.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <random>
#include <utility>
#include <vector>

// 小さい n はパスカルの三角形を加算だけで作り、全ての打ち切り位置を照合する。
template <class Mint>
void check(int limit) {
    std::vector<std::vector<Mint>> prefix(limit + 1);
    std::vector<std::pair<int, int>> queries;
    std::vector<Mint> row(limit + 1);
    row[0] = 1;
    for (int n = 0; n <= limit; ++n) {
        for (int i = n; i > 0; --i) row[i] += row[i - 1];
        Mint sum = 0;
        for (int i = 0; i <= n; ++i) prefix[n].push_back(sum += row[i]);
        for (int k = -1; k <= n + 1; ++k) queries.emplace_back(n, k);
    }
    queries.emplace_back(limit, std::numeric_limits<int>::min());
    queries.emplace_back(limit, std::numeric_limits<int>::max());
    queries.emplace_back(limit, limit / 2);
    std::mt19937 rng(123456);
    std::shuffle(queries.begin(), queries.end(), rng);
    auto ans = binomial_prefix_sum<Mint>(queries);
    assert(ans.size() == queries.size());
    for (int i = 0; i < int(ans.size()); ++i) {
        auto [n, k] = queries[i];
        assert(ans[i] == (k < 0 ? Mint(0) : prefix[n][std::min(n, k)]));
    }
}

int main() {
    assert(binomial_prefix_sum({}).empty());
    check<StaticModInt<3>>(2);
    check<mint>(150);
    dmint::set_mod(101);
    check<dmint>(100);

    // 奇数行の中央までの和は全体の半分。端では 1 項だけ除いた値も調べる。
    auto ans = binomial_prefix_sum({{199999, 99999}, {200000, 199999}, {200000, 1}});
    assert(ans[0] == mint(2).pow(199998));
    assert(ans[1] == mint(2).pow(200000) - 1);
    assert(ans[2] == mint(200001));
}
