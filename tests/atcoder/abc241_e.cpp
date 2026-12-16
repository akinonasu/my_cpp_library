#include "algorithm/doubling.hpp"

#include <functional>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    long k;
    std::cin >> n >> k;
    std::vector<long> a(n);
    for (long& x : a) std::cin >> x;

    // 余り i から次の余りに移り、辺の重みには追加するアメの個数をそのまま持たせる。
    std::vector<int> next(n);
    for (int i = 0; i < n; ++i) next[i] = (i + a[i]) % n;
    Doubling db(next, a, k, std::plus<long>{}, 0L);
    std::cout << db.jump(0, k).val << '\n';
}
