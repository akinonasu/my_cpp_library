#include "geometry/real_geometry.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <limits>
#include <numbers>
#include <vector>

bool near(long double a, long double b, long double eps = 1e-14L) {
    return std::abs(a - b) <= eps * std::max(1.0L, std::abs(b));
}

void check(RealPoint p, long double x, long double y) { assert(near(p.x, x) && near(p.y, y)); }

int main() {
    // 整数点・実数点を混在させられる。既定の回転中心は原点、角度は反時計回りのラジアン。
    const long double pi = std::numbers::pi_v<long double>;
    Point p{3, 2};
    check(rotate_point(p, pi / 2), -2, 3);
    check(rotate_point(p, -pi / 2, {1.5L, -0.5L}), 4, -2);
    check(rotate_point({1.5L, -0.5L}, 123, {1.5L, -0.5L}), 1.5L, -0.5L);
    check(rotate_point({1, 0}, pi / 3), 0.5L, std::sqrt(3.0L) / 2);

    check(rotate_point({1, 0}, 0, {1e25L, 0}), 1, 0);
    // 遠い中心の周りの微小回転。x の変位は 10^25 × (1−cos(10^-12)) ≈ 5。
    check(rotate_point({1, 0}, 1e-12L, {1e25L, 0}), 6, -1e13L);

    // 線分への射影ではなく、端点を越える垂線の足。戻り値をそのまま次の操作に使える。
    auto foot = project_onto_line({5, 4}, {0.5L, 1.25L}, {1.5L, 1.25L});
    check(foot, 5, 1.25L);
    check(reflect_across_line(foot, {0, 0}, {0, 2}), -5, 1.25L);

    // 小整数座標を全探索。整数で計算した陰関数 ax+by+c=0 から直接期待値を作る。
    std::vector<Point> points;
    for (int x = -2; x <= 2; ++x) {
        for (int y = -2; y <= 2; ++y) points.emplace_back(x, y);
    }
    for (Point u : points) {
        for (Point a : points) {
            for (Point b : points) {
                if (a == b) continue;
                long A = a.y - b.y, B = b.x - a.x, C = a.x * b.y - b.x * a.y;
                long d = A * u.x + B * u.y + C, q = A * A + B * B;
                long double px = static_cast<long double>(u.x * q - A * d) / q;
                long double py = static_cast<long double>(u.y * q - B * d) / q;
                check(project_onto_line(u, a, b), px, py);
                check(reflect_across_line(u, a, b), 2 * px - u.x, 2 * py - u.y);
                assert(near(point_line_distance(u, a, b), std::abs(d) / std::sqrt(static_cast<long double>(q))));
            }
        }
    }
    // 巨大な積の差が 1。距離を射影座標どうしの差で求めると 0 に丸まることがある。
    constexpr long n = 1000000000000000000L;
    long double d = point_line_distance(Point{n - 1, n - 2}, {0, 0}, Point{n, n - 1});
    assert(near(d * std::hypot(static_cast<long double>(n), static_cast<long double>(n - 1)), 1));
    // 始点が遠い場合や点が軸から遠い場合でも、直線上で各座標を無用に失わない。
    check(project_onto_line({2, 3}, {1e25L, 1}, {2e25L, 1}), 2, 1);
    check(project_onto_line({2, 1e25L}, {0, 1}, {1, 1}), 2, 1);
    // 入力・出力が有限な長い/短い方向。方向の長さの二乗を直接計算しない。
    constexpr int large_exponent = std::numeric_limits<long double>::max_exponent * 2 / 3;
    for (int exponent : {-large_exponent, large_exponent}) {
        long double s = std::ldexp(1.0L, exponent);
        check(project_onto_line({3, 1}, {0, 0}, {s, s}), 2, 2);
        assert(near(point_line_distance({3, 1}, {0, 0}, {s, s}), std::sqrt(2.0L)));
    }
}
