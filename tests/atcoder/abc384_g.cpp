#include "algorithm/coordinate_compress.hpp"
#include "algorithm/mo.hpp"
#include "data_structure/fenwick_tree.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <utility>
#include <vector>

// 現在の prefix に含まれる値の個数と和を、同じ Fenwick 木で持つ。
struct CountSum {
    long count = 0, sum = 0;
    CountSum& operator+=(const CountSum& rhs) {
        count += rhs.count;
        sum += rhs.sum;
        return *this;
    }
};

struct Prefix {
    FenwickTree<CountSum> bit;
    CountSum total;

    explicit Prefix(int m) : bit(m) {}

    long distance_sum(int rank, long value) const {
        auto [small_count, small_sum] = bit.sum(rank);  // value 未満
        return value * small_count - small_sum + (total.sum - small_sum) - value * (total.count - small_count);
    }

    void add(int rank, long value, int sign) {
        CountSum delta{sign, sign * value};
        bit.add(rank, delta);
        total += delta;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n;
    std::vector<long> ab(2 * n);
    for (auto& value : ab) std::cin >> value;
    auto [rank, values] = coordinate_compress(ab);
    std::cin >> k;
    std::vector<std::pair<int, int>> queries(k);
    for (auto& [x, y] : queries) std::cin >> x >> y;

    Prefix a(int(values.size())), b(int(values.size()));
    long current = 0;
    auto change = [&](Prefix& own, const Prefix& other, int i, int sign) {
        // 一方の端を動かすと、その 1 要素と反対側の全要素との距離和だけ増減する。
        current += sign * other.distance_sum(rank[i], ab[i]);
        own.add(rank[i], ab[i], sign);
    };

    // x と y は独立した 2 本の prefix 長。区間 [x,y) ではないので、順序だけを使う。
    int x = 0, y = 0;
    std::vector<long> answer(k);
    for (int id : mo_order(queries, std::max(1, int(n / std::sqrt(k))))) {
        auto [nx, ny] = queries[id];
        while (x < nx) change(a, b, x++, 1);
        while (x > nx) change(a, b, --x, -1);
        while (y < ny) change(b, a, n + y++, 1);
        while (y > ny) change(b, a, n + --y, -1);
        answer[id] = current;
    }
    for (long value : answer) std::cout << value << '\n';
}
