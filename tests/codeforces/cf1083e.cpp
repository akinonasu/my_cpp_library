#include "data_structure/monotone_cht.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    struct Rectangle {
        long x, y, cost;
    };
    int n;
    std::cin >> n;
    std::vector<Rectangle> rectangles(n);
    for (auto& [x, y, cost] : rectangles) std::cin >> x >> y >> cost;

    // 包含がないので、幅を昇順に並べると高さは降順になる。
    std::sort(rectangles.begin(), rectangles.end(), [](const Rectangle& a, const Rectangle& b) { return a.x < b.x; });
    MonotoneCHT hull;
    hull.add_line(0, 0);  // まだ長方形を選んでいない状態。
    long ans = 0;
    for (const auto& [x, y, cost] : rectangles) {
        // 直前に選んだ長方形の幅を x_j とすると、増える面積は (x - x_j) * y。
        // 傾き -x_j を降順で追加し、-y を昇順で問い合わせて、符号を反転して最大値を取る。
        const long dp = long(x * y - cost - hull.query(-y).second);
        ans = std::max(ans, dp);
        hull.add_line(-x, -dp);
    }
    std::cout << ans << '\n';
}
