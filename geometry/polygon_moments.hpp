#pragma once
#include <cassert>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>
#include "geometry.hpp"

// 周順の整数座標の頂点列から、弦で閉じた部分の符号付き面積と一次モーメントを求める。
// 最初の頂点を末尾に重ねない。外積、座標との積、累積和と差は符号付き 128 bit に収まること。
// 構築・空間 O(n)、slice は O(1)。反時計回りが正。自己交差する場合は符号付きの寄与を足す。
struct PolygonMoments {
    struct Result {
        __int128_t signed_area2 = 0, moment_x6 = 0, moment_y6 = 0;

        // 面積が 0 でないときの重心。割り算の直前まで整数で計算する。
        std::pair<long double, long double> centroid() const {
            assert(signed_area2 != 0);
            long double d = 3.L * signed_area2;
            return {moment_x6 / d, moment_y6 / d};
        }

        Result operator+(const Result& b) const {
            return {signed_area2 + b.signed_area2, moment_x6 + b.moment_x6, moment_y6 + b.moment_y6};
        }
        Result operator-(const Result& b) const {
            return {signed_area2 - b.signed_area2, moment_x6 - b.moment_x6, moment_y6 - b.moment_y6};
        }
    };

    explicit PolygonMoments(const std::vector<Point>& p) : p_(p), prefix_(p.size() + 1) {
        int n = int(p.size());
        for (int i = 0; i < n; ++i) prefix_[i + 1] = prefix_[i] + edge(p[i], p[(i + 1) % n]);
    }

    // 頂点 [l, r) を巡回順に取り、最後から最初への辺を足す。全体は slice(0, n)。
    // 0 <= l <= n, l <= r <= l+n。末尾をまたぐときは r に n を足して渡す。3 点未満は全て 0。
    Result slice(int l, int r) const {
        int n = int(p_.size());
        assert(0 <= l && l <= n && l <= r && r - l <= n);
        if (r - l < 3) return {};
        int first = l % n, last = (r - 1) % n;
        Result ans = prefix_[last] - prefix_[first];
        if (last < first) ans = ans + prefix_[n];
        return ans + edge(p_[last], p_[first]);
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int i = 0; i < int(p_.size()); ++i) {
            if (i) std::cerr << ' ';
            std::cerr << '(' << p_[i].x << ',' << p_[i].y << ')';
        }
        std::cerr << "]\n";
#endif
    }

   private:
    std::vector<Point> p_;
    std::vector<Result> prefix_;

    // 原点と辺の作る三角形の符号付き面積の 2 倍、および面積 × 重心の 6 倍。
    static Result edge(Point a, Point b) {
        __int128_t c = cross_wide(a, b);
        return {c, (__int128_t(a.x) + b.x) * c, (__int128_t(a.y) + b.y) * c};
    }
};
