#pragma once
#include <algorithm>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>
#include "geometry.hpp"

// 頂点候補 n 個と対象点 m 個を固定し、指定した 3 頂点の三角形の内部にある対象点を数える。
// 境界は除き、同じ座標の点は重複して数える。退化した三角形は 0。外積は符号付き 128 bit に収まること。
// 構築は時間 O(m log(m+1) + n²(m+1))、空間 O(n²+m)。count は時間・追加空間 O(1)。
struct TrianglePointCounter {
    TrianglePointCounter(const std::vector<Point>& vertices, const std::vector<Point>& points)
        : vertices_(vertices), lower_(vertices.size()), upper_(vertices.size()), left_(vertices.size(), std::vector<int>(vertices.size())) {
        // 辞書順を横軸の順とみなす（x を x + εy に微小にずらすのと同じ）。
        int n = int(vertices.size());
        auto sorted = points;
        std::sort(sorted.begin(), sorted.end());
        for (int i = 0; i < n; ++i) {
            lower_[i] = int(std::lower_bound(sorted.begin(), sorted.end(), vertices[i]) - sorted.begin());
            upper_[i] = int(std::upper_bound(sorted.begin(), sorted.end(), vertices[i]) - sorted.begin());
        }
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                // 両端の間だけで、有向辺の左側にある点を数える。辺上の点はどちらにも入れない。
                if (upper_[i] >= lower_[j]) continue;
                int left = 0, right = 0;
                for (int k = upper_[i]; k < lower_[j]; ++k) {
                    auto side = cross_wide(vertices[i], vertices[j], sorted[k]);
                    left += side > 0;
                    right += side < 0;
                }
                left_[i][j] = left;
                left_[j][i] = right;
            }
        }
    }

    // 頂点番号は 0 始まり。順番は任意。
    int count(int a, int b, int c) const {
        assert(0 <= std::min({a, b, c}) && std::max({a, b, c}) < int(vertices_.size()));
        int dir = orientation(vertices_[a], vertices_[b], vertices_[c]);
        if (dir == 0) return 0;
        if (dir < 0) std::swap(b, c);

        // 反時計回りにたどると、両端の間にある点は内部なら 2 回、それ以外は境界を含め 1 回数える。
        auto [l, r] = std::minmax({a, b, c}, [&](int i, int j) { return vertices_[i] < vertices_[j]; });
        return int(long(left_[a][b]) + left_[b][c] + left_[c][a] - (lower_[r] - upper_[l]));
    }

    void dump() const {
#ifdef LOCAL
        for (const auto& row : left_) {
            std::cerr << '[';
            for (int i = 0; i < int(row.size()); ++i) {
                if (i) std::cerr << ' ';
                std::cerr << row[i];
            }
            std::cerr << "]\n";
        }
#endif
    }

   private:
    std::vector<Point> vertices_;
    std::vector<int> lower_, upper_;
    std::vector<std::vector<int>> left_;
};
