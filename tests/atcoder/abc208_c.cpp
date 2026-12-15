#include "algorithm/fair_distribution.hpp"

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    long k;
    std::cin >> n >> k;
    std::vector<std::pair<int, int>> people(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> people[i].first;
        people[i].second = i;
    }
    std::sort(people.begin(), people.end());

    // 国民番号の小さい順に余りを配る。配分は順位で引き、答えは入力順に戻す。
    FairDistribution candy(k, n);
    std::vector<long> ans(n);
    for (int rank = 0; rank < n; ++rank) ans[people[rank].second] = candy[rank];
    for (long x : ans) std::cout << x << '\n';
}
