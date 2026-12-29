#include "data_structure/range_add_sum_2d.hpp"
#include "math/modint.hpp"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <random>
#include <sstream>
#include <vector>

struct Opaque {
    int value = 0;
    Opaque() = default;
    explicit Opaque(int x) : value(x) {}
    Opaque& operator+=(Opaque x) {
        value += x.value;
        return *this;
    }
    friend Opaque operator+(Opaque x, Opaque y) { return x += y; }
    friend Opaque operator-(Opaque x, Opaque y) { return Opaque(x.value - y.value); }
    friend Opaque operator*(Opaque x, Opaque y) { return Opaque(x.value * y.value); }
};

template <class T>
void check_extreme() {
    const T lo = std::numeric_limits<T>::min(), hi = std::numeric_limits<T>::max();
    RangeAddSum2D<T> initial(std::vector<std::vector<T>>{{hi, lo}, {lo, hi}});
    assert(initial.sum(0, 0, 2, 2) == -2);
    assert(initial.sum(1, 0, 2, 1) == lo);
    initial.add_rect(1, 0, 2, 1, 1);
    assert(initial.sum(0, 0, 2, 2) == -1);

    RangeAddSum2D<T> grid(5, 7);
    // 全体や接頭矩形の和が表現範囲外でも、一点や部分矩形の和は求められる。
    grid.add_rect(0, 0, 5, 7, hi);
    assert(grid.sum(4, 6, 5, 7) == hi);
    grid.add_rect(2, 3, 4, 6, lo);
    assert(grid.sum(3, 5, 4, 6) == -1);
    assert(grid.sum(0, 5, 1, 6) == hi);
    assert(grid.sum(2, 3, 2, 4) == 0);
    grid.add_rect(0, 0, 5, 7, -hi);
    assert(grid.sum(3, 5, 4, 6) == lo);
    // 最小負数を負号で取り消せないため、二回の加算に分ける。
    grid.add_rect(2, 3, 4, 6, hi);
    grid.add_rect(2, 3, 4, 6, 1);
    assert(grid.sum(0, 0, 5, 7) == 0);

    grid.add_rect(0, 0, 2, 2, hi);
    grid.add_rect(0, 0, 1, 1, lo);
    grid.add_rect(1, 1, 2, 2, lo);
    grid.add_rect(1, 1, 2, 2, lo);
    grid.add_rect(0, 0, 1, 1, lo);
    // 対角の値が lo-1、残りが hi でも合計は T に収まる。
    assert(grid.sum(0, 0, 2, 2) == -4);
}

template <class T>
void check_random(std::mt19937_64& rng, bool extreme) {
    auto random = [&](int n) { return int(rng() % n); };
    const T lo = std::numeric_limits<T>::min(), hi = std::numeric_limits<T>::max();
    int checked = 0;
    for (int h = 0; h <= 8; ++h) {
        for (int w = 0; w <= 9; ++w) {
            std::vector<std::vector<__int128_t>> a(h, std::vector<__int128_t>(w));
            for (auto& row : a)
                for (auto& v : row) v = random(101);
            RangeAddSum2D<T> grid = h == 0 ? RangeAddSum2D<T>(h, w) : RangeAddSum2D<T>(a);
            assert(grid.height() == h && grid.width() == w);
            for (int step = 0; step < 350; ++step) {
                int r1 = random(h + 1), r2 = random(h + 1);
                int c1 = random(w + 1), c2 = random(w + 1);
                if (r1 > r2) std::swap(r1, r2);
                if (c1 > c2) std::swap(c1, c2);
                if (random(2) == 0) {
                    T v = T(std::numeric_limits<T>::is_signed ? random(201) - 100 : random(101));
                    if (extreme) {
                        int kind = random(4);
                        if (kind == 0) v = lo;
                        if (kind == 1) v = hi;
                    }
                    grid.add_rect(r1, c1, r2, c2, v);
                    for (int i = r1; i < r2; ++i)
                        for (int j = c1; j < c2; ++j) a[i][j] += v;
                } else {
                    __int128_t s = 0;
                    for (int i = r1; i < r2; ++i)
                        for (int j = c1; j < c2; ++j) s += a[i][j];
                    if (lo <= s && s <= hi) {
                        assert(grid.sum(r1, c1, r2, c2) == T(s));
                        ++checked;
                    }
                }
            }
        }
    }
    assert(checked >= 5000);
}

int main() {
    RangeAddSum2D empty_input(std::vector<std::vector<int>>{});
    assert(empty_input.height() == 0 && empty_input.width() == 0);
    RangeAddSum2D<mint> initial(std::vector<std::vector<int>>{{-1, 2, 3}, {4, -5, 6}});
    initial.add_rect(0, 1, 2, 3, 7);
    assert(initial.sum(0, 0, 2, 3) == mint(37));

    RangeAddSum2D grid(3, 4);
    assert(grid.sum(0, 0, 3, 4) == 0);
    grid.add_rect(1, 1, 3, 4, 5);
    grid.add_rect(2, 0, 3, 2, -2);
    grid.add_rect(0, 0, 0, 4, 100);
    assert(grid.sum(0, 0, 3, 4) == 26);
    assert(grid.sum(2, 1, 3, 3) == 8);
    assert(grid.sum(2, 4, 3, 4) == 0);
    Opaque x(7);
    RangeAddSum2D<Opaque> opaque(2, 3);
    opaque.add_rect(0, 1, 2, 3, x);
    assert(opaque.sum(0, 0, 2, 3).value == 28);

    RangeAddSum2D<signed char> narrow(1, 2);
    narrow.add_rect(0, 0, 1, 2, -31);
    assert(narrow.sum(0, 0, 1, 2) == -62);

    std::ostringstream out;
    auto old = std::cerr.rdbuf(out.rdbuf());
    grid.dump();
    opaque.dump();
    narrow.dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "[0 0 0 0]\n[0 5 5 5]\n[-2 3 5 5]\nRangeAddSum2D (h=2, w=3)\n[-31 -31]\n");
#else
    assert(out.str().empty());
#endif

    // 両側の座標が 0 または盤面サイズと一致する場合も含む。
    RangeAddSum2D<> empty(0, 5), empty2(10, 0);
    empty.add_rect(0, 1, 0, 4, 20);
    empty2.add_rect(2, 0, 10, 0, -20);
    assert(empty.sum(0, 1, 0, 5) == 0 && empty2.sum(0, 0, 10, 0) == 0);
    check_extreme<signed char>();
    check_extreme<short>();
    check_extreme<int>();
    check_extreme<long>();
    check_extreme<__int128_t>();

    RangeAddSum2D<unsigned long> unsigned_grid(3, 5);
    constexpr unsigned long hi = std::numeric_limits<unsigned long>::max();
    unsigned_grid.add_rect(1, 2, 3, 5, hi);
    assert(unsigned_grid.sum(1, 3, 2, 4) == hi);
    assert(unsigned_grid.sum(0, 0, 1, 5) == 0);

    RangeAddSum2D<__uint128_t> wide_grid(3, 5);
    constexpr __uint128_t wide_hi = std::numeric_limits<__uint128_t>::max();
    wide_grid.add_rect(1, 2, 3, 5, wide_hi);
    assert(wide_grid.sum(1, 3, 2, 4) == wide_hi);
    assert(wide_grid.sum(0, 0, 1, 5) == 0);

    RangeAddSum2D<mint> mod_grid(5, 7);
    mod_grid.add_rect(0, 0, 5, 7, mint(998244352));
    mod_grid.add_rect(3, 2, 5, 7, 2);
    assert(mod_grid.sum(0, 0, 5, 7) == mint(-15));
    assert(mod_grid.sum(3, 2, 4, 4) == 2);
    dmint::set_mod(17);
    RangeAddSum2D<dmint> dyn(5, 7);
    dyn.add_rect(1, 3, 5, 7, 16);
    assert(dyn.sum(0, 0, 5, 7) == 1);

    std::mt19937_64 rng(37);
    check_random<short>(rng, true);
    check_random<int>(rng, true);
    check_random<long>(rng, false);
    check_random<long>(rng, true);
    check_random<unsigned long>(rng, true);
}
