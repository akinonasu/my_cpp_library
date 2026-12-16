#include "algorithm/coordinate_compress.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int h, w, n;
    std::cin >> h >> w >> n;
    std::vector<int> a(n), b(n);
    for (int i = 0; i < n; ++i) std::cin >> a[i] >> b[i];

    // 数字のある行・列だけが元の順序で残る。各カードの新しい位置はそれぞれの順位で決まる。
    auto row = coordinate_compress(a).first;
    auto col = coordinate_compress(b).first;
    for (int i = 0; i < n; ++i) std::cout << row[i] + 1 << ' ' << col[i] + 1 << '\n';
}
