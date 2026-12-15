#include "math/big_integer_division.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <string>

int main() {
    auto check = [](const std::string& a, const std::string& b, const std::string& q, const std::string& r) {
        auto [quotient, remainder] = big_integer_divmod<16>(a, b);
        assert(quotient == q && remainder == r);
    };
    check("000", "000F", "0", "0");
    check("0012", "123", "0", "12");
    check("ABCDEF", "ABCDEF", "1", "0");
    check("100000000000000000000", "FFFFFFFFFF", "10000000001", "1");

    auto hex = [](unsigned long x) {
        std::string s;
        do {
            s.push_back("0123456789ABCDEF"[x % 16]);
            x /= 16;
        } while (x);
        std::reverse(s.begin(), s.end());
        return s;
    };
    std::mt19937_64 rng(20261215);
    for (int i = 0; i < 2000; ++i) {
        unsigned long a = rng(), b = std::max(1UL, rng() >> (i % 64));
        check(hex(a), hex(b), hex(a / b), hex(a % b));
    }

    // (B-1) の後ろに F を n 個並べた数は B×16^n-1。商の全桁が F で、余りも最大。
    for (int n : {639, 640, 641, 1280, 1281, 5120}) {
        for (std::string prefix : {"1", "7FFFF", "80000", "FFFFF"}) {
            std::string b = prefix + std::string(n - 1, '0') + '1';
            std::string r = prefix + std::string(n, '0');
            std::string q(n, 'F');
            check(r + q, b, q, r);
            check(b + std::string(n, '0'), b, "1" + std::string(n, '0'), "0");
        }
    }
}
