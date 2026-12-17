#pragma once
#include <cstdint>
#include <utility>
#include <vector>

// 隣への移動 (a[i]--, a[i+1]++) で非減少にする {最小操作回数, 操作後の列}。
// 値は負でもよい。空なら {0, {}}。長さ n は int に収まること。時間・空間 O(n)。
inline std::pair<__int128_t, std::vector<long>> nondecreasing_right_transfers(const std::vector<long>& a) {
    struct Block {
        __int128_t sum;
        int len;

        // 和を保って均すと、平均の床と天井がこの順で並ぶ。負数の丸めに注意。
        __int128_t low() const { return sum / len - (sum % len < 0); }
        __int128_t high() const { return sum / len + (sum % len > 0); }
    };

    std::vector<Block> blocks;
    blocks.reserve(a.size());
    for (long x : a) {
        Block cur{x, 1};
        // 境界が逆転したときだけ結合する。均し直すと各接頭辞和は増えない。
        while (!blocks.empty() && blocks.back().high() > cur.low()) {
            cur.sum += blocks.back().sum;
            cur.len += blocks.back().len;
            blocks.pop_back();
        }
        blocks.push_back(cur);
    }

    // 各境界を右に通す量は元の接頭辞和との差。ブロック端では 0 で、
    // 内部では非減少な整数列のうち接頭辞和を最大にするので、どの境界でも最小。
    std::vector<long> b(a.size());
    __int128_t flow = 0, cost = 0;
    int i = 0;
    for (const auto& block : blocks) {
        __int128_t low = block.low();
        int extra = int(block.sum - low * block.len);
        for (int j = 0; j < block.len; ++j) {
            b[i] = long(low + (j >= block.len - extra));
            flow += __int128_t(a[i]) - b[i];
            cost += flow;
            ++i;
        }
    }
    return {cost, std::move(b)};
}
