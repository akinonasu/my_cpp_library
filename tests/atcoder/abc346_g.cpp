#include "geometry/rectangle_coverage_areas.hpp"

#include <array>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> last(n + 1, -1);
    std::vector<std::array<long, 4>> rects(n);
    for (int i = 0; i < n; ++i) {
        int x;
        std::cin >> x;
        // 同じ値の前後の位置を j, k とすると、位置 i だけを含む端点対は [j+1,i+1) × [i,k)。
        // 次の出現が分かるまでは k = n とし、前回の長方形の上端を今回の位置で確定する。
        int j = last[x];
        rects[i] = {j + 1, i + 1, i, n};
        if (j != -1) rects[j][3] = i;
        last[x] = i;
    }

    // 1 度だけ現れる値が複数あっても、長方形の和集合なら各端点対を 1 回だけ数えられる。
    std::cout << long(rectangle_coverage_areas(rects, 1)[0]) << '\n';
}
