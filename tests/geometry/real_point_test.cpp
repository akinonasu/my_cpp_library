#include "geometry/real_point.hpp"
#include <type_traits>

static_assert(std::is_convertible_v<Point, RealPoint>);
static_assert(!std::is_convertible_v<RealPoint, Point>);
static_assert(RealPoint{}.x == 0 && RealPoint{}.y == 0);
static_assert(RealPoint{0.25L, -1.75L}.y == -1.75L);

int main() {
    constexpr Point p{-12, 34};
    auto [x, y] = RealPoint(p);
    return !(x == -12 && y == 34);
}
