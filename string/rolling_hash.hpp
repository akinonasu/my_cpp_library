#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <random>
#include <string_view>
#include <vector>

// 静的な文字列のローリングハッシュ。法は 2^61-1、基数は実行ごとに選び、全インスタンスで共有する。
// 比較時は長さも揃えること。ハッシュの衝突による誤判定の可能性がある。
// 構築時間・空間 O(n)、get, concat, size は O(1)、lcp は短い側の残り長を m として O(log(m+1))。
struct RollingHash {
    explicit RollingHash(std::string_view s) : power_(s.size() + 1), hash_(s.size() + 1) {
        static const long base = [] {
            std::random_device rd;
            return std::uniform_int_distribution<long>(257, mod - 2)(rd);
        }();
        power_[0] = 1;
        for (int i = 0; i < int(s.size()); ++i) {
            power_[i + 1] = mul(power_[i], base);
            hash_[i + 1] = reduce(mul(hash_[i], base) + static_cast<unsigned char>(s[i]) + 1);
        }
    }

    int size() const { return int(hash_.size() - 1); }

    // [l, r) のハッシュ。空区間は 0。
    long get(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        return reduce(hash_[r] + mod - mul(hash_[l], power_[r - l]));
    }

    // left の後ろに長さ right_len の right を連結する。両引数は get の戻り値。
    long concat(long left, long right, int right_len) const {
        assert(0 <= right_len && right_len <= size());
        return reduce(mul(left, power_[right_len]) + right);
    }

    // 自分の位置 i と other の位置 j から始まる接尾辞の最長共通接頭辞長。末尾も指定可。
    int lcp(int i, const RollingHash& other, int j) const {
        assert(0 <= i && i <= size() && 0 <= j && j <= other.size());
        int l = 0, r = std::min(size() - i, other.size() - j);
        while (l < r) {
            int m = r - (r - l) / 2;
            if (get(i, i + m) == other.get(j, j + m)) l = m;
            else r = m - 1;
        }
        return l;
    }

    int lcp(int i, int j) const { return lcp(i, *this, j); }

    // 長さ 0 から順に接頭辞のハッシュを表示する。
    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int i = 0; i <= size(); ++i) {
            if (i) std::cerr << ' ';
            std::cerr << hash_[i];
        }
        std::cerr << "]\n";
#endif
    }

private:
    static constexpr long mod = (1L << 61) - 1;
    std::vector<long> power_, hash_;

    static long reduce(long x) { return x >= mod ? x - mod : x; }
    static long mul(long a, long b) {
        __int128_t x = __int128_t(a) * b;
        return reduce(long(x >> 61) + long(x & mod));
    }
};
