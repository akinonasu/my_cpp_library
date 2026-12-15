#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <random>
#include <utility>
#include <vector>
#include "../ext_gcd.hpp"

namespace internal::poly_factor {

using Poly = std::vector<int>;

inline void trim(Poly& a) {
    while (!a.empty() && a.back() == 0) a.pop_back();
}

inline void make_monic(Poly& a, int p) {
    if (a.back() == 1) return;
    long inv = mod_inv(a.back(), p);
    for (int& x : a) x = int(x * inv % p);
}

// 最高次係数が 1 の b による筆算。積和は各項で 2n(p-1)² 以下なので、確定時だけ剰余を取る。
using Wide = std::vector<__int128_t>;

inline std::pair<Poly, Poly> divmod(Wide a, const Poly& b, int p) {
    int n = int(a.size()), d = int(b.size()) - 1;
    Poly q(std::max(n - d, 0)), r(std::min(n, d));
    for (int i = int(q.size()) - 1; i >= 0; --i) {
        q[i] = int(a[i + d] % p);
        if (!q[i]) continue;
        long c = p - q[i];
        for (int j = 0; j < d; ++j) a[i + j] += c * b[j];
    }
    for (int i = 0; i < int(r.size()); ++i) r[i] = int(a[i] % p);
    trim(r);
    return {std::move(q), std::move(r)};
}

inline std::pair<Poly, Poly> divmod(const Poly& a, const Poly& b, int p) {
    return divmod(Wide(a.begin(), a.end()), b, p);
}

inline Poly gcd(Poly a, Poly b, int p) {
    trim(b);
    while (!b.empty()) {
        make_monic(b, p);
        a = divmod(a, b, p).second;
        a.swap(b);
    }
    return a;
}

inline Poly multiply(const Poly& a, const Poly& b, const Poly& f, int p) {
    if (a.empty() || b.empty()) return {};
    Wide c(a.size() + b.size() - 1);
    for (int i = 0; i < int(a.size()); ++i) {
        if (!a[i]) continue;
        for (int j = 0; j < int(b.size()); ++j) c[i + j] += long(a[i]) * b[j];
    }
    return divmod(std::move(c), f, p).second;
}

inline Poly power(Poly a, int e, const Poly& f, int p) {
    Poly b{1};
    while (e) {
        if (e & 1) b = multiply(b, a, f, p);
        e >>= 1;
        if (e) a = multiply(a, a, f, p);
    }
    return b;
}

// 異なる d 次既約因子の積を二分する。各因子を法とした乱数は互いに独立。
inline Poly split(const Poly& f, int d, int p, std::mt19937& rng) {
    std::uniform_int_distribution<int> sample(0, p - 1);
    while (true) {
        Poly r(f.size() - 1);
        for (int& x : r) x = sample(rng);
        trim(r);
        Poly h = r;
        if (p == 2) {
            // トレース r + r² + ... + r^(2^(d-1)) が 0 か 1 かで分ける。
            for (int i = 1; i < d; ++i) {
                h = multiply(h, h, f, p);
                if (h.size() < r.size()) h.resize(r.size());
                for (int j = 0; j < int(r.size()); ++j) h[j] ^= r[j];
                trim(h);
            }
        } else {
            // ノルムを経由して r^((p^d-1)/2) を求め、非零平方数かどうかで分ける。
            for (int i = 1; i < d; ++i) h = multiply(power(std::move(h), p, f, p), r, f, p);
            h = power(std::move(h), (p - 1) / 2, f, p);
            if (h.empty()) continue;
            h[0] = h[0] ? h[0] - 1 : p - 1;
        }
        auto g = gcd(f, std::move(h), p);
        if (1 < g.size() && g.size() < f.size()) return g;
    }
}

} // namespace internal::poly_factor

struct PolynomialFactorization {
    int leading;
    std::vector<std::pair<std::vector<int>, int>> factors;
};

// 素数 p 上の非零多項式を、最高次係数と {モニック既約因子, 重複度} の列に分解する。
// 係数は昇べき順。負数・末尾の 0 も可。各因子は [0,p) の係数列の辞書順に並び、定数なら空列。
// n = |f| として期待時間 O(n³ log p)、追加空間 O(n)。次数 100 程度向け。
inline PolynomialFactorization factorize_polynomial(const std::vector<int>& f, int p) {
    namespace pf = internal::poly_factor;
    assert(p >= 2);
    auto a = f;
    for (int& x : a) {
        x %= p;
        if (x < 0) x += p;
    }
    pf::trim(a);
    assert(!a.empty());
    PolynomialFactorization ans{a.back(), {}};
    pf::make_monic(a, p);
    std::mt19937 rng(std::random_device{}());
    pf::Poly h{0, 1};
    for (int d = 1; 2 * d < int(a.size()); ++d) {
        // x^(p^d) - x は次数が d を割り切る既約因子を各 1 個含む。低次の因子は除去済み。
        h = pf::power(std::move(h), p, a, p);
        auto b = h;
        if (b.size() < 2) b.resize(2);
        b[1] = b[1] ? b[1] - 1 : p - 1;
        auto g = pf::gcd(a, std::move(b), p);
        if (g.size() == 1) continue;

        std::vector<pf::Poly> todo;
        todo.push_back(std::move(g));
        while (!todo.empty()) {
            auto u = std::move(todo.back());
            todo.pop_back();
            if (int(u.size()) > d + 1) {
                auto v = pf::split(u, d, p, rng);
                todo.push_back(pf::divmod(u, v, p).first);
                todo.push_back(std::move(v));
                continue;
            }
            // 微分を用いず直接割るため、重複度が p の倍数でもよい。
            int e = 0;
            while (a.size() >= u.size()) {
                auto [q, r] = pf::divmod(a, u, p);
                if (!r.empty()) break;
                a = std::move(q);
                ++e;
            }
            ans.factors.emplace_back(std::move(u), e);
        }
        h = pf::divmod(h, a, p).second;
    }
    if (a.size() > 1) ans.factors.emplace_back(std::move(a), 1);
    std::sort(ans.factors.begin(), ans.factors.end());
    return ans;
}
