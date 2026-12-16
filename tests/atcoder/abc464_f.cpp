#include "algorithm/subset_sum_by_size.hpp"
#include "math/combination.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    long x;
    std::cin >> n >> x;
    std::vector<long> a(n);
    for (long& v : a) std::cin >> v;

    // 一様な順列の先頭 k 個の和が x 未満なら次も開ける。各集合の確率は 1/C(n,k)。
    auto stats = subset_sum_less_by_size(a, x);
    Combination<mint> comb(n + 1);
    mint total = std::accumulate(a.begin(), a.end(), 0L);
    mint ans = 0;
    for (int k = 0; k < n; ++k) {
        // 次の金額の期待値は、まだ開けていない金庫の合計を残り個数で割ったもの。
        auto [count, sum] = stats[k];
        mint remaining = total * count - long(sum % mint::mod());
        ans += remaining / (comb.C(n, k) * (n - k));
    }
    std::cout << ans << '\n';
}
