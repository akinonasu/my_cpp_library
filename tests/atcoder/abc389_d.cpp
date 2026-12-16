#include "math/kth_root_integer.hpp"

#include <iostream>

int main() {
    long r;
    std::cin >> r;

    // 座標を 2 倍すると、最も遠い頂点の条件は (2|x|+1)² + (2|y|+1)² <= 4r²。
    long answer = 0;
    for (long x = 0; x < r; ++x) {
        long dx = 2 * x + 1;
        long dy = kth_root_integer(4 * r * r - dx * dx);
        long max_y = (dy - 1) / 2;
        answer += (x == 0 ? 1 : 2) * (2 * max_y + 1);
    }
    std::cout << answer << '\n';
}
