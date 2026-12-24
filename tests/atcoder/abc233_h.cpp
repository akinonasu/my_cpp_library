#include "data_structure/wavelet_matrix.hpp"
#include "geometry/chebyshev_manhattan_dist.hpp"

#include <algorithm>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::pair<long, long>> trees(n);
    for (auto& [x, y] : trees) std::cin >> x >> y;
    auto points = manhattan_to_chebyshev(trees);
    std::sort(points.begin(), points.end());

    // u 順に並べると、矩形の横幅は一つの添字区間になり、縦幅は v の値域になる。
    constexpr int limit = 200000;  // 元の座標は [0, 100000] なので、u とマンハッタン距離はこの値以下。
    std::vector<int> before(limit + 2);
    std::vector<long> v(n);
    for (int i = 0; i < n; ++i) {
        ++before[points[i].first + 1];
        v[i] = points[i].second;
    }
    std::partial_sum(before.begin(), before.end(), before.begin());  // before[z] は u < z の木の本数。
    auto index = [&](long z) { return before[std::clamp(z, 0L, long(limit + 1))]; };
    WaveletMatrix<long, void> wm(v);

    int q;
    std::cin >> q;
    while (q--) {
        long a, b;
        int k;
        std::cin >> a >> b >> k;
        // ひし形に k 本以上入る最小半径。距離 0 の場合と同距離の木も含む。
        long lo = -1, hi = limit;
        while (hi - lo > 1) {
            long mid = (lo + hi) / 2;
            auto rect = manhattan_disk_to_chebyshev_rect(a, b, mid);
            int count = wm.range_freq(index(rect.xl), index(rect.xr), rect.yl, rect.yr);
            if (count >= k) hi = mid;
            else lo = mid;
        }
        std::cout << hi << '\n';
    }
}
