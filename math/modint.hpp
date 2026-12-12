#pragma once
#include <cassert>
#include <concepts>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <format>
#include <iostream>
#include <print>
#include <utility>

namespace internal {

// 内部計算用の拡張GCD (ACL準拠: a*x + b*y = gcd(a, b))
constexpr std::pair<std::int64_t, std::int64_t> inv_gcd(std::int64_t a, std::int64_t b) {
    a %= b;
    if (a < 0) a += b;
    if (a == 0) return {b, 0};
    std::int64_t s = b, t = a;
    std::int64_t m0 = 0, m1 = 1;
    while (t) {
        std::int64_t u = s / t;
        s -= t * u;
        m0 -= m1 * u;
        std::swap(s, t);
        std::swap(m0, m1);
    }
    if (m0 < 0) m0 += b / s;
    return {s, m0};
}

// 高速剰余計算のための Barrett Reduction
struct Barrett {
    std::uint32_t _m;
    std::uint64_t im;

    explicit constexpr Barrett(std::uint32_t m = 1) : _m(m), im(static_cast<std::uint64_t>(-1) / m + 1) {}

    constexpr std::uint32_t umod() const { return _m; }

    constexpr std::uint32_t mul(std::uint32_t a, std::uint32_t b) const {
        std::uint64_t z = static_cast<std::uint64_t>(a) * b;
        std::uint64_t x = static_cast<std::uint64_t>((static_cast<unsigned __int128>(z) * im) >> 64);
        std::uint64_t v = z - x * _m;
        if (v >= _m) v += _m;
        return static_cast<std::uint32_t>(v >= _m ? v - _m : v);
    }
};

}  // namespace internal

// 固定法の剰余演算。1 <= Mod < 2^31。除算・負の累乗では逆元が存在すること。
// 構築・加減乗算は O(1)、逆元・除算は O(log(Mod+1))、累乗は O(log(|n|+2)) と負なら逆元 1 回。
// 追加空間 O(1)。pow(0) は 0 の 0 乗も含めて 1 を法で割った余り。
template <std::uint32_t Mod>
struct StaticModInt {
    static_assert(Mod >= 1, "Modulus must be at least 1");
    static_assert(Mod < (1u << 31), "Modulus must be less than 2^31 to prevent addition overflow");

   private:
    std::uint32_t v_ = 0;

   public:
    static constexpr std::uint32_t mod() { return Mod; }

    constexpr StaticModInt() : v_(0) {}

    template <std::integral T>
    constexpr StaticModInt(T v) {
        std::int64_t x = static_cast<std::int64_t>(v % static_cast<std::int64_t>(Mod));
        if (x < 0) x += Mod;
        v_ = static_cast<std::uint32_t>(x);
    }

    constexpr std::uint32_t val() const { return v_; }

    constexpr StaticModInt& operator++() {
        v_++;
        if (v_ == Mod) v_ = 0;
        return *this;
    }
    constexpr StaticModInt& operator--() {
        if (v_ == 0) v_ = Mod;
        v_--;
        return *this;
    }
    constexpr StaticModInt operator++(int) {
        StaticModInt res = *this;
        ++*this;
        return res;
    }
    constexpr StaticModInt operator--(int) {
        StaticModInt res = *this;
        --*this;
        return res;
    }

    constexpr StaticModInt& operator+=(const StaticModInt& rhs) {
        v_ += rhs.v_;
        if (v_ >= Mod) v_ -= Mod;
        return *this;
    }
    constexpr StaticModInt& operator-=(const StaticModInt& rhs) {
        if (v_ < rhs.v_) v_ += Mod;
        v_ -= rhs.v_;
        return *this;
    }
    constexpr StaticModInt& operator*=(const StaticModInt& rhs) {
        v_ = static_cast<std::uint32_t>(static_cast<std::uint64_t>(v_) * rhs.v_ % Mod);
        return *this;
    }
    constexpr StaticModInt& operator/=(const StaticModInt& rhs) { return *this = *this * rhs.inv(); }

    constexpr StaticModInt operator+() const { return *this; }
    constexpr StaticModInt operator-() const { return StaticModInt() - *this; }

    friend constexpr StaticModInt operator+(StaticModInt lhs, const StaticModInt& rhs) { return lhs += rhs; }
    friend constexpr StaticModInt operator-(StaticModInt lhs, const StaticModInt& rhs) { return lhs -= rhs; }
    friend constexpr StaticModInt operator*(StaticModInt lhs, const StaticModInt& rhs) { return lhs *= rhs; }
    friend constexpr StaticModInt operator/(StaticModInt lhs, const StaticModInt& rhs) { return lhs /= rhs; }

    friend constexpr bool operator==(const StaticModInt& lhs, const StaticModInt& rhs) { return lhs.v_ == rhs.v_; }

    constexpr StaticModInt pow(std::int64_t n) const {
        if (n == 0) return 1;
        StaticModInt res = 1, base = *this;
        std::uint64_t exp = (n < 0) ? -static_cast<std::uint64_t>(n) : static_cast<std::uint64_t>(n);
        if (n < 0) base = base.inv();

        while (exp > 0) {
            if (exp & 1) res *= base;
            base *= base;
            exp >>= 1;
        }
        return res;
    }

    constexpr StaticModInt inv() const {
        auto [g, x] = internal::inv_gcd(v_, Mod);
        assert(g == 1);
        return StaticModInt(x);
    }

    friend std::istream& operator>>(std::istream& is, StaticModInt& m) {
        std::int64_t val;
        if (is >> val) m = StaticModInt(val);
        return is;
    }

    friend std::ostream& operator<<(std::ostream& os, const StaticModInt& m) {
        return os << m.val();
    }
};

// 実行時に法を決める剰余演算。計算量と除算の条件は StaticModInt と同じ。
// set_mod(m) は O(1)。同じ Id で法を共有し、変更前の値は再利用しない。初期値は 998244353。
template <int Id = -1>
struct DynamicModInt {
   private:
    std::uint32_t v_ = 0;
    static inline internal::Barrett bt_{998244353};  // デフォルト値

   public:
    static void set_mod(std::uint32_t m) {
        // 実行時に 2^31 未満であることを保証
        if (m < 1 || m >= (1u << 31)) {
            std::println(stderr, "Modulus must be between 1 and 2^31 - 1");
            std::abort();
        }
        bt_ = internal::Barrett(m);
    }

    static std::uint32_t mod() { return bt_.umod(); }

    constexpr DynamicModInt() : v_(0) {}

    template <std::integral T>
    DynamicModInt(T v) {
        std::int64_t x = static_cast<std::int64_t>(v % static_cast<std::int64_t>(mod()));
        if (x < 0) x += mod();
        v_ = static_cast<std::uint32_t>(x);
    }

    constexpr std::uint32_t val() const { return v_; }

    DynamicModInt& operator++() {
        v_++;
        if (v_ == mod()) v_ = 0;
        return *this;
    }
    DynamicModInt& operator--() {
        if (v_ == 0) v_ = mod();
        v_--;
        return *this;
    }
    DynamicModInt operator++(int) {
        DynamicModInt res = *this;
        ++*this;
        return res;
    }
    DynamicModInt operator--(int) {
        DynamicModInt res = *this;
        --*this;
        return res;
    }

    DynamicModInt& operator+=(const DynamicModInt& rhs) {
        v_ += rhs.v_;
        if (v_ >= mod()) v_ -= mod();
        return *this;
    }
    DynamicModInt& operator-=(const DynamicModInt& rhs) {
        if (v_ < rhs.v_) v_ += mod();
        v_ -= rhs.v_;
        return *this;
    }
    DynamicModInt& operator*=(const DynamicModInt& rhs) {
        v_ = bt_.mul(v_, rhs.v_);
        return *this;
    }
    DynamicModInt& operator/=(const DynamicModInt& rhs) { return *this = *this * rhs.inv(); }

    constexpr DynamicModInt operator+() const { return *this; }
    DynamicModInt operator-() const { return DynamicModInt() - *this; }

    friend DynamicModInt operator+(DynamicModInt lhs, const DynamicModInt& rhs) { return lhs += rhs; }
    friend DynamicModInt operator-(DynamicModInt lhs, const DynamicModInt& rhs) { return lhs -= rhs; }
    friend DynamicModInt operator*(DynamicModInt lhs, const DynamicModInt& rhs) { return lhs *= rhs; }
    friend DynamicModInt operator/(DynamicModInt lhs, const DynamicModInt& rhs) { return lhs /= rhs; }

    friend constexpr bool operator==(const DynamicModInt& lhs, const DynamicModInt& rhs) { return lhs.v_ == rhs.v_; }

    DynamicModInt pow(std::int64_t n) const {
        DynamicModInt res = 1, base = n < 0 ? inv() : *this;
        unsigned long exp = n < 0 ? -static_cast<unsigned long>(n) : static_cast<unsigned long>(n);
        while (exp > 0) {
            if (exp & 1) res *= base;
            base *= base;
            exp >>= 1;
        }
        return res;
    }

    DynamicModInt inv() const {
        auto [g, x] = internal::inv_gcd(v_, mod());
        assert(g == 1);
        return DynamicModInt(x);
    }

    friend std::istream& operator>>(std::istream& is, DynamicModInt& m) {
        std::int64_t val;
        if (is >> val) m = DynamicModInt(val);
        return is;
    }

    friend std::ostream& operator<<(std::ostream& os, const DynamicModInt& m) {
        return os << m.val();
    }
};

// std::print / std::format 対応
template <std::uint32_t Mod>
struct std::formatter<StaticModInt<Mod>> : std::formatter<std::uint32_t> {
    auto format(const StaticModInt<Mod>& m, std::format_context& ctx) const { return std::formatter<std::uint32_t>::format(m.val(), ctx); }
};

template <int Id>
struct std::formatter<DynamicModInt<Id>> : std::formatter<std::uint32_t> {
    auto format(const DynamicModInt<Id>& m, std::format_context& ctx) const { return std::formatter<std::uint32_t>::format(m.val(), ctx); }
};

// 型エイリアス
using mint998244353 = StaticModInt<998244353>;
using mint1000000007 = StaticModInt<1000000007>;
using mint = mint998244353;

using dmint = DynamicModInt<-1>;  // デフォルトの動的modint

/*
    実行時に Mod を設定
    dmint::set_mod(13);

    複数の異なる動的 mod を併用する例
    using dmintA = DynamicModInt<0>;
    using dmintB = DynamicModInt<1>;

    dmintA::set_mod(7);
    dmintB::set_mod(11);

*/
