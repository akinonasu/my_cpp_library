#pragma once
#include <compare>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>

// 正の分母を持つ既約分数。入力は long、0 は 0/1。比較・四則演算に丸め誤差はない。
// 分母 0・0 除算は std::domain_error、約分後の分子・分母が long の範囲外なら std::overflow_error。
// 分数の構築・四則演算は約分前の分子と分母の絶対値の最大を M として O(log(M+1))。
// 整数からの構築・比較は O(1)、追加空間はいずれも O(1)。
struct Rational {
    Rational(long n = 0) : num_(n) {}
    Rational(long n, long d) { *this = reduce(n, d); }

    long num() const { return num_; }
    long den() const { return den_; }

    friend bool operator==(Rational, Rational) = default;
    friend std::strong_ordering operator<=>(Rational a, Rational b) {
        return Wide(a.num_) * b.den_ <=> Wide(b.num_) * a.den_;
    }

    Rational operator-() const { return reduce(-Wide(num_), den_); }

    friend Rational operator+(Rational a, Rational b) {
        return reduce(Wide(a.num_) * b.den_ + Wide(b.num_) * a.den_, Wide(a.den_) * b.den_);
    }
    friend Rational operator-(Rational a, Rational b) {
        return reduce(Wide(a.num_) * b.den_ - Wide(b.num_) * a.den_, Wide(a.den_) * b.den_);
    }
    friend Rational operator*(Rational a, Rational b) {
        return reduce(Wide(a.num_) * b.num_, Wide(a.den_) * b.den_);
    }
    friend Rational operator/(Rational a, Rational b) {
        return reduce(Wide(a.num_) * b.den_, Wide(a.den_) * b.num_);
    }

    Rational& operator+=(Rational b) { return *this = *this + b; }
    Rational& operator-=(Rational b) { return *this = *this - b; }
    Rational& operator*=(Rational b) { return *this = *this * b; }
    Rational& operator/=(Rational b) { return *this = *this / b; }

    void dump() const {
#ifdef LOCAL
        std::cerr << num_ << '/' << den_ << '\n';
#endif
    }

   private:
    using Wide = __int128_t;
    long num_, den_ = 1;

    // 分母は最大 2^63-1 なので加減算でも分子の絶対値は 2^127 未満。
    // long の最小値も含め、符号反転と約分を済ませてから long に戻す。
    static Rational reduce(Wide n, Wide d) {
        if (d == 0) throw std::domain_error("Rational: zero denominator");
        if (d < 0) {
            n = -n;
            d = -d;
        }
        Wide a = n < 0 ? -n : n, b = d;
        while (b != 0) {
            Wide r = a % b;
            a = b;
            b = r;
        }
        n /= a;
        d /= a;
        using Limit = std::numeric_limits<long>;
        if (n < Limit::min() || n > Limit::max() || d > Limit::max()) throw std::overflow_error("Rational: out of range");
        Rational result(static_cast<long>(n));
        result.den_ = static_cast<long>(d);
        return result;
    }
};
