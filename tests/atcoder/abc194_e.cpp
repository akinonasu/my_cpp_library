#include "algorithm/range_mex.hpp"

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;

    // 長さ M の全区間を半開区間で登録し、各区間の mex のうち最小のものを選ぶ。
    std::vector<std::pair<int, int>> queries;
    queries.reserve(n - m + 1);
    for (int l = 0; l + m <= n; ++l) queries.emplace_back(l, l + m);
    auto mex = range_mex(a, queries);
    std::cout << *std::min_element(mex.begin(), mex.end()) << '\n';
}
