#pragma once
#include <algorithm>
#include <compare>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include "big_integer_division.hpp"

// 10 進で入出力できる符号付き多倍長整数。先頭の +、-、0 は可。
// 絶対値は 300 万桁以下。超過・不正な文字列・ゼロ除算はそれぞれ length_error・invalid_argument・domain_error。
// 除算の商は 0 方向に丸め、余りは 0 または被除数と同符号。商と余りが両方必要なら divmod を使う。
// 最大桁数 n に対して比較・加減算 O(n)、乗除算 O(n log(n+1))、追加空間 O(n)。短い乗除算は筆算、長い場合は NTT・Newton 法。
struct BigInt {
    static constexpr int max_digits = internal::BigIntegerDivision<10>::max_limbs * internal::BigIntegerDivision<10>::width;

    BigInt() = default;
    BigInt(const BigInt&) = default;
    BigInt& operator=(const BigInt&) = default;

    BigInt(BigInt&& other) noexcept : digits_(std::move(other.digits_)), negative_(other.negative_) {
        other.digits_.clear();
        other.negative_ = false;
    }

    BigInt& operator=(BigInt&& other) noexcept {
        if (this != &other) {
            digits_ = std::move(other.digits_);
            negative_ = other.negative_;
            other.digits_.clear();
            other.negative_ = false;
        }
        return *this;
    }

    template <class T>
        requires(std::is_integral_v<T>
#if defined(__SIZEOF_INT128__)
                 || std::is_same_v<T, __int128_t> || std::is_same_v<T, __uint128_t>
#endif
        )
    BigInt(T value) {
        if constexpr (std::is_signed_v<T>
#if defined(__SIZEOF_INT128__)
                      || std::is_same_v<T, __int128_t>
#endif
        ) {
            negative_ = value < 0;
        }
#if defined(__SIZEOF_INT128__)
        using U = std::conditional_t<(sizeof(T) > sizeof(unsigned long long)), __uint128_t, unsigned long long>;
#else
        using U = unsigned long long;
#endif
        U magnitude = U(value);
        if (negative_) magnitude = U(0) - magnitude;
        while (magnitude != 0) {
            digits_.push_back(int(magnitude % Magnitude::base));
            magnitude /= Magnitude::base;
        }
    }

    explicit BigInt(std::string_view s) {
        bool negative = !s.empty() && s.front() == '-';
        if (!s.empty() && (negative || s.front() == '+')) s.remove_prefix(1);
        if (s.empty()) throw std::invalid_argument("BigInt: expected decimal digits");
        auto first = s.find_first_not_of('0');
        if (first == std::string_view::npos) return;
        s.remove_prefix(first);
        if (s.size() > max_digits) throw std::length_error("BigInt: too many digits");
        for (char c : s) {
            if (c < '0' || '9' < c) throw std::invalid_argument("BigInt: expected decimal digits");
        }
        digits_ = Magnitude::parse(s);
        negative_ = negative;
    }

    std::string to_string() const {
        std::string s = Magnitude::format(digits_);
        if (negative_) s.insert(s.begin(), '-');
        return s;
    }

    std::pair<BigInt, BigInt> divmod(const BigInt& other) const {
        if (other.digits_.empty()) throw std::domain_error("BigInt: division by zero");
        if (this == &other) return {BigInt(1), BigInt()};
        auto [q, r] = Magnitude::divide(digits_, other.digits_);
        return {BigInt(std::move(q), negative_ != other.negative_), BigInt(std::move(r), negative_)};
    }

    friend std::pair<BigInt, BigInt> divmod(const BigInt& a, const BigInt& b) {
        return a.divmod(b);
    }

    bool operator==(const BigInt&) const = default;

    std::strong_ordering operator<=>(const BigInt& other) const {
        if (negative_ != other.negative_) return other.negative_ <=> negative_;
        auto order = digits_.size() <=> other.digits_.size();
        if (order == 0) order = std::lexicographical_compare_three_way(digits_.rbegin(), digits_.rend(), other.digits_.rbegin(), other.digits_.rend());
        return negative_ ? 0 <=> order : order;
    }

    friend BigInt operator+(BigInt value) { return value; }

    friend BigInt operator-(BigInt value) {
        if (!value.digits_.empty()) value.negative_ = !value.negative_;
        return value;
    }

    BigInt& operator+=(const BigInt& other) { return add_or_subtract(other, false); }
    BigInt& operator-=(const BigInt& other) { return add_or_subtract(other, true); }
    BigInt& operator*=(const BigInt& other) { return *this = *this * other; }
    BigInt& operator/=(const BigInt& other) { return *this = divmod(other).first; }
    BigInt& operator%=(const BigInt& other) { return *this = divmod(other).second; }

    friend BigInt operator+(BigInt a, const BigInt& b) {
        a += b;
        return a;
    }
    friend BigInt operator-(BigInt a, const BigInt& b) {
        a -= b;
        return a;
    }

    friend BigInt operator*(const BigInt& a, const BigInt& b) {
        if (a.digits_.empty() || b.digits_.empty()) return {};
        check_size(a.digits_.size() + b.digits_.size() - 1);
        Digits product = Magnitude::multiply(a.digits_, b.digits_);
        check_size(product.size());
        return BigInt(std::move(product), a.negative_ != b.negative_);
    }

    friend BigInt operator/(const BigInt& a, const BigInt& b) { return a.divmod(b).first; }
    friend BigInt operator%(const BigInt& a, const BigInt& b) { return a.divmod(b).second; }

    friend std::ostream& operator<<(std::ostream& os, const BigInt& value) {
        return os << value.to_string();
    }

    friend std::istream& operator>>(std::istream& is, BigInt& value) {
        std::string s;
        if (is >> s) {
            try {
                value = BigInt(s);
            } catch (const std::invalid_argument&) {
                is.setstate(std::ios::failbit);
            } catch (const std::length_error&) {
                is.setstate(std::ios::failbit);
            }
        }
        return is;
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << *this << '\n';
#endif
    }

private:
    using Magnitude = internal::BigIntegerDivision<10>;
    using Digits = Magnitude::Digits;
    Digits digits_;
    bool negative_ = false;

    BigInt(Digits digits, bool negative) : digits_(std::move(digits)), negative_(negative && !digits_.empty()) {}

    static void check_size(Digits::size_type n) {
        if (n > Magnitude::max_limbs) throw std::length_error("BigInt: too many digits");
    }

    BigInt& add_or_subtract(const BigInt& other, bool subtract) {
        if (other.digits_.empty()) return *this;
        bool negative = other.negative_ != subtract;
        if (digits_.empty()) {
            digits_ = other.digits_;
            negative_ = negative;
        } else if (negative_ == negative) {
            if (std::max(digits_.size(), other.digits_.size()) == Magnitude::max_limbs) {
                // 桁あふれ時に元の値を残す。
                Digits sum = digits_;
                Magnitude::add(sum, other.digits_);
                check_size(sum.size());
                digits_ = std::move(sum);
            } else {
                Magnitude::add(digits_, other.digits_);
            }
        } else if (Magnitude::less(digits_, other.digits_)) {
            Digits diff = other.digits_;
            Magnitude::subtract(diff, digits_);
            digits_ = std::move(diff);
            negative_ = negative;
        } else {
            Magnitude::subtract(digits_, other.digits_);
            if (digits_.empty()) negative_ = false;
        }
        return *this;
    }
};
