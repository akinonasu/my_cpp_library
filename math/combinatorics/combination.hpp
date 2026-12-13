#pragma once
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "../modular/modint.hpp"

// 素数 MOD の階乗・逆階乗を使う組合せ。動的 MOD は構築前に設定し、使用中は固定する。
// 階乗表の最大添字は MOD 未満。構築 O(initial_size + log MOD)、空間 O(initial_size)。
// 表内の階乗・順列・組合せは O(1)。表の長さ m への拡張は O(m + log MOD) 時間・O(m) 空間。
template <class Mint>
struct Combination {
   private:
    std::vector<Mint> fact_{1};
    std::vector<Mint> inv_fact_{1};
    std::vector<Mint> montmort_cache_{1, 0};

    void extend(std::size_t n) {
        std::size_t old_size = fact_.size();
        if (n < old_size) return;
        std::size_t size = std::max(n + 1, old_size * 2);
        if constexpr (requires { Mint::mod(); }) {
            assert(n < std::size_t(Mint::mod()));
            size = std::min(size, std::size_t(Mint::mod()));
        }
        fact_.reserve(size);
        inv_fact_.resize(size);
        fact_.resize(size);
        for (std::size_t i = old_size; i < size; ++i)
            fact_[i] = fact_[i - 1] * i;
        inv_fact_.back() = fact_.back().inv();
        for (std::size_t i = size - 1; i > old_size; --i)
            inv_fact_[i - 1] = inv_fact_[i] * i;
    }

   public:
    explicit Combination(std::size_t initial_size = 2) { extend(std::max<std::size_t>(2, initial_size) - 1); }

    // 階乗: n!
    Mint fact(std::int64_t n) {
        if (n < 0) return 0;
        extend(n);
        return fact_[n];
    }

    // 階乗の逆元: 1 / n!
    Mint inv_fact(std::int64_t n) {
        if (n < 0) return 0;
        extend(n);
        return inv_fact_[n];
    }

    // 単体の逆元: 1 / n (O(1))
    Mint inv(std::int64_t n) {
        assert(n > 0);
        extend(n);
        return inv_fact_[n] * fact_[n - 1];
    }

    // 順列: nPr
    Mint P(std::int64_t n, std::int64_t r) {
        if (r < 0 || n < r) return 0;
        extend(n);
        return fact_[n] * inv_fact_[n - r];
    }

    // 組合せ: nCr
    Mint C(std::int64_t n, std::int64_t r) {
        if (r < 0 || n < r) return 0;
        extend(n);
        return fact_[n] * inv_fact_[r] * inv_fact_[n - r];
    }

    // 重複組合せ: nHr = (n + r - 1) C r
    Mint H(std::int64_t n, std::int64_t r) {
        if (n < 0 || r < 0) return 0;
        if (r == 0) return 1;
        if (n == 0) return 0;
        if constexpr (requires { Mint::mod(); }) assert(__int128_t(n) + r - 1 < Mint::mod());
        return C(n - 1 + r, r);
    }

    // カタラン数: C_n = (2n)! / ( (n+1)! * n! )
    Mint catalan(std::int64_t n) {
        if (n < 0) return 0;
        if constexpr (requires { Mint::mod(); }) assert(__int128_t(2) * n < Mint::mod());
        return C(2 * n, n) - C(2 * n, n - 1);
    }

    // 攪乱順列 (モンモール数): 完全順列の総数
    // D(n) = (n - 1) * (D(n - 1) + D(n - 2))。n までの拡張は累計 O(n) 時間・空間。
    Mint montmort(std::int64_t n) {
        if (n < 0) return 0;
        for (long i = long(montmort_cache_.size()); i <= n; ++i) {
            montmort_cache_.push_back(Mint(i - 1) * (montmort_cache_[i - 1] + montmort_cache_[i - 2]));
        }
        return montmort_cache_[n];
    }

    // 第2種スターリング数: S(n, k)
    // n 個の区別できる要素を k 個の空でないグループに分割する方法の数 (O(k log n))
    Mint stirling2(std::int64_t n, std::int64_t k) {
        if (n < 0 || k < 0 || n < k) return 0;
        if (n == 0 && k == 0) return 1;

        Mint res = 0;
        for (std::int64_t j = 0; j <= k; ++j) {
            Mint term = C(k, j) * Mint(j).pow(n);
            if ((k - j) & 1) {
                res -= term;
            } else {
                res += term;
            }
        }
        return res * inv_fact(k);
    }

    // n が大きくても t = min(k, n-k) が小さく MOD 未満なら、表を t まで用意して O(t)。
    Mint C_large(std::int64_t n, std::int64_t k) {
        if (k < 0 || n < k) return 0;
        k = std::min(k, n - k);
        extend(k);
        Mint num = 1;
        for (std::int64_t i = 0; i < k; ++i) {
            num *= (n - i);
        }
        return num * inv_fact_[k];
    }

    // 小さい素数 p = MOD 用の Lucas の定理。n, k は p 以上でもよい。
    // 階乗表を最大 p-1 まで拡張後、1 回 O(1 + log_p(n+1))。
    Mint C_lucas(long n, long k) {
        if (k < 0 || k > n) return 0;
        long p = Mint::mod();
        assert(p >= 2);
        Mint ans = 1;
        while (k > 0) {
            if (k % p > n % p) return 0;
            ans *= C(n % p, k % p);
            n /= p;
            k /= p;
        }
        return ans;
    }

    // 各種類の個数が counts のときの並べ方。個数は非負、合計は MOD 未満。
    // 空なら 1。階乗表を合計まで拡張後、時間 O(種類数)、追加空間 O(1)。
    Mint multinomial(const std::vector<int>& counts) {
        Mint ans = 1;
        long total = 0;
        for (int c : counts) {
            assert(c >= 0);
            total += c;
            ans *= inv_fact(c);
        }
        return fact(total) * ans;
    }

    void dump() const {
#ifdef LOCAL
        auto print_row = [](const char* name, const std::vector<Mint>& row) {
            std::cerr << name << " [";
            for (int i = 0; i < int(row.size()); ++i) {
                if (i > 0) std::cerr << ' ';
                std::cerr << row[i].val();
            }
            std::cerr << "]\n";
        };
        print_row("fact", fact_);
        print_row("inv_fact", inv_fact_);
        print_row("montmort", montmort_cache_);
#endif
    }
};

// パスカルの三角形で 0 行目から max_n 行目までの組合せを前計算する。
// 加算だけを使うので合成数 MOD や MOD = 1 でも使える。動的 MOD は構築前に設定し、使用中は固定する。
// max_n >= 0。構築時間・空間 O((max_n + 1)^2)、C(n, r) は O(1)。r < 0 または n < r なら 0。
template <class Mint>
struct PascalCombination {
    explicit PascalCombination(int max_n) {
        assert(max_n >= 0);
        rows_.reserve(long(max_n) + 1);
        for (int n = 0; n <= max_n; ++n) {
            auto& row = rows_.emplace_back(n + 1, Mint(1));
            for (int r = 1; r < n; ++r)
                row[r] = rows_[n - 1][r - 1] + rows_[n - 1][r];
        }
    }

    Mint C(int n, int r) const {
        if (r < 0 || n < r) return 0;
        assert(n < int(rows_.size()));
        return rows_[n][r];
    }

    Mint H(std::int64_t n, std::int64_t r) const {
        if (n < 0 || r < 0) return 0;
        if (r == 0) return 1;
        if (n == 0) return 0;
        assert(__int128_t(n) + r - 1 < int(rows_.size()));
        return C(int(n + r - 1), int(r));
    }

    void dump() const {
#ifdef LOCAL
        for (const auto& row : rows_) {
            std::cerr << '[';
            for (int r = 0; r < int(row.size()); ++r) {
                if (r > 0) std::cerr << ' ';
                std::cerr << row[r].val();
            }
            std::cerr << "]\n";
        }
#endif
    }

   private:
    std::vector<std::vector<Mint>> rows_;
};
