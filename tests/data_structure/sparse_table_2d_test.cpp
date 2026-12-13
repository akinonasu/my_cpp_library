#include "data_structure/sparse_table/sparse_table_2d.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <numeric>
#include <random>
#include <sstream>
#include <vector>

int main() {
    SparseMin2D<> empty({});
    assert(empty.height() == 0 && empty.width() == 0 && empty.all_prod() == LONG_MAX);
    SparseMax2D<> neg({{LONG_MIN, -9, -3}, {-1, -5, -7}});
    assert(neg.prod(0, 0, 1, 1) == LONG_MIN && neg.all_prod() == -1);
    SparseMin2D<int> tab({{8, 2, 7}, {3, 4, 5}});
    std::ostringstream out;
    auto old = std::cerr.rdbuf(out.rdbuf());
    tab.dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "[8 2 7]\n[3 4 5]\n");
#else
    assert(out.str().empty());
#endif

    std::mt19937 gen(81);
    for (int h = 1; h <= 12; ++h) {
        for (int w = 0; w <= 12; ++w) {
            std::vector<std::vector<int>> a(h, std::vector<int>(w));
            for (auto& row : a)
                for (auto& x : row) x = gen() % 50;
            SparseMin2D<int> mn(a);
            SparseMax2D<int> mx(a);
            SparseGcd2D<int> gcd(a);
            assert(mn.height() == h && mn.width() == w);
            for (int r = 0; r < h; ++r)
                for (int c = 0; c < w; ++c) assert(mn.get(r, c) == a[r][c]);
            for (int i = 0; i <= h; ++i) {
                for (int j = 0; j <= w; ++j) {
                    for (int k = i; k <= h; ++k) {
                        for (int l = j; l <= w; ++l) {
                            int u = INT_MAX, v = INT_MIN, g = 0;
                            for (int r = i; r < k; ++r) {
                                for (int c = j; c < l; ++c) {
                                    u = std::min(u, a[r][c]);
                                    v = std::max(v, a[r][c]);
                                    g = std::gcd(g, a[r][c]);
                                }
                            }
                            assert(mn.prod(i, j, k, l) == u);
                            assert(mx.prod(i, j, k, l) == v);
                            assert(gcd.prod(i, j, k, l) == g);
                        }
                    }
                }
            }
        }
    }
    std::vector<std::vector<long>> a(257, std::vector<long>(513, LONG_MAX));
    a.back().back() = LONG_MIN;
    SparseMin2D<> large(a);
    assert(large.all_prod() == LONG_MIN && large.prod(0, 0, 256, 513) == LONG_MAX);
}
