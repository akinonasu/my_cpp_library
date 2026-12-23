#include "algorithm/monotone_prefix.hpp"

#include <iostream>

int main() {
    int r;
    std::cin >> r;

    // 原点以外の中心は、90 度ずつ回すとちょうど 1 つが x > 0, y >= 0 に入る。
    long answer = 1;
    auto inside = [r](int i, int y) {
        long dx = 2L * (i + 1) + 1, dy = 2L * y + 1;  // 最も遠い頂点 (x+1/2, y+1/2) の座標を 2 倍
        return dx * dx + dy * dy <= 4L * r * r;
    };
    for_each_monotone_prefix(r - 1, r, inside, [&](int, int k) { answer += 4L * k; });
    std::cout << answer << '\n';
}
