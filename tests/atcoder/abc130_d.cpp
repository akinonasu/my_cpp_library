#include "algorithm/two_pointers.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    long k;
    std::cin >> n >> k;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;

    // 全要素が正なので、和が K 以上になった後で区間を広げても条件を満たす。
    long sum = 0;
    auto valid = [&] { return sum >= k; };
    auto push = [&](int r) { sum += a[r]; };
    auto pop = [&](int l) { sum -= a[l]; };
    long answer = 0;
    shakutori_min(n, valid, push, pop, [&](int, int r) {
        // 最短の右端が r なら、r から n までの全ての右端を選べる。
        if (r != -1) answer += n - r + 1;
    });
    std::cout << answer << '\n';
}
