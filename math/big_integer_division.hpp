#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
#include "convolution/convolution_mod.hpp"

namespace internal {
// 下位から順に 10 進 6 桁または 16 進 5 桁を 1 要素に詰める。0 は空配列。
template <int radix>
struct BigIntegerDivision {
    static_assert(radix == 10 || radix == 16);
    static constexpr int width = radix == 10 ? 6 : 5;
    static constexpr int base = radix == 10 ? 1'000'000 : 1 << 20;
    static constexpr int max_limbs = 500'000;
    static constexpr int school_limit = 256;
    static constexpr int school_multiply_limit = 128;
    using Digits = std::vector<int>;

    static void trim(Digits& a) {
        while (!a.empty() && a.back() == 0) a.pop_back();
    }

    static Digits parse(std::string_view s) {
        assert(!s.empty() && s.size() <= max_limbs * width);
        Digits a;
        a.reserve((s.size() + width - 1) / width);
        for (int i = int(s.size()); i > 0; i -= width) {
            int x = 0;
            for (int j = std::max(0, i - width); j < i; ++j)
                x = x * radix + (s[j] <= '9' ? s[j] - '0' : s[j] - 'A' + 10);
            a.push_back(x);
        }
        trim(a);
        return a;
    }

    static std::string format(const Digits& a) {
        if (a.empty()) return "0";
        std::string s;
        s.reserve(a.size() * width);
        for (int x : a) {
            for (int i = 0; i < width; ++i) {
                s.push_back("0123456789ABCDEF"[x % radix]);
                x /= radix;
            }
        }
        while (s.back() == '0') s.pop_back();
        std::reverse(s.begin(), s.end());
        return s;
    }

    static bool less(const Digits& a, const Digits& b) {
        if (a.size() != b.size()) return a.size() < b.size();
        return std::lexicographical_compare(a.rbegin(), a.rend(), b.rbegin(), b.rend());
    }

    static void add(Digits& a, const Digits& b) {
        int carry = 0, m = int(b.size());
        for (int i = 0; i < m || carry; ++i) {
            if (i == int(a.size())) a.push_back(0);
            a[i] += carry + (i < m ? b[i] : 0);
            carry = a[i] >= base;
            if (carry) a[i] -= base;
        }
    }

    static void subtract(Digits& a, const Digits& b) {
        int borrow = 0;
        for (int i = 0; i < int(b.size()) || borrow; ++i) {
            a[i] -= borrow + (i < int(b.size()) ? b[i] : 0);
            borrow = a[i] < 0;
            if (borrow) a[i] += base;
        }
        trim(a);
    }

    static void multiply_small(Digits& a, int b) {
        long carry = 0;
        for (int& x : a) {
            carry += long(x) * b;
            x = int(carry % base);
            carry /= base;
        }
        if (carry) a.push_back(int(carry));
    }

    static int divide_small(Digits& a, int b) {
        long rem = 0;
        for (int i = int(a.size()) - 1; i >= 0; --i) {
            rem = rem * base + a[i];
            a[i] = int(rem / b);
            rem %= b;
        }
        trim(a);
        return int(rem);
    }

    static Digits school_multiply(const Digits& a, const Digits& b) {
        Digits c(a.size() + b.size());
        for (int i = 0; i < int(a.size()); ++i) {
            if (a[i] == 0) continue;
            long carry = 0;
            for (int j = 0; j < int(b.size()); ++j) {
                carry += c[i + j] + long(a[i]) * b[j];
                c[i + j] = int(carry % base);
                carry /= base;
            }
            c[i + int(b.size())] = int(carry);
        }
        trim(c);
        return c;
    }

    static Digits multiply_ntt(const Digits& a, const Digits& b) {
        constexpr int p = 754974721, q = 998244353;
        int n = int(a.size() + b.size()) - 1;
        // 2 法とも長さ 2^23 まで。係数の上界が 2 法の積を下回るので正確に復元できる。
        assert(n <= (1 << 23) && long(std::min(a.size(), b.size())) * (base - 1) * (base - 1) < long(p) * q);
        int size = int(std::bit_ceil(unsigned(n)));
        auto product = [&]<int mod, int root>() {
            Digits x(size);
            std::copy(a.begin(), a.end(), x.begin());
            convolution_mod_ntt<mod, root>(x, false);
            if (&a == &b) {
                for (int& v : x) v = int(long(v) * v % mod);
            } else {
                Digits y(size);
                std::copy(b.begin(), b.end(), y.begin());
                convolution_mod_ntt<mod, root>(y, false);
                for (int i = 0; i < size; ++i) x[i] = int(long(x[i]) * y[i] % mod);
            }
            convolution_mod_ntt<mod, root>(x, true);
            return x;
        };
        constexpr long inv = convolution_mod_power<q>(p, q - 2);
        auto x = product.template operator()<p, 11>();
        auto y = product.template operator()<q, 3>();
        long carry = 0;
        for (int i = 0; i < n; ++i) {
            long t = (y[i] + q - x[i]) * inv % q;
            carry += x[i] + p * t;
            x[i] = int(carry % base);
            carry /= base;
        }
        x.resize(n);
        if (carry) x.push_back(int(carry));
        return x;
    }

    static Digits multiply(const Digits& a, const Digits& b) {
        if (a.empty() || b.empty()) return {};
        if (a.size() > b.size()) return multiply(b, a);
        if (a.size() == 1) {
            Digits c = b;
            if (a[0] != 1) multiply_small(c, a[0]);
            return c;
        }
        // 短い側が小さい積は、長い側を NTT に載せるより筆算が軽い。
        if (a.size() <= school_multiply_limit || (a.size() <= 2 * school_multiply_limit && 8 * a.size() <= b.size())) {
            return school_multiply(a, b);
        }
        return multiply_ntt(a, b);
    }

    // 筆算。上位 2 桁から見積もった商が大きいときだけ引き過ぎた分を戻す。
    static Digits school_divide(Digits& a, const Digits& b) {
        int m = int(b.size());
        Digits q(a.size() - b.size() + 1);
        a.push_back(0);
        for (int i = int(q.size()) - 1; i >= 0; --i) {
            long lead = long(a[i + m]) * base + a[i + m - 1];
            q[i] = std::min(base - 1, int(lead / b.back()));
            long borrow = 0;
            for (int j = 0; j < m; ++j) {
                long v = long(q[i]) * b[j] + borrow + base - 1 - a[i + j];
                a[i + j] = base - 1 - int(v % base);
                borrow = v / base;
            }
            a[i + m] -= int(borrow);
            while (a[i + m] < 0) {
                --q[i];
                int carry = 0;
                for (int j = 0; j < m; ++j) {
                    a[i + j] += b[j] + carry;
                    carry = a[i + j] >= base;
                    if (carry) a[i + j] -= base;
                }
                a[i + m] += carry;
            }
        }
        trim(a);
        trim(q);
        return q;
    }

    // D = base、β = b / D^m とし、D^k / β を誤差 2 未満で下から近似する。
    static Digits reciprocal(const Digits& b, int k) {
        // β の上位 k+1 桁を切り上げた上界は、精度を上げるたびに単調に減少する。
        Digits upper(b.end() - k - 1, b.end());
        add(upper, {1});
        if (k <= 200) {
            Digits power(2 * k + 2);
            power.back() = 1;
            return school_divide(power, upper);
        }
        // Newton 法で x ← x + x(1-βx)。h 桁から 2h-1 桁まで精度を上げられる。
        // 旧誤差の 2 乗、β の切り上げ、補正項の下位 h 桁の省略による誤差は
        // D^k 倍してもそれぞれ 4/D, 4/D, 2/D 以下。最後の床関数も合わせて 2 未満。
        int h = k / 2 + 1;
        Digits x = reciprocal(b, h);
        Digits error(h + k + 2);
        error.back() = 1;
        subtract(error, multiply(x, upper));
        error.erase(error.begin(), error.begin() + std::min(h, int(error.size())));
        Digits delta = multiply(x, error);
        delta.erase(delta.begin(), delta.begin() + std::min(h + 1, int(delta.size())));
        x.insert(x.begin(), k - h, 0);
        add(x, delta);
        return x;
    }

    // r < b D^block。被除数の下位と逆数の切り捨てで失う商は各 2/D 未満。
    // いずれも過小評価なので、積を引いたあとに 1 回補正すればよい。
    static Digits divide_block(Digits& r, const Digits& b, const Digits& inv, int block) {
        if (less(r, b)) return {};
        int m = int(b.size());
        if (int(r.size()) - m < school_limit) return school_divide(r, b);
        // floor(r / D^(m-1)) を使えば積の長さは約 2 ブロックで済む。
        Digits high(r.begin() + (m - 1), r.end());
        Digits part = multiply(high, inv);
        part.erase(part.begin(), part.begin() + block + 2);
        subtract(r, multiply(b, part));
        if (!less(r, b)) {
            subtract(r, b);
            add(part, {1});
        }
        return part;
    }

    static std::pair<Digits, Digits> divide(Digits a, const Digits& divisor) {
        assert(!divisor.empty());
        if (less(a, divisor)) return {{}, std::move(a)};
        if (divisor.size() == 1) {
            int rem = divide_small(a, divisor[0]);
            return {std::move(a), rem ? Digits{rem} : Digits{}};
        }
        // 除数の最上位桁が D/2 以上となるように両方を同じ定数倍する。
        Digits b = divisor;
        int scale = base / (b.back() + 1);
        if (scale > 1) {
            multiply_small(a, scale);
            multiply_small(b, scale);
        }
        int m = int(b.size()), len = int(a.size()) - m + 1;
        Digits q, r;
        if (std::min(m, len) <= school_limit) {
            q = school_divide(a, b);
            r = std::move(a);
        } else {
            // 長い被除数はブロックごとに処理して同じ逆数を使い回す。
            int block = std::min(m - 2, len);
            Digits inv = reciprocal(b, block + 1);
            q.resize(len);
            r.assign(a.begin() + len, a.end());
            for (int i = len; i > 0;) {
                int j = std::max(0, i - block);
                r.insert(r.begin(), a.begin() + j, a.begin() + i);
                trim(r);
                Digits part = divide_block(r, b, inv, block);
                std::copy(part.begin(), part.end(), q.begin() + j);
                i = j;
            }
            trim(q);
        }
        if (scale > 1) divide_small(r, scale);
        return {std::move(q), std::move(r)};
    }
};
} // namespace internal

// 非負整数 a を正整数 b で割った商と余りを文字列で返す。10 進または 16 進（A～F）、先頭の 0 は可。
// 各入力は 1 文字以上、10 進なら 300 万桁以下、16 進なら 250 万桁以下。
// 長い方の桁数を n として時間 O(n log(n+1))、追加空間 O(n)。
template <int radix = 10>
std::pair<std::string, std::string> big_integer_divmod(std::string_view a, std::string_view b) {
    using Div = internal::BigIntegerDivision<radix>;
    auto [q, r] = Div::divide(Div::parse(a), Div::parse(b));
    return {Div::format(q), Div::format(r)};
}
