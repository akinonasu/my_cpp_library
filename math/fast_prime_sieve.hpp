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

namespace internal {

inline constexpr int kRem[8] = {1, 7, 11, 13, 17, 19, 23, 29};
inline constexpr int kDeltaM[8] = {6, 4, 2, 4, 2, 4, 6, 2};

consteval std::array<int, 30> make_rem_to_idx() {
    std::array<int, 30> res{};
    res.fill(-1);
    for (int i = 0; i < 8; ++i) {
        res[kRem[i]] = i;
    }
    return res;
}

consteval std::array<int, 30> make_skip_to_coprime() {
    auto to_idx = make_rem_to_idx();
    std::array<int, 30> res{};
    for (int r = 0; r < 30; ++r) {
        int d = 0;
        while (to_idx[r + d] == -1) {
            ++d;
        }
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

inline constexpr auto kRemToIdx = make_rem_to_idx();
inline constexpr auto kSkipToCoprime = make_skip_to_coprime();
inline constexpr auto kBitMask = make_bit_mask();
inline constexpr auto kCarry = make_carry();
inline constexpr auto kRem240 = make_rem240();
inline constexpr auto kPreSieve = make_pre_sieve();

inline constexpr long kSegBytes = 32032;  // 32 * 1001 bytes (~31.3KB)
inline constexpr long kMediumThreshold = kSegBytes / 2;
inline constexpr long kLargeThreshold = kSegBytes;

inline long isqrt(long n) {
    if (n <= 0) return 0;
    long x = static_cast<long>(std::sqrt(static_cast<long double>(n)));
    while (static_cast<__int128_t>(x + 1) * (x + 1) <= n)
        ++x;
    while (static_cast<__int128_t>(x) * x > n)
        --x;
    return x;
}

struct SmallPrime {
    long next_byte;
    int q_p;
    std::uint8_t k;
};

struct FutureSmall {
    long next_byte;
    int q_p;
    std::uint8_t p_idx;
    std::uint8_t k;
};

struct LargePrime {
    long next_byte;
    int q_p;
    int next_in_bucket;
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

template <int PIdx>
void process_dense_primes(std::uint8_t* buf, long seg_len, long cur_byte, std::vector<SmallPrime>& sps) {
    for (auto& sp : sps) {
        long idx = sp.next_byte - cur_byte;
        if (idx >= seg_len) continue;
        const long q_p = sp.q_p;
        const long p = q_p * 30 + kRem[PIdx];
        int k = sp.k;
        while (k != 0 && idx < seg_len) {
            buf[idx] |= kBitMask[PIdx][k];
            idx += q_p * kDeltaM[k] + kCarry[PIdx][k];
            k = (k + 1) & 7;
        }
        if (idx + p <= seg_len) {
            idx = mark_wheel_8way_impl<PIdx>(buf, idx, seg_len, p, q_p);
        }
        while (idx < seg_len) {
            buf[idx] |= kBitMask[PIdx][k];
            idx += q_p * kDeltaM[k] + kCarry[PIdx][k];
            k = (k + 1) & 7;
        }
        sp.next_byte = cur_byte + idx;
        sp.k = static_cast<std::uint8_t>(k);
    }
}

template <int PIdx>
void process_medium_primes(std::uint8_t* buf, long seg_len, long cur_byte, std::vector<SmallPrime>& sps) {
    for (auto& sp : sps) {
        long idx = sp.next_byte - cur_byte;
        if (idx >= seg_len) continue;
        const long q_p = sp.q_p;
        int k = sp.k;
        do {
            buf[idx] |= kBitMask[PIdx][k];
            idx += q_p * kDeltaM[k] + kCarry[PIdx][k];
            k = (k + 1) & 7;
        } while (idx < seg_len);
        sp.next_byte = cur_byte + idx;
        sp.k = static_cast<std::uint8_t>(k);
    }
}

struct PrimeSetupInserter {
    long l_seg_start;
    long p_sq_lt_l_limit;
    long byte_end;
    std::array<std::vector<SmallPrime>, 8>& dense_primes;
    std::array<std::vector<SmallPrime>, 8>& medium_primes;
    std::vector<FutureSmall>& future_small;
    std::vector<LargePrime>& large_primes;
    long& future_large_pos;
    long& max_lp;

    void operator()(long p) const {
        int r_p = static_cast<int>(p % 30);
        int p_idx = kRemToIdx[r_p];
        long q_p = p / 30;
        if (p < kLargeThreshold) {
            if (p <= p_sq_lt_l_limit) {
                long m = (l_seg_start - 1) / p + 1;
                m += kSkipToCoprime[m % 30];
                int r_m = static_cast<int>(m % 30);
                int k = kRemToIdx[r_m];
                long q_m = m / 30;
                long next_b = 30 * q_p * q_m + q_p * r_m + q_m * r_p + (r_p * r_m) / 30;
                if (next_b < byte_end) {
                    if (p < kMediumThreshold) {
                        dense_primes[p_idx].push_back({next_b, static_cast<int>(q_p), static_cast<std::uint8_t>(k)});
                    } else {
                        medium_primes[p_idx].push_back({next_b, static_cast<int>(q_p), static_cast<std::uint8_t>(k)});
                    }
                }
            } else {
                long next_b = (p * p) / 30;
                if (next_b < byte_end) {
                    future_small.push_back(
                        {next_b, static_cast<int>(q_p), static_cast<std::uint8_t>(p_idx), static_cast<std::uint8_t>(p_idx)});
                }
            }
        } else {
            if (p <= p_sq_lt_l_limit) {
                long m = (l_seg_start - 1) / p + 1;
                m += kSkipToCoprime[m % 30];
                int r_m = static_cast<int>(m % 30);
                int k = kRemToIdx[r_m];
                long q_m = m / 30;
                long next_b = 30 * q_p * q_m + q_p * r_m + q_m * r_p + (r_p * r_m) / 30;
                if (next_b < byte_end) {
                    large_primes.push_back(
                        {next_b, static_cast<int>(q_p), -1, static_cast<std::uint8_t>(p_idx), static_cast<std::uint8_t>(k)});
                    ++future_large_pos;
                    max_lp = p;
                }
            } else {
                long next_b = (p * p) / 30;
                if (next_b < byte_end) {
                    large_primes.push_back(
                        {next_b, static_cast<int>(q_p), -1, static_cast<std::uint8_t>(p_idx), static_cast<std::uint8_t>(p_idx)});
                    max_lp = p;
                }
            }
        }
    }
};

template <bool IsCount, class F>
long sieve_impl(long l, long r, F f) {
    if (l >= r) return 0;

    long total_count = 0;
    auto emit = [&](long p) {
        if constexpr (IsCount) {
            ++total_count;
        } else {
            f(p);
        }
    };

    for (long p : {2L, 3L, 5L, 7L, 11L, 13L}) {
        if (l <= p && p < r) emit(p);
    }
    if (r <= 17) return total_count;

    const long byte_begin = l / 30;
    const long byte_end = (r - 1) / 30 + 1;
    const long total_bytes = byte_end - byte_begin;
    const long total_segs = (total_bytes + kSegBytes - 1) / kSegBytes;
    const long l_seg_start = byte_begin * 30;
    const long p_sq_lt_l_limit = (l_seg_start > 0) ? isqrt(l_seg_start - 1) : -1;

    std::array<std::vector<SmallPrime>, 8> dense_primes;
    std::array<std::vector<SmallPrime>, 8> medium_primes;
    std::vector<FutureSmall> future_small;
    std::vector<LargePrime> large_primes;
    long future_large_pos = 0;
    long max_lp = 0;

    const long max_p = isqrt(r - 1);
    if (max_p >= 17) {
        PrimeSetupInserter inserter{l_seg_start,  p_sq_lt_l_limit, byte_end,         dense_primes, medium_primes,
                                    future_small, large_primes,    future_large_pos, max_lp};
        sieve_impl<false>(17, max_p + 1, inserter);
    }

    std::vector<int> head;
    int bucket_mask = 0;
    if (!large_primes.empty()) {
        long max_step_segs = (max_lp / 5 + 6 + kSegBytes - 1) / kSegBytes + 2;
        long need_cap = std::min(max_step_segs, total_segs);
        long bucket_cap = 1;
        while (bucket_cap < need_cap)
            bucket_cap <<= 1;
        bucket_mask = static_cast<int>(bucket_cap - 1);
        head.assign(bucket_cap, -1);
        for (int i = 0; i < static_cast<int>(future_large_pos); ++i) {
            long t_seg = (large_primes[i].next_byte - byte_begin) / kSegBytes;
            int b_idx = static_cast<int>(t_seg) & bucket_mask;
            large_primes[i].next_in_bucket = head[b_idx];
            head[b_idx] = i;
        }
    }

    alignas(64) std::uint8_t buf[kSegBytes + 8];
    const int pre_off = static_cast<int>(byte_begin % 1001);
    long future_small_pos = 0;
    const long n_future_small = std::ssize(future_small);
    const long n_future_large = std::ssize(large_primes);

    for (long seg_idx = 0; seg_idx < total_segs; ++seg_idx) {
        const long cur_byte = byte_begin + seg_idx * kSegBytes;
        const long cur_end = std::min(cur_byte + kSegBytes, byte_end);
        const long seg_len = cur_end - cur_byte;

        long filled = std::min(1001L, seg_len);
        std::memcpy(buf, kPreSieve.data() + pre_off, static_cast<std::size_t>(filled));
        while (filled < seg_len) {
            long chunk = std::min(filled, seg_len - filled);
            std::memcpy(buf + filled, buf, static_cast<std::size_t>(chunk));
            filled += chunk;
        }

        while (future_small_pos < n_future_small && future_small[future_small_pos].next_byte < cur_end) {
            const auto& fs = future_small[future_small_pos];
            long p = static_cast<long>(fs.q_p) * 30 + kRem[fs.p_idx];
            if (p < kMediumThreshold) {
                dense_primes[fs.p_idx].push_back({fs.next_byte, fs.q_p, fs.k});
            } else {
                medium_primes[fs.p_idx].push_back({fs.next_byte, fs.q_p, fs.k});
            }
            ++future_small_pos;
        }

        process_dense_primes<0>(buf, seg_len, cur_byte, dense_primes[0]);
        process_dense_primes<1>(buf, seg_len, cur_byte, dense_primes[1]);
        process_dense_primes<2>(buf, seg_len, cur_byte, dense_primes[2]);
        process_dense_primes<3>(buf, seg_len, cur_byte, dense_primes[3]);
        process_dense_primes<4>(buf, seg_len, cur_byte, dense_primes[4]);
        process_dense_primes<5>(buf, seg_len, cur_byte, dense_primes[5]);
        process_dense_primes<6>(buf, seg_len, cur_byte, dense_primes[6]);
        process_dense_primes<7>(buf, seg_len, cur_byte, dense_primes[7]);

        process_medium_primes<0>(buf, seg_len, cur_byte, medium_primes[0]);
        process_medium_primes<1>(buf, seg_len, cur_byte, medium_primes[1]);
        process_medium_primes<2>(buf, seg_len, cur_byte, medium_primes[2]);
        process_medium_primes<3>(buf, seg_len, cur_byte, medium_primes[3]);
        process_medium_primes<4>(buf, seg_len, cur_byte, medium_primes[4]);
        process_medium_primes<5>(buf, seg_len, cur_byte, medium_primes[5]);
        process_medium_primes<6>(buf, seg_len, cur_byte, medium_primes[6]);
        process_medium_primes<7>(buf, seg_len, cur_byte, medium_primes[7]);

        if (!large_primes.empty()) {
            auto advance_large = [&](int node_id) {
                auto& lp = large_primes[node_id];
                long idx = lp.next_byte - cur_byte;
                const long q_p = lp.q_p;
                const int p_idx = lp.p_idx;
                int k = lp.k;
                do {
                    buf[idx] |= kBitMask[p_idx][k];
                    idx += q_p * kDeltaM[k] + kCarry[p_idx][k];
                    k = (k + 1) & 7;
                } while (idx < seg_len);
                long next_b = cur_byte + idx;
                lp.k = static_cast<std::uint8_t>(k);
                lp.next_byte = next_b;
                long t_seg = (next_b - byte_begin) / kSegBytes;
                if (t_seg < total_segs) {
                    int b_idx = static_cast<int>(t_seg) & bucket_mask;
                    lp.next_in_bucket = head[b_idx];
                    head[b_idx] = node_id;
                }
            };

            int b_idx = static_cast<int>(seg_idx) & bucket_mask;
            int node = head[b_idx];
            head[b_idx] = -1;
            while (node != -1) {
                int nxt = large_primes[node].next_in_bucket;
                advance_large(node);
                node = nxt;
            }

            while (future_large_pos < n_future_large) {
                long t_seg = (large_primes[future_large_pos].next_byte - byte_begin) / kSegBytes;
                if (t_seg != seg_idx) break;
                advance_large(static_cast<int>(future_large_pos));
                ++future_large_pos;
            }
        }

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

        if constexpr (IsCount) {
            long seg_cnt = 0;
            for (long i = 0; i < seg_len; i += 8) {
                std::uint64_t w;
                std::memcpy(&w, buf + i, sizeof(w));
                seg_cnt += std::popcount(~w);
            }
            total_count += seg_cnt;
        } else {
            for (long i = 0; i < seg_len; i += 8) {
                std::uint64_t w;
                std::memcpy(&w, buf + i, sizeof(w));
                std::uint64_t inv = ~w;
                long base = (cur_byte + i) * 30;
                while (inv) {
                    int bit = std::countr_zero(inv);
                    inv &= inv - 1;
                    f(base + kRem240[bit]);
                }
            }
        }
    }

    return total_count;
}

}  // namespace internal

// [l, r) 内のすべての素数を昇順に f(p) へ渡す
// 事前条件: 0 <= l && l <= r
// 計算量: 時間 O((r - l) log log r + sqrt(r)), 空間 O(sqrt(r))
template <class F>
void enumerate_primes(long l, long r, F f) {
    assert(0 <= l && l <= r);
    internal::sieve_impl<false>(l, r, f);
}

// [0, n) 内のすべての素数を昇順に f(p) へ渡す
// 事前条件: 0 <= n
// 計算量: 時間 O(n log log n), 空間 O(sqrt(n))
template <class F>
void enumerate_primes(long n, F f) {
    assert(n >= 0);
    internal::sieve_impl<false>(0, n, f);
}

// [l, r) 内の素数の個数を返す
// 事前条件: 0 <= l && l <= r
// 計算量: 時間 O((r - l) log log r + sqrt(r)), 空間 O(sqrt(r))
inline long count_primes(long l, long r) {
    assert(0 <= l && l <= r);
    return internal::sieve_impl<true>(l, r, [](long) {});
}

// [0, n) 内の素数の個数を返す
// 事前条件: 0 <= n
// 計算量: 時間 O(n log log n), 空間 O(sqrt(n))
inline long count_primes(long n) {
    assert(n >= 0);
    return internal::sieve_impl<true>(0, n, [](long) {});
}

// [l, r) 内のすべての素数を昇順の std::vector<long> で返す
// 事前条件: 0 <= l && l <= r
// 計算量: 時間 O((r - l) log log r + sqrt(r)), 空間 O(sqrt(r) + (r - l) / log r)
inline std::vector<long> segmented_sieve(long l, long r) {
    assert(0 <= l && l <= r);
    std::vector<long> primes;
    if (l < r) {
        long len = r - l;
        if (len <= 1000) {
            primes.reserve(len);
        } else {
            long double ln_r = std::log(static_cast<long double>(r));
            long est = static_cast<long>(len / std::max(2.0L, ln_r - 1.5L)) + 64;
            primes.reserve(std::min(len, est));
        }
        internal::sieve_impl<false>(l, r, [&](long p) { primes.push_back(p); });
    }
    return primes;
}

// [0, n) 内のすべての素数を昇順の std::vector<long> で返す
// 事前条件: 0 <= n
// 計算量: 時間 O(n log log n), 空間 O(sqrt(n) + n / log n)
inline std::vector<long> sieve(long n) {
    assert(n >= 0);
    return segmented_sieve(0, n);
}