#include "algorithm/two_pointers.hpp"

#include <iostream>
#include <set>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, d;
    std::cin >> n >> d;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;

    // D > 0 なので、条件を満たす区間に同じ値は 2 つ入らない。
    std::set<int> window;
    auto can_push = [&](int r) {
        // 開区間 (a[r] - D, a[r] + D) に値がなければ追加できる。
        auto it = window.upper_bound(a[r] - d);
        return it == window.end() || *it >= a[r] + d;
    };
    auto push = [&](int r) { window.insert(a[r]); };
    auto pop = [&](int l) { window.erase(a[l]); };
    std::cout << count_subarrays_max(n, can_push, push, pop) << '\n';
}
