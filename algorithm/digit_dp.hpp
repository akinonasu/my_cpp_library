#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <string_view>
#include <utility>
#include <vector>

// digit_dp(r, states, initial, step) は 0 <= x < r を最終状態別に数える。
// digit_dp_range(l, r, ...) は l <= x < r を数える。空区間なら全状態 0。
// step(state, digit) は次の状態を返す。禁止する遷移は -1。
// 桁は上位から読み、先頭の 0 は飛ばす。整数 0 だけは 0 を 1 桁読む。
// 例: auto cnt = digit_dp(101, 3, 0, [](int s, int d) { return (s + d) % 3; });
//     cnt[0] == 34 (0 以上 100 以下で桁和が 3 の倍数の個数)。
//
// 境界には非負整数、文字列、上位桁から並べた vector<int> を渡せる。
// 基数 B は末尾引数 (既定 10)。B >= 2、文字列では B <= 10。
// 桁列は空でなく各桁は [0, B)、l <= r、initial と遷移先は [0, states)。
// 個数の型 T は既定で long。途中の個数も表せる型か ModInt を指定する。
// 桁数 D、状態数 S、遷移と T の演算が O(1) のとき時間 O(D・B・S)、追加空間 O(D + S)。

namespace internal {

inline std::vector<int> digit_dp_digits(long value, int base) {
    assert(value >= 0);
    std::vector<int> digits;
    do {
        digits.push_back(int(value % base));
        value /= base;
    } while (value > 0);
    std::reverse(digits.begin(), digits.end());
    return digits;
}

inline std::vector<int> digit_dp_digits(std::string_view s, [[maybe_unused]] int base) {
    assert(base <= 10);
    std::vector<int> digits;
    digits.reserve(s.size());
    for (char c : s) digits.push_back(c - '0');
    return digits;
}

inline const std::vector<int>& digit_dp_digits(const std::vector<int>& digits, int) {
    return digits;
}

}  // namespace internal

// [l, r) の各整数を両端と同じ桁数に 0 埋めし、上位桁から任意のテーブルで集計する。
// init は空の接頭辞 1 通り、empty は到達経路なしを表す。同じ集計先への寄与は合流する。
// trans(cur, next, digit, place) は cur に digit を付けた寄与を next に加える。
// place は一の位を 0 とした桁位置。空区間は empty を返す。境界の条件は上記と同じ。
// 1 遷移の時間 C、テーブルのコピー時間 K、サイズ M として時間 O(D・(B・C + K))、追加空間 O(D + M)。
template <class L, class R, class Table, class F>
Table digit_dp_fold(const L& l, const R& r, const Table& init, const Table& empty, F trans, int base = 10) {
    assert(base >= 2);
    const auto& lower = internal::digit_dp_digits(l, base);
    const auto& upper = internal::digit_dp_digits(r, base);
    assert(!lower.empty() && !upper.empty());
    int nl = int(lower.size()), nr = int(upper.size());
    // bit 1 は下限と一致、bit 0 は上限と一致。最初の空接頭辞は両方に一致する。
    std::array<Table, 4> cur{empty, empty, empty, init}, next{empty, empty, empty, empty};
    std::array<bool, 4> active{false, false, false, true};
    for (int place = std::max(nl, nr) - 1; place >= 0; --place) {
        int lo = place < nl ? lower[nl - 1 - place] : 0;
        int hi = place < nr ? upper[nr - 1 - place] : 0;
        assert(0 <= lo && lo < base && 0 <= hi && hi < base);
        next.fill(empty);
        std::array<bool, 4> next_active{};
        for (int tight = 0; tight < 4; ++tight) {
            if (!active[tight]) continue;
            int first = (tight & 2) ? lo : 0;
            int last = (tight & 1) ? hi : base - 1;
            if (place == 0 && (tight & 1)) --last;  // 上端 r を除く
            for (int d = first; d <= last; ++d) {
                int dest = tight & ((d == lo ? 2 : 0) | (d == hi ? 1 : 0));
                if (place == 0) dest = 0;  // 完成した整数は同じテーブルに集める
                trans(std::as_const(cur[tight]), next[dest], d, place);
                next_active[dest] = true;
            }
        }
        cur.swap(next);
        active = next_active;
    }
    return std::move(cur[0]);
}

template <class T = long, class L, class R, class F>
std::vector<T> digit_dp_range(const L& l, const R& r, int states, int initial, F step, int base = 10) {
    assert(0 <= initial && initial < states);
    // states 番は有効な桁をまだ読んでいない接頭辞。
    std::vector<T> empty(long(states) + 1), init = empty;
    init[states] = T(1);
    auto trans = [&](const std::vector<T>& cur, std::vector<T>& next, int d, int place) {
        for (int s = 0; s < states; ++s) {
            if (cur[s] == T{}) continue;
            int to = step(s, d);
            assert(-1 <= to && to < states);
            if (to != -1) next[to] += cur[s];
        }
        if (cur[states] == T{}) return;
        if (d == 0 && place > 0) {
            next[states] += cur[states];
        } else {
            int to = step(initial, d);
            assert(-1 <= to && to < states);
            if (to != -1) next[to] += cur[states];
        }
    };
    auto counts = digit_dp_fold(l, r, init, empty, trans, base);
    counts.pop_back();
    return counts;
}

template <class T = long, class R, class F>
std::vector<T> digit_dp(const R& r, int states, int initial, F step, int base = 10) {
    return digit_dp_range<T>(0, r, states, initial, std::move(step), base);
}
