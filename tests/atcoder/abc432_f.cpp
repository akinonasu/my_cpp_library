#include "algorithm/zero_sum_partision.hpp"

#include <iostream>
#include <numeric>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<long> balance(n);
    for (long& x : balance) std::cin >> x;
    long total = std::accumulate(balance.begin(), balance.end(), 0L);
    if (total % n != 0) {
        std::cout << -1 << '\n';
        return 0;
    }

    // 平均を引き、余りを正、不足を負とする。余った分だけを渡すので所持数を超えない。
    for (long& x : balance) x -= total / n;
    auto moves = min_balance_transfers(balance);
    std::cout << moves.size() << '\n';
    for (auto [from, to, amount] : moves) std::cout << from + 1 << ' ' << to + 1 << ' ' << amount << '\n';
}
