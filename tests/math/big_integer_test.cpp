#include "math/big_integer.hpp"

#include <cassert>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {
template <class E, class F>
void expect_exception(F f) {
    try {
        f();
    } catch (const E&) {
        return;
    }
    assert(false);
}
}  // namespace

int main() {
    assert(BigInt("-000") == 0 && BigInt("+000042") == 42);
    assert(BigInt(std::numeric_limits<long long>::min()).to_string() == std::to_string(std::numeric_limits<long long>::min()));
    assert(BigInt(std::numeric_limits<unsigned long long>::max()).to_string() == std::to_string(std::numeric_limits<unsigned long long>::max()));
    assert(BigInt(-1000001) < -1000000 && BigInt(999999) < 1000000);
    std::istringstream in("+00123 12x");
    BigInt value;
    in >> value;
    assert(value == 123);
    in >> value;
    assert(in.fail() && value == 123);
    std::ostringstream os;
    os << -value;
    assert(os.str() == "-123");
    expect_exception<std::invalid_argument>([] { (void)BigInt("-"); });
    expect_exception<std::invalid_argument>([] { (void)BigInt("123z"); });
    expect_exception<std::domain_error>([] { (void)(BigInt(3) % 0); });
    for (int sa : {-1, 1}) {
        for (int sb : {-1, 1}) {
            int a = 29 * sa, b = 7 * sb;
            auto [q, r] = BigInt(a).divmod(b);
            assert(q == a / b && r == a % b && q * b + r == a);
        }
    }

    BigInt alias("-999999");
    alias += alias;
    assert(alias == -1999998);
    alias *= alias;
    assert(alias == BigInt("3999992000004"));
    alias /= alias;
    assert(alias == 1);
    alias %= alias;
    assert(alias == 0);
    alias = -42;
    alias -= alias;
    assert(alias == 0);

    // (10^n-1)^2。桁境界と筆算・NTTの切替付近も確認する。
    for (int n : {1, 6, 7, 767, 768, 769, 3077}) {
        BigInt a(std::string(n, '9'));
        assert((a * a).to_string() == std::string(n - 1, '9') + "8" + std::string(n - 1, '0') + "1");
    }

    // P=10^1601、P²+7P+14 = (P+3)(P+4)+2。除数と商がともに長い。
    std::string zeroes(1600, '0');
    BigInt a("1" + zeroes + "7" + zeroes.substr(1) + "14");
    BigInt b("1" + zeroes + "3");
    auto [q, r] = (-a).divmod(b);
    assert(q.to_string() == "-1" + zeroes + "4" && r == -2);

    // 上限は入力だけでなく演算結果にも適用する。失敗しても元の値を残す。
    std::string cap_digits(BigInt::max_digits, '9');
    BigInt cap(cap_digits);
    expect_exception<std::length_error>([&] { cap += 1; });
    expect_exception<std::length_error>([&] { cap *= 2; });
    assert(cap.to_string() == cap_digits);
    expect_exception<std::length_error>([] { (void)BigInt(std::string(BigInt::max_digits + 1, '1')); });
}
