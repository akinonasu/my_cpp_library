#include "math/big_integer_division.hpp"

#include <cassert>
#include <random>
#include <string>

int main() {
    auto check = [](const std::string& a, const std::string& b, const std::string& q, const std::string& r) {
        auto [actual_q, actual_r] = big_integer_divmod(a, b);
        assert(actual_q == q && actual_r == r);
    };
    check("000", "01", "0", "0");
    check("00043", "050", "0", "43");
    check("00043", "043", "1", "0");
    check("100000000000000000000", "9999999999", "10000000001", "1");
    std::mt19937_64 rng(51408);
    for (int i = 0; i < 10000; ++i) {
        auto a = rng(), b = (rng() >> (i % 64)) | 1;
        check(std::to_string(a), std::to_string(b), std::to_string(a / b), std::to_string(a % b));
    }

    // x = 10^k、(x³ - 1) / (x - 1) = x² + x + 1。筆算と Newton 法の境界、商の繰り上がりを調べる。
    for (int k : {1, 6, 7, 1536, 1537, 1554, 1555, 4097, 12001}) {
        std::string unit = "1" + std::string(k - 1, '0');
        std::string b(k, '9'), a(3 * k, '9'), q = unit + unit + "1";
        check(a, b, q, "0");
        check("1" + std::string(3 * k, '0'), b, q, "1");
        a.back() = '8';
        q.back() = '0';
        check(a, b, q, std::string(k - 1, '9') + "8");
        check(std::string(5 * k, '9'), "1" + std::string(k, '0'), std::string(4 * k, '9'), b);
    }
}
