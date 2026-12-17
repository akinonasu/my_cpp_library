#pragma once
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <string_view>

// 固定パターン（長さ n は 0～64 バイト）との最長共通部分列を、本文に 1 文字ずつ追加して求める。
// 初期状態は 0。下位 n ビットだけを使い、pattern[0,i) から pattern[0,i+1) で LCS 長が増すとき bit i が立つ。
// 構築時間 O(n+256)、空間 O(256)。next（1 文字追加後の状態）と length（LCS 長）は O(1)。
struct LcsTransition64 {
    explicit LcsTransition64(std::string_view pattern) {
        assert(pattern.size() <= 64);
        for (int i = 0; i < int(pattern.size()); ++i) {
            matches_[static_cast<unsigned char>(pattern[i])] |= std::uint64_t{1} << i;
        }
    }

    std::uint64_t next(std::uint64_t state, char ch) const {
        // 今の各 1 の直後で区切る。各区間で最初の一致位置、なければ元の 1 を残す。
        // 区間ごとに 1 を引くと最下位の 1 だけが 0 に変わる。末尾の借りは捨ててよい。
        std::uint64_t candidates = state | matches_[static_cast<unsigned char>(ch)];
        std::uint64_t starts = (state << 1) | 1;
        return candidates & ~(candidates - starts);
    }

    static int length(std::uint64_t state) { return std::popcount(state); }

    void dump() const {
#ifdef LOCAL
        for (int c = 0; c < 256; ++c) {
            if (!matches_[c]) continue;
            std::cerr << c << ':';
            for (auto bits = matches_[c]; bits; bits &= bits - 1) std::cerr << ' ' << std::countr_zero(bits);
            std::cerr << '\n';
        }
#endif
    }

   private:
    std::array<std::uint64_t, 256> matches_{};
};
