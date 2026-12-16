#include "utility/util.hpp"

#include <cassert>
#include <limits>
#include <random>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

int main() {
    // 同時に終わる区間と、片方だけが切り替わる区間。値や長さの型は左右で違ってよい。
    const auto a = run_length_encoding(std::string("aaabbc"));
    const std::vector<std::pair<int, long>> b{{1, 1}, {2, 2}, {3, 3}};
    using Block = std::tuple<char, int, long>;
    std::vector<Block> blocks;
    run_length_zip(a, b, [&](char x, int y, long len) { blocks.emplace_back(x, y, len); });
    assert((blocks == std::vector<Block>{{'a', 1, 1}, {'a', 2, 2}, {'b', 3, 2}, {'c', 3, 1}}));

    // 各長さが long に収まれば、総和が long を超えても走査できる。
    constexpr long big = std::numeric_limits<long>::max();
    const std::vector<std::pair<int, long>> u{{0, big}, {1, 1}}, v{{2, 1}, {3, big}};
    std::vector<long> lengths;
    run_length_zip(u, v, [&](int, int, long len) { lengths.push_back(len); });
    assert((lengths == std::vector<long>{1, big - 1, 1}));

    // 展開後の値の組を直接圧縮した結果と比較する。両方空、1 要素を含む。
    std::mt19937 rng(294);
    for (int n = 0; n <= 60; ++n) {
        for (int trial = 0; trial < 50; ++trial) {
            std::vector<int> x(n), y(n);
            std::vector<std::pair<int, int>> pairs;
            for (int i = 0; i < n; ++i) {
                x[i] = int(rng() % 3);
                y[i] = int(rng() % 2);
                pairs.emplace_back(x[i], y[i]);
            }
            auto expected = run_length_encoding(pairs);
            int k = 0;
            run_length_zip(run_length_encoding(x), run_length_encoding(y), [&](int p, int q, long len) {
                assert(k < int(expected.size()));
                assert(expected[k].first == std::make_pair(p, q));
                assert(expected[k].second == len);
                ++k;
            });
            assert(k == int(expected.size()));
        }
    }
}
