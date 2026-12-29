#include "grid_graph/prefix_sum_2d.hpp"

#include <cassert>
#include <string>
#include <vector>

int main() {
    PrefixSum2D black({"B.", ".B"}, 'B');
    assert(black.sum(0, 0, 2, 2) == 2 && black.sum(0, 1, 1, 2) == 0);
    assert(black.periodic_sum(-1, -1, 3, 3) == 8);
    PrefixSum2D<int> one(Grid{"#"}, '#');
    assert(one.sum(0, 0, 1, 1) == 1 && one.sum(0, 1, 1, 1) == 0);
    PrefixSum2D empty(std::vector<std::string>{}, '.');
    assert(empty.h() == 0 && empty.w() == 0 && empty.sum(0, 0, 0, 0) == 0);
    PrefixSum2D no_cols(std::vector<std::string>(3), '.');
    assert(no_cols.h() == 3 && no_cols.w() == 0);

    Grid<int> g(4, 7);
    int calls = 0;
    PrefixSum2D computed(g.h(), g.w(), [&](int r, int c) {
        assert(r * g.w() + c == calls);
        ++calls;
        g(r, c) = (r + c) % 3;
        return g(r, c) == 1;
    });
    assert(calls == g.size());
    PrefixSum2D counted(g, 1);
    for (int r = 0; r <= g.h(); ++r) {
        for (int c = 0; c <= g.w(); ++c) {
            int expected = 0;
            for (int i = 0; i < r; ++i)
                for (int j = 0; j < c; ++j) expected += g(i, j) == 1;
            assert(computed.sum(0, 0, r, c) == expected);
            assert(counted.sum(0, 0, r, c) == expected);
        }
    }
    black.dump();
}
