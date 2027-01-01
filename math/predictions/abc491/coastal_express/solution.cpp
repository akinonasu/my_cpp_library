// ABC491向け独自練習問題（公式問題の解答ではありません）。
// Source: https://github.com/akinonasu/my_cpp_library/blob/main/math/predictions/abc491/coastal_express/solution.cpp
#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

struct Fenwick {
    std::vector<long> bit;
    explicit Fenwick(int n) : bit(n + 1, 0) {}
    void add(int i, long v) {
        for (++i; i < int(bit.size()); i += i & -i) bit[i] += v;
    }
    long sum(int r) const { // [0, r)
        long res = 0;
        for (; r > 0; r -= r & -r) res += bit[r];
        return res;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<std::pair<long, long>> p(n);
    std::vector<long> xs;
    xs.reserve(n);
    for (auto& [x, y] : p) {
        std::cin >> x >> y;
        xs.push_back(x);
    }
    std::sort(xs.begin(), xs.end());
    xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
    std::sort(p.begin(), p.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    });
    Fenwick cnt(int(xs.size())), sum_x(int(xs.size()));
    auto index = [&](long z) {
        return int(std::lower_bound(xs.begin(), xs.end(), z) - xs.begin());
    };
    auto ramp = [&](long z) { // Σ max(0, z-u)
        int r = index(z);
        return z * cnt.sum(r) - sum_x.sum(r);
    };
    long seen = 0, sum_y = 0, ans = 0;
    for (auto [x, y] : p) {
        long saving = ramp(x + 2 * y) - 2 * ramp(x) + ramp(x - 2 * y);
        ans += sum_y + seen * y - saving;
        int i = index(x);
        cnt.add(i, 1);
        sum_x.add(i, x);
        ++seen;
        sum_y += y;
    }
    std::cout << ans << '\n';
}
