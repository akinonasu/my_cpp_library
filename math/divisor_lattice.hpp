#pragma once
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

#include "prime.hpp"

// 正整数 m の約数だけを添字にする。素因数の指数を混合基数で並べ、先頭が 1、末尾が m（昇順とは限らない）。
// 約数の個数を D、異なる素因数の個数を K とする。構築は prime::factorize(m) に加え時間 O(D)、空間 O(D)。
// size・divisors は O(1)、index は O(log(m+1))。各変換は時間 O(1 + DK)、追加空間 O(1)。
// a[i] は divisors()[i] の値。a の長さは D とし、途中の加減算も T に収まること。
struct DivisorLattice {
    explicit DivisorLattice(long m) : factors_(prime::factorize(m)) {
        for (auto [p, e] : factors_) {
            // 直前の指数のブロックを p 倍しながら、指数 1 から e までを順に追加する。
            int count = size() * e;
            for (int i = 0; i < count; ++i) divisors_.push_back(divisors_[i] * p);
        }
    }

    int size() const { return int(divisors_.size()); }
    const std::vector<long>& divisors() const { return divisors_; }

    // x が m の正の約数でなければ -1。
    int index(long x) const {
        if (x <= 0 || divisors_.back() % x != 0) return -1;
        int id = 0, step = 1;
        for (auto [p, e] : factors_) {
            while (x % p == 0) {
                id += step;
                x /= p;
            }
            step *= e + 1;
        }
        return id;
    }

    // 各 d について d の約数の値を合計する。inverse が真ならメビウス変換で戻す。
    template <class T>
    void divisor_zeta_transform(std::vector<T>& a, bool inverse = false) const {
        transform(a, false, inverse);
    }

    // 各 d について m の約数のうち d の倍数の値を合計する。inverse が真なら逆変換。
    template <class T>
    void multiple_zeta_transform(std::vector<T>& a, bool inverse = false) const {
        transform(a, true, inverse);
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int i = 0; i < size(); ++i) {
            if (i > 0) std::cerr << ' ';
            std::cerr << divisors_[i];
        }
        std::cerr << "]\n";
#endif
    }

   private:
    std::vector<std::pair<long, int>> factors_;
    std::vector<long> divisors_{1};

    template <class T>
    void transform(std::vector<T>& a, bool multiples, bool inverse) const {
        assert(a.size() == divisors_.size());
        int step = 1;
        for (auto [p, e] : factors_) {
            // 一つの素因数の指数だけが 1 違う要素は step 離れている。逆変換は逆順に引く。
            int width = step * (e + 1);
            for (int begin = 0; begin < size(); begin += width) {
                for (int j = 0; j < width - step; ++j) {
                    int low = begin + (multiples != inverse ? width - step - 1 - j : j);
                    int high = low + step;
                    if (multiples) std::swap(low, high);
                    if (inverse)
                        a[high] -= a[low];
                    else
                        a[high] += a[low];
                }
            }
            step = width;
        }
    }
};
