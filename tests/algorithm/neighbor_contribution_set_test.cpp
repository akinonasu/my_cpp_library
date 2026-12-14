#include "algorithm/neighbor_contribution_set.hpp"

#include <cassert>
#include <climits>

int main() {
    constexpr long span = long(INT_MAX) - INT_MIN;
    NeighborContributionSet<int> s;
    assert(!s.nearest_element(0).first && s.total() == 0);
    s.insert(INT_MIN);
    assert(s.total() == 0);
    s.insert(INT_MAX);
    assert(s.total() == 2 * span);
    assert(s.nearest_element(0).second == INT_MAX);
    assert(s.nearest_element(-1).second == INT_MIN);

    s.insert(0);
    assert(s.total() == span + INT_MAX);
    assert(s.nearest_element(INT_MIN / 2).second == INT_MIN);
    s.erase(0);
    assert(s.total() == 2 * span);

    NeighborContributionSet<int, long, AdjacentDiffSq<int>> sq;
    sq.insert(INT_MIN);
    sq.insert(0);
    assert(sq.total() == (1L << 62));

    // 両端の差の2乗は long に収まらない。
    NeighborContributionSet<int, __int128_t, AdjacentDiffSq<int, __int128_t>> wide;
    wide.insert(INT_MIN);
    wide.insert(INT_MAX);
    assert(wide.total() == __int128_t(span) * span);

    // 片側の差だけが long の範囲外でも、小さい方を選んでから変換する。
    long l = LONG_MIN, r = LONG_MAX;
    assert(NearestNeighborDist<long>{}(&l, 0, &r) == LONG_MAX);
}
