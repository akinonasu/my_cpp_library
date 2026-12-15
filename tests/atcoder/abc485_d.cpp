#include "data_structure/swag.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::string s;
    std::cin >> n >> s;
    auto bit = [&](int i) { return 1 << (s[i] - 'A'); };
    constexpr int all = 0b111;

    // 左端・右端からそれぞれ 3 文字が揃う最短の範囲を確保する。
    int first = 0, last = n;
    for (int mask = 0; first < n && mask != all;) mask |= bit(first++);
    for (int mask = 0; last > 0 && mask != all;) mask |= bit(--last);

    // 中央 [l, r) の文字集合を OR で保つ。左端を削っても右端を戻す必要はない。
    AggregateDeque<int, [](int x, int y) { return x | y; }, [] { return 0; }> middle;
    long answer = 0;
    for (int l = first, r = first; l < last; ++l) {
        while (r < last && middle.prod() != all) middle.push_back(bit(r++));
        if (middle.prod() != all) break;
        answer += last - r + 1;
        middle.pop_front();
    }
    std::cout << answer << '\n';
}
