#include "algorithm/monotone_prefix.hpp"

#include <algorithm>
#include <iostream>

int main() {
    long n;
    std::cin >> n;
    auto value = [](long a, long b) { return (a + b) * (a * a + b * b); };

    int limit = 0;
    while (value(limit, 0) < n) ++limit;
    long answer = value(limit, 0);  // limit³ が候補なので、両変数とも limit まででよい。
    auto below = [&](int a, int b) { return value(a, b) < n; };
    for_each_monotone_prefix(limit + 1, limit + 1, below, [&](int a, int k) {
        // value(a, limit) >= n なので、k は必ず範囲内の最初の候補。
        answer = std::min(answer, value(a, k));
    });
    std::cout << answer << '\n';
}
