#include "math/rational.hpp"

#include <cassert>
#include <limits>
#include <numeric>
#include <random>
#include <stdexcept>

template <class Error, class F>
void expect_error(F f) {
    try {
        f();
    } catch (const Error&) {
        return;
    }
    assert(false);
}

int main() {
    constexpr long lo = std::numeric_limits<long>::min(), hi = std::numeric_limits<long>::max();
    assert(Rational() == 0 && Rational(0, lo).den() == 1);
    assert(Rational(-10, -15) == Rational(2, 3));
    assert(Rational(1, -2) == -Rational(1, 2));
    assert(Rational(lo, lo) == 1 && Rational(lo, -2) == -(lo / 2));
    assert(Rational(2, lo) == Rational(-1, -(lo / 2)));
    assert(Rational(lo, hi) < -1 && Rational(lo, hi) > -2);
    assert(Rational(hi - 1, hi) > Rational(hi - 2, hi - 1));

    // 中間結果は long を超えるが、既約な答えは表現できる。
    assert(Rational(lo, hi) - Rational(lo, hi) == 0);
    assert(Rational(hi, 2) + Rational(hi, 2) == hi);
    assert(Rational(lo, hi) * hi == lo);
    assert(Rational(lo) / Rational(lo) == 1);
    assert(Rational(hi - 1, hi) * Rational(hi, hi - 1) == 1);
    expect_error<std::domain_error>([] { Rational(0, 0); });
    expect_error<std::domain_error>([] { Rational(1, 3) / 0; });
    expect_error<std::overflow_error>([&] { Rational(lo, -1); });
    expect_error<std::overflow_error>([&] { Rational(1, lo); });
    expect_error<std::overflow_error>([&] { -Rational(lo); });
    expect_error<std::overflow_error>([&] { Rational(hi) + 1; });
    expect_error<std::overflow_error>([&] { Rational(lo) - 1; });
    expect_error<std::overflow_error>([&] { Rational(lo) * lo; });
    expect_error<std::overflow_error>([&] { Rational(1, hi) / 2; });
    expect_error<std::overflow_error>([&] { Rational(lo, hi) + Rational(lo, hi); });

    Rational x = 2;
    x += Rational(1, 3);
    x -= 1;
    x *= 3;
    x /= -8;
    assert(x.num() == -1 && x.den() == 2);
    x.dump();

    // 小さい入力では約分前の式と交差積で照合できる。
    std::mt19937 rng(274);
    for (int it = 0; it < 10000; ++it) {
        long a = long(rng() % 2001) - 1000, b = 1 + rng() % 1000;
        long c = long(rng() % 2001) - 1000, d = 1 + rng() % 1000;
        Rational p(a, b), q(c, d);
        auto check = [](Rational z, long n, long m) {
            assert(z.den() > 0 && std::gcd(z.num(), z.den()) == 1);
            assert(z.num() * m == z.den() * n);
        };
        assert((p < q) == (a * d < b * c));
        assert((p == q) == (a * d == b * c));
        check(p + q, a * d + b * c, b * d);
        check(p - q, a * d - b * c, b * d);
        check(p * q, a * c, b * d);
        if (c != 0) check(p / q, a * d, b * c);
    }
}
