#include "algorithm/zero_sum_partision.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<long> k(n);
    for (long& x : k) std::cin >> x;

    // A に入れる部署の部分集合を全列挙する。最後の集合は全部署なので、その和が総人数。
    auto sums = subset_sums(k);
    long total = sums.back();
    long answer = total;
    for (long a : sums) answer = std::min(answer, std::max(a, total - a));
    std::cout << answer << '\n';
}
