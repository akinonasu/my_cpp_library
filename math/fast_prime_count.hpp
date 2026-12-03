#pragma once

#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <vector>

namespace internal::pi_detail {

inline constexpr int kRem[8] = {1, 7, 11, 13, 17, 19, 23, 29};
inline constexpr int kDeltaM[8] = {6, 4, 2, 4, 2, 4, 6, 2};

consteval std::array<int, 30> make_rem_to_idx() {
    std::array<int, 30> res{};
    res.fill(-1);
    for (int i = 0; i < 8; ++i)
        res[kRem[i]] = i;
    return res;
}

consteval std::array<int, 30> make_skip_to_coprime() {
    auto to_idx = make_rem_to_idx();
    std::array<int, 30> res{};
    for (int r = 0; r < 30; ++r) {
        int d = 0;
        while (to_idx[r + d] == -1)
            ++d;
        res[r] = d;
    }
    return res;
}

consteval std::array<std::array<std::uint8_t, 8>, 8> make_bit_mask() {
    auto to_idx = make_rem_to_idx();
    std::array<std::array<std::uint8_t, 8>, 8> res{};
    for (int p_idx = 0; p_idx < 8; ++p_idx) {
        for (int k = 0; k < 8; ++k) {
            int r_v = (kRem[p_idx] * kRem[k]) % 30;
            res[p_idx][k] = static_cast<std::uint8_t>(1U << to_idx[r_v]);
        }
    }
    return res;
}

consteval std::array<std::array<int, 8>, 8> make_carry() {
    std::array<std::array<int, 8>, 8> res{};
    for (int p_idx = 0; p_idx < 8; ++p_idx) {
        for (int k = 0; k < 8; ++k) {
            int r_p = kRem[p_idx];
            int r_v = (r_p * kRem[k]) % 30;
            res[p_idx][k] = (r_v + r_p * kDeltaM[k]) / 30;
        }
    }
    return res;
}

consteval std::array<int, 64> make_rem240() {
    std::array<int, 64> res{};
    for (int bit = 0; bit < 64; ++bit) {
        res[bit] = (bit >> 3) * 30 + kRem[bit & 7];
    }
    return res;
}

consteval std::array<std::uint64_t, 240> make_mask_le240() {
    auto r240 = make_rem240();
    std::array<std::uint64_t, 240> res{};
    for (int r = 0; r < 240; ++r) {
        std::uint64_t m = 0;
        for (int bit = 0; bit < 64; ++bit) {
            if (r240[bit] <= r) m |= (1ULL << bit);
        }
        res[r] = m;
    }
    return res;
}

consteval std::array<std::uint8_t, 2002> make_pre_sieve() {
    std::array<std::uint8_t, 2002> res{};
    for (int b = 0; b < 1001; ++b) {
        std::uint8_t mask = 0;
        for (int k = 0; k < 8; ++k) {
            int x = b * 30 + kRem[k];
            if (x % 7 == 0 || x % 11 == 0 || x % 13 == 0) {
                mask |= static_cast<std::uint8_t>(1U << k);
            }
        }
        res[b] = mask;
        res[b + 1001] = mask;
    }
    return res;
}

// phi(n, 6) 用テーブル (周期 M_6 = 2*3*5*7*11*13 = 30030, phi(30030) = 5760)
consteval std::array<std::uint16_t, 30030> make_phi6_table() {
    std::array<std::uint16_t, 30030> res{};
    std::uint16_t cnt = 0;
    for (int i = 1; i < 30030; ++i) {
        if (i % 2 != 0 && i % 3 != 0 && i % 5 != 0 && i % 7 != 0 && i % 11 != 0 && i % 13 != 0) {
            ++cnt;
        }
        res[i] = cnt;
    }
    return res;
}

inline constexpr auto kRemToIdx = make_rem_to_idx();
inline constexpr auto kSkipToCoprime = make_skip_to_coprime();
inline constexpr auto kBitMask = make_bit_mask();
inline constexpr auto kCarry = make_carry();
inline constexpr auto kRem240 = make_rem240();
inline constexpr auto kMaskLe240 = make_mask_le240();
inline constexpr auto kPreSieve = make_pre_sieve();
inline constexpr auto kPhi6Table = make_phi6_table();

inline constexpr long kSegBytes = 32032;  // 32 * 1001 bytes

inline long phi6(long n) {
    return (n / 30030) * 5760 + kPhi6Table[n % 30030];
}

inline long isqrt(long n) {
    if (n <= 0) return 0;
    long x = static_cast<long>(std::sqrt(static_cast<long double>(n)));
    while (static_cast<__int128_t>(x + 1) * (x + 1) <= n)
        ++x;
    while (static_cast<__int128_t>(x) * x > n)
        --x;
    return x;
}

inline long icbrt(long n) {
    if (n <= 0) return 0;
    long x = static_cast<long>(std::cbrt(static_cast<long double>(n)));
    while (static_cast<__int128_t>(x + 1) * (x + 1) * (x + 1) <= n)
        ++x;
    while (static_cast<__int128_t>(x) * x * x > n)
        --x;
    return x;
}

inline void fill_presieve(std::uint8_t* buf, long seg_len, int pre_off) {
    long filled = std::min(1001L, seg_len);
    std::memcpy(buf, kPreSieve.data() + pre_off, static_cast<std::size_t>(filled));
    while (filled < seg_len) {
        long chunk = std::min(filled, seg_len - filled);
        std::memcpy(buf + filled, buf, static_cast<std::size_t>(chunk));
        filled += chunk;
    }
}

struct SievePrime {
    long next_byte;
    long q_p;
    std::uint8_t p_idx;
    std::uint8_t k;
};

template <int PIdx>
long mark_wheel_8way_impl(std::uint8_t* buf, long idx, long seg_len, long p, long q_p) {
    const long off1 = q_p * kDeltaM[0] + kCarry[PIdx][0];
    const long off2 = off1 + q_p * kDeltaM[1] + kCarry[PIdx][1];
    const long off3 = off2 + q_p * kDeltaM[2] + kCarry[PIdx][2];
    const long off4 = off3 + q_p * kDeltaM[3] + kCarry[PIdx][3];
    const long off5 = off4 + q_p * kDeltaM[4] + kCarry[PIdx][4];
    const long off6 = off5 + q_p * kDeltaM[5] + kCarry[PIdx][5];
    const long off7 = off6 + q_p * kDeltaM[6] + kCarry[PIdx][6];

    constexpr std::uint8_t m0 = kBitMask[PIdx][0];
    constexpr std::uint8_t m1 = kBitMask[PIdx][1];
    constexpr std::uint8_t m2 = kBitMask[PIdx][2];
    constexpr std::uint8_t m3 = kBitMask[PIdx][3];
    constexpr std::uint8_t m4 = kBitMask[PIdx][4];
    constexpr std::uint8_t m5 = kBitMask[PIdx][5];
    constexpr std::uint8_t m6 = kBitMask[PIdx][6];
    constexpr std::uint8_t m7 = kBitMask[PIdx][7];

    std::uint8_t* ptr = buf + idx;
    std::uint8_t* end_ptr = buf + seg_len - p;
    while (ptr <= end_ptr) {
        std::uint8_t v0 = ptr[0] | m0;
        std::uint8_t v1 = ptr[off1] | m1;
        std::uint8_t v2 = ptr[off2] | m2;
        std::uint8_t v3 = ptr[off3] | m3;
        ptr[0] = v0;
        ptr[off1] = v1;
        ptr[off2] = v2;
        ptr[off3] = v3;
        std::uint8_t v4 = ptr[off4] | m4;
        std::uint8_t v5 = ptr[off5] | m5;
        std::uint8_t v6 = ptr[off6] | m6;
        std::uint8_t v7 = ptr[off7] | m7;
        ptr[off4] = v4;
        ptr[off5] = v5;
        ptr[off6] = v6;
        ptr[off7] = v7;
        ptr += p;
    }
    return ptr - buf;
}

inline long mark_wheel_8way(std::uint8_t* buf, long idx, long seg_len, long p, long q_p, int p_idx) {
    switch (p_idx) {
        case 0:
            return mark_wheel_8way_impl<0>(buf, idx, seg_len, p, q_p);
        case 1:
            return mark_wheel_8way_impl<1>(buf, idx, seg_len, p, q_p);
        case 2:
            return mark_wheel_8way_impl<2>(buf, idx, seg_len, p, q_p);
        case 3:
            return mark_wheel_8way_impl<3>(buf, idx, seg_len, p, q_p);
        case 4:
            return mark_wheel_8way_impl<4>(buf, idx, seg_len, p, q_p);
        case 5:
            return mark_wheel_8way_impl<5>(buf, idx, seg_len, p, q_p);
        case 6:
            return mark_wheel_8way_impl<6>(buf, idx, seg_len, p, q_p);
        default:
            return mark_wheel_8way_impl<7>(buf, idx, seg_len, p, q_p);
    }
}

inline void mark_segment_primes(std::uint8_t* buf, long seg_len, long cur_byte, std::vector<SievePrime>& sps) {
    for (auto& sp : sps) {
        long idx = sp.next_byte - cur_byte;
        if (idx >= seg_len) continue;
        const long q_p = sp.q_p;
        const int p_idx = sp.p_idx;
        const long p = q_p * 30 + kRem[p_idx];
        int k = sp.k;
        if (p < kSegBytes / 2) {
            while (k != 0 && idx < seg_len) {
                buf[idx] |= kBitMask[p_idx][k];
                idx += q_p * kDeltaM[k] + kCarry[p_idx][k];
                k = (k + 1) & 7;
            }
            if (idx + p <= seg_len) {
                idx = mark_wheel_8way(buf, idx, seg_len, p, q_p, p_idx);
            }
        }
        while (idx < seg_len) {
            buf[idx] |= kBitMask[p_idx][k];
            idx += q_p * kDeltaM[k] + kCarry[p_idx][k];
            k = (k + 1) & 7;
        }
        sp.next_byte = cur_byte + idx;
        sp.k = static_cast<std::uint8_t>(k);
    }
}

inline std::vector<SievePrime> init_sieve_primes(const std::vector<int>& base_primes, long a, long l_seg_start, long byte_end, long max_p) {
    std::vector<SievePrime> sps;
    long p_sq_lt_l_limit = (l_seg_start > 0) ? isqrt(l_seg_start - 1) : -1;
    for (long i = 7; i <= a; ++i) {
        long p = base_primes[i];
        if (p > max_p) break;
        int r_p = static_cast<int>(p % 30);
        int p_idx = kRemToIdx[r_p];
        long q_p = p / 30;
        long next_b;
        int k;
        if (p <= p_sq_lt_l_limit) {
            long m = (l_seg_start - 1) / p + 1;
            m += kSkipToCoprime[m % 30];
            int r_m = static_cast<int>(m % 30);
            k = kRemToIdx[r_m];
            long q_m = m / 30;
            next_b = 30 * q_p * q_m + q_p * r_m + q_m * r_p + (r_p * r_m) / 30;
        } else {
            next_b = (p * p) / 30;
            k = p_idx;
        }
        if (next_b < byte_end) {
            sps.push_back({next_b, q_p, static_cast<std::uint8_t>(p_idx), static_cast<std::uint8_t>(k)});
        }
    }
    return sps;
}

// 事前計算済みの base_primes (1-indexed, max >= sqrt(r-1)) を用いて [l, r) の素数を列挙
inline void enumerate_with_base(long l, long r, const std::vector<int>& base_primes, long a, std::vector<long>& out) {
    out.clear();
    if (l >= r) return;
    for (long p : {2L, 3L, 5L, 7L, 11L, 13L}) {
        if (l <= p && p < r) out.push_back(p);
    }
    if (r <= 17) return;

    const long byte_begin = l / 30;
    const long byte_end = (r - 1) / 30 + 1;
    const long total_bytes = byte_end - byte_begin;
    const long total_segs = (total_bytes + kSegBytes - 1) / kSegBytes;
    auto sps = init_sieve_primes(base_primes, a, byte_begin * 30, byte_end, isqrt(r - 1));

    alignas(64) std::uint8_t buf[kSegBytes + 8];
    const int pre_off = static_cast<int>(byte_begin % 1001);

    for (long seg_idx = 0; seg_idx < total_segs; ++seg_idx) {
        const long cur_byte = byte_begin + seg_idx * kSegBytes;
        const long cur_end = std::min(cur_byte + kSegBytes, byte_end);
        const long seg_len = cur_end - cur_byte;

        fill_presieve(buf, seg_len, pre_off);
        mark_segment_primes(buf, seg_len, cur_byte, sps);

        if (seg_idx == 0) {
            int rem_l = static_cast<int>(l % 30);
            std::uint8_t mask_l = 0;
            for (int k = 0; k < 8; ++k) {
                if (kRem[k] < rem_l) mask_l |= static_cast<std::uint8_t>(1U << k);
            }
            if (byte_begin == 0) mask_l |= 1U;
            buf[0] |= mask_l;
        }
        if (seg_idx == total_segs - 1) {
            int rem_r = static_cast<int>(r % 30);
            if (rem_r != 0) {
                std::uint8_t mask_r = 0;
                for (int k = 0; k < 8; ++k) {
                    if (kRem[k] >= rem_r) mask_r |= static_cast<std::uint8_t>(1U << k);
                }
                buf[seg_len - 1] |= mask_r;
            }
        }
        std::memset(buf + seg_len, 0xff, 8);

        for (long i = 0; i < seg_len; i += 8) {
            std::uint64_t w;
            std::memcpy(&w, buf + i, sizeof(w));
            std::uint64_t inv = ~w;
            long base = (cur_byte + i) * 30;
            while (inv) {
                int bit = std::countr_zero(inv);
                inv &= inv - 1;
                out.push_back(base + kRem240[bit]);
            }
        }
    }
}

// 小さい x (< 1e6) 用の高速カウント
inline long count_small(long x) {
    if (x <= 1) return 0;
    long cnt = 0;
    for (long p : {2L, 3L, 5L, 7L, 11L, 13L}) {
        if (p <= x) ++cnt;
    }
    if (x < 17) return cnt;

    const long r = x + 1;
    const long byte_end = (r - 1) / 30 + 1;
    const long max_p = isqrt(x);
    std::vector<int> base_primes = {0, 2, 3, 5, 7, 11, 13};
    std::vector<int> sp_lpf(max_p + 1, 0);
    for (long i = 2; i <= max_p; ++i) {
        if (sp_lpf[i] == 0) {
            sp_lpf[i] = static_cast<int>(i);
            if (i >= 17) base_primes.push_back(static_cast<int>(i));
            for (long j = i * i; j <= max_p; j += i) {
                if (sp_lpf[j] == 0) sp_lpf[j] = static_cast<int>(i);
            }
        }
    }

    auto sps = init_sieve_primes(base_primes, std::ssize(base_primes) - 1, 0, byte_end, max_p);
    const long total_segs = (byte_end + kSegBytes - 1) / kSegBytes;
    alignas(64) std::uint8_t buf[kSegBytes + 8];

    for (long seg_idx = 0; seg_idx < total_segs; ++seg_idx) {
        const long cur_byte = seg_idx * kSegBytes;
        const long cur_end = std::min(cur_byte + kSegBytes, byte_end);
        const long seg_len = cur_end - cur_byte;
        fill_presieve(buf, seg_len, 0);
        mark_segment_primes(buf, seg_len, cur_byte, sps);
        if (seg_idx == 0) buf[0] |= 1U;
        if (seg_idx == total_segs - 1) {
            int rem_r = static_cast<int>(r % 30);
            if (rem_r != 0) {
                std::uint8_t mask_r = 0;
                for (int k = 0; k < 8; ++k) {
                    if (kRem[k] >= rem_r) mask_r |= static_cast<std::uint8_t>(1U << k);
                }
                buf[seg_len - 1] |= mask_r;
            }
        }
        std::memset(buf + seg_len, 0xff, 8);
        for (long i = 0; i < seg_len; i += 8) {
            std::uint64_t w;
            std::memcpy(&w, buf + i, sizeof(w));
            cnt += std::popcount(~w);
        }
    }
    return cnt;
}

struct ValidM {
    int m;
    int signed_lpf;  // 正: mu=+1, 負: mu=-1, abs(signed_lpf) = lpf(m)
};

inline long calc_p2(long x, long y, long x2, const std::vector<int>& primes, long a) {
    if (y >= x2) return 0;

    // [y + 1, x2 + 1) をチャンク分割し、p を降順 (q = x / p を昇順) に供給する
    constexpr long kChunk = 10'000'000L;
    long chunk_r = x2 + 1;
    std::vector<long> chunk_primes;
    long c_idx = -1;

    auto next_p = [&]() -> long {
        while (c_idx < 0) {
            if (chunk_r <= y + 1) return -1;
            long chunk_l = std::max(y + 1, chunk_r - kChunk);
            enumerate_with_base(chunk_l, chunk_r, primes, a, chunk_primes);
            chunk_r = chunk_l;
            c_idx = std::ssize(chunk_primes) - 1;
        }
        return chunk_primes[c_idx--];
    };

    long cur_p = next_p();
    if (cur_p == -1) return 0;
    long cur_q = x / cur_p;

    const long z_max = x / (y + 1);
    const long byte_end = z_max / 30 + 1;
    const long total_segs = (byte_end + kSegBytes - 1) / kSegBytes;
    auto sps = init_sieve_primes(primes, a, 0, byte_end, isqrt(z_max));

    alignas(64) std::uint8_t buf[kSegBytes + 8];
    long p2 = 0;
    long pi_before_word = 6;  // 2, 3, 5, 7, 11, 13
    long b_minus_a = 0;

    for (long seg_idx = 0; seg_idx < total_segs && cur_p != -1; ++seg_idx) {
        const long cur_byte = seg_idx * kSegBytes;
        const long cur_end = std::min(cur_byte + kSegBytes, byte_end);
        const long seg_len = cur_end - cur_byte;

        fill_presieve(buf, seg_len, 0);
        mark_segment_primes(buf, seg_len, cur_byte, sps);
        if (seg_idx == 0) buf[0] |= 1U;
        std::memset(buf + seg_len, 0xff, 8);

        for (long i = 0; i < seg_len && cur_p != -1; i += 8) {
            std::uint64_t w;
            std::memcpy(&w, buf + i, sizeof(w));
            std::uint64_t inv = ~w;
            long word_l = (cur_byte + i) * 30;
            long word_r = word_l + 240;
            while (cur_q < word_r) {
                p2 += pi_before_word + std::popcount(inv & kMaskLe240[cur_q - word_l]);
                ++b_minus_a;
                cur_p = next_p();
                if (cur_p == -1) break;
                cur_q = x / cur_p;
            }
            pi_before_word += std::popcount(inv);
        }
    }

    p2 -= b_minus_a * (2 * a + b_minus_a - 1) / 2;
    return p2;
}

inline long calc_hard_leaves(long x, long y, long a, long b_max, const std::vector<int>& primes, const std::vector<ValidM>& valid_m) {
    constexpr long c = 6;
    if (b_max <= c) return 0;

    constexpr long kHardSegBytes = 4096;               // 512 words = 64 blocks * 8 words
    constexpr long kHardSegInts = kHardSegBytes * 30;  // 122,880
    constexpr int kBlocks = 64;

    const long z_limit = x / y;
    const long total_segs = z_limit / kHardSegInts + 1;
    const long sqrt_y = isqrt(y);
    const long b_sqrt_y =
        std::min(b_max, static_cast<long>(std::upper_bound(primes.begin() + 1, primes.begin() + a + 1, sqrt_y) - primes.begin() - 1));

    std::vector<long> cur_idx(b_max + 1);
    const long n_vm = std::ssize(valid_m);
    for (long b = c + 1; b <= b_sqrt_y; ++b)
        cur_idx[b] = n_vm - 1;
    for (long b = b_sqrt_y + 1; b <= b_max; ++b)
        cur_idx[b] = a;

    std::vector<long> phi_prefix(b_max + 1, 0);
    std::vector<long> hard_next_byte(b_max + 1);
    std::vector<std::uint8_t> hard_k(b_max + 1, 0);
    for (long b = c + 1; b <= b_max; ++b) {
        hard_next_byte[b] = primes[b] / 30;
    }

    alignas(64) std::uint8_t buf[kHardSegBytes + 8];
    int bit[kBlocks + 1];

    auto bit_add = [&](int idx, int delta) {
        for (; idx <= kBlocks; idx += idx & -idx)
            bit[idx] += delta;
    };
    auto bit_sum = [&](int idx) -> int {
        int s = 0;
        for (; idx > 0; idx -= idx & -idx)
            s += bit[idx];
        return s;
    };
    auto query_seg = [&](long pos) -> long {
        int w_idx = static_cast<int>(pos / 240);
        int rem = static_cast<int>(pos % 240);
        int blk = w_idx >> 3;
        long res = bit_sum(blk);
        for (int wi = blk << 3; wi < w_idx; ++wi) {
            std::uint64_t w;
            std::memcpy(&w, buf + wi * 8, sizeof(w));
            res += std::popcount(~w);
        }
        std::uint64_t w;
        std::memcpy(&w, buf + w_idx * 8, sizeof(w));
        res += std::popcount((~w) & kMaskLe240[rem]);
        return res;
    };

    long s_hard = 0;

    for (long seg = 0; seg < total_segs; ++seg) {
        const long L = seg * kHardSegInts;
        const long R = std::min(L + kHardSegInts, z_limit + 1);
        const long cur_byte = seg * kHardSegBytes;
        const long seg_bytes = (R - L + 29) / 30;
        const int pre_off = static_cast<int>(cur_byte % 1001);

        fill_presieve(buf, kHardSegBytes, pre_off);
        std::memset(buf + kHardSegBytes, 0xff, 8);

        std::memset(bit, 0, sizeof(bit));
        long seg_alive = 0;
        for (int blk = 0; blk < kBlocks; ++blk) {
            int blk_cnt = 0;
            for (int j = 0; j < 8; ++j) {
                std::uint64_t w;
                std::memcpy(&w, buf + (blk * 8 + j) * 8, sizeof(w));
                blk_cnt += std::popcount(~w);
            }
            seg_alive += blk_cnt;
            bit[blk + 1] += blk_cnt;
            int nxt = (blk + 1) + ((blk + 1) & -(blk + 1));
            if (nxt <= kBlocks) bit[nxt] += bit[blk + 1];
        }

        for (long b = c + 1; b <= b_max; ++b) {
            long p_b = primes[b];
            if (b <= b_sqrt_y) {
                long lim_m = y / p_b;
                long idx = cur_idx[b];
                while (idx >= 0) {
                    const auto& vm = valid_m[idx];
                    if (vm.m <= lim_m) break;
                    long lpf_m = (vm.signed_lpf > 0) ? vm.signed_lpf : -vm.signed_lpf;
                    if (lpf_m > p_b) {
                        long z = x / (static_cast<long>(vm.m) * p_b);
                        if (z >= R) break;
                        long val = phi_prefix[b - 1] + query_seg(z - L);
                        s_hard -= (vm.signed_lpf > 0) ? val : -val;
                    }
                    --idx;
                }
                cur_idx[b] = idx;
            } else {
                long idx = cur_idx[b];
                while (idx > b) {
                    long q = primes[idx];
                    long z = x / (q * p_b);
                    if (z >= R) break;
                    long val = phi_prefix[b - 1] + query_seg(z - L);
                    s_hard += val;
                    --idx;
                }
                cur_idx[b] = idx;
            }

            phi_prefix[b - 1] += seg_alive;

            long b_idx = hard_next_byte[b] - cur_byte;
            if (b_idx < seg_bytes) {
                long q_p = p_b / 30;
                int p_idx = kRemToIdx[p_b % 30];
                int k = hard_k[b];
                do {
                    std::uint8_t msk = kBitMask[p_idx][k];
                    if ((buf[b_idx] & msk) == 0) {
                        buf[b_idx] |= msk;
                        bit_add(static_cast<int>(b_idx >> 6) + 1, -1);
                        --seg_alive;
                    }
                    b_idx += q_p * kDeltaM[k] + kCarry[p_idx][k];
                    k = (k + 1) & 7;
                } while (b_idx < seg_bytes);
                hard_next_byte[b] = cur_byte + b_idx;
                hard_k[b] = static_cast<std::uint8_t>(k);
            }
        }
    }

    return s_hard;
}

inline long prime_pi_impl(long x) {
    if (x < 1'000'000L) return count_small(x);

    const long x2 = isqrt(x);
    const long x3 = icbrt(x);
    const long double ln_x = std::log(static_cast<long double>(x));
    const long double ln_ln_x = std::log(ln_x);
    const long y = std::clamp(static_cast<long>(0.15L * x3 * ln_x * ln_ln_x), x3, x2);

    // 1. y 以下の素数・pi[]・lpf[]・mu[]・valid_m を構築
    std::vector<int> lpf(y + 1, 0);
    for (long i = 2; i * i <= y; ++i) {
        if (lpf[i] == 0) {
            for (long j = i * i; j <= y; j += i) {
                if (lpf[j] == 0) lpf[j] = static_cast<int>(i);
            }
        }
    }

    std::vector<int> primes(1, 0);  // 1-indexed
    std::vector<int> pi(y + 1, 0);
    std::vector<std::int8_t> mu(y + 1, 0);
    std::vector<ValidM> valid_m;
    primes.reserve(static_cast<std::size_t>(y / std::max(1.0L, std::log(static_cast<long double>(y)) - 1.5L)) + 16);
    valid_m.reserve(static_cast<std::size_t>(y / 8));
    mu[1] = 1;

    for (int i = 2; i <= y; ++i) {
        if (lpf[i] == 0) {
            lpf[i] = i;
            mu[i] = -1;
            primes.push_back(i);
        } else {
            int p = lpf[i];
            int prev = i / p;
            mu[i] = (prev % p == 0) ? 0 : static_cast<std::int8_t>(-mu[prev]);
        }
        pi[i] = static_cast<int>(std::ssize(primes) - 1);
        if (mu[i] != 0 && lpf[i] > 13) {
            valid_m.push_back({i, static_cast<int>(mu[i]) * lpf[i]});
        }
    }

    const long a = pi[y];
    const long b_max = std::min(a, static_cast<long>(pi[isqrt(x / y)]));

    // 2. Ordinary Leaves (S0)
    long s0 = phi6(x);
    for (const auto& vm : valid_m) {
        long term = phi6(x / vm.m);
        s0 += (vm.signed_lpf > 0) ? term : -term;
    }

    // 3. Easy Special Leaves (S_easy, Clustered)
    long s_easy = 0;
    for (long b = b_max + 1; b <= a; ++b) {
        long p = primes[b];
        long x_p = x / p;
        long q_lo = std::max(p, x_p / p);
        long q_hi = std::min(y, x_p);
        if (q_lo < q_hi) {
            s_easy += pi[q_hi] - pi[q_lo];
        }
        long q_max = std::min(y, x_p / p);
        if (p < q_max) {
            long w = isqrt(x_p);
            long q_direct_end = std::min(q_max, w);
            for (long j = b + 1; j <= pi[q_direct_end]; ++j) {
                s_easy += pi[x_p / primes[j]] - b + 2;
            }
            if (w < q_max) {
                long z_lo = x_p / q_max;
                long z_hi = x_p / (w + 1);
                for (long z = z_lo; z <= z_hi; ++z) {
                    long lo = std::max(w, x_p / (z + 1));
                    long hi = std::min(q_max, x_p / z);
                    if (lo < hi) {
                        s_easy += (pi[hi] - pi[lo]) * (pi[z] - b + 2);
                    }
                }
            }
        }
    }

    // 4. Hard Special Leaves (S_hard)
    long s_hard = calc_hard_leaves(x, y, a, b_max, primes, valid_m);

    // 5. P2(x, a)
    long p2 = calc_p2(x, y, x2, primes, a);

    long phi_xa = s0 + s_easy + s_hard;
    return phi_xa + a - 1 - p2;
}

}  // namespace internal::pi_detail

// n 以下の素数の個数 pi(n) を返す (Deleglise-Rivat 法)
// 事前条件: 0 <= n
// 計算量: 時間 O(n^{2/3} / log^2 n), 空間 O(n^{1/3} log^2 n)
inline long prime_pi(long n) {
    assert(n >= 0);
    return internal::pi_detail::prime_pi_impl(n);
}

// [0, n) 内の素数の個数を返す
// 事前条件: 0 <= n
// 計算量: 時間 O(n^{2/3} / log^2 n), 空間 O(n^{1/3} log^2 n)
inline long count_primes_fast(long n) {
    assert(n >= 0);
    if (n <= 2) return 0;
    return internal::pi_detail::prime_pi_impl(n - 1);
}

// [l, r) 内の素数の個数を返す (区間が広い場合向け)
// 事前条件: 0 <= l && l <= r
// 計算量: 時間 O(r^{2/3} / log^2 r), 空間 O(r^{1/3} log^2 r)
inline long count_primes_fast(long l, long r) {
    assert(0 <= l && l <= r);
    if (l >= r) return 0;
    return count_primes_fast(r) - count_primes_fast(l);
}
