#include "math/matrix.hpp"
#include "math/modint.hpp"
#include "math/sparse_matrix_det.hpp"

#include <cassert>
#include <random>
#include <utility>
#include <vector>

template <class T>
using Rows = std::vector<std::vector<std::pair<int, T>>>;

int main() {
    std::mt19937_64 rng(1729);
    auto check = [&](const Rows<mint>& a) {
        int n = int(a.size());
        Matrix<mint> b(n, n);
        for (int i = 0; i < n; ++i)
            for (auto [j, x] : a[i]) b[i][j] += x;
        for (int trial = 0; trial < 5; ++trial) {
            auto [ok, det] = try_sparse_matrix_det(a, rng);
            if (!ok) continue;
            assert(det == b.det());
            return;
        }
        assert(false);
    };
    check({});
    check({{}});
    check({{{0, -3}}});
    check({{{0, 2}, {0, -2}}});
    check({{{1, 3}}, {{0, 4}}});
    check({{{0, 1}}, {{0, 1}}});
    check({{{0, 1}, {1, 3}}, {{0, 2}, {1, 6}}});
    for (int n = 1; n <= 20; ++n) {
        for (int trial = 0; trial < 100; ++trial) {
            Rows<mint> a(n);
            for (int i = 0; i < n; ++i) {
                a[i].emplace_back(i, 1);
                for (int j = 0; j < n; ++j)
                    if (rng() % 4 == 0) a[i].emplace_back(j, int(rng() % 11) - 5);
            }
            if (n > 1 && trial % 3 == 0) a[1] = a[0];
            check(a);
        }
    }
    // F_2 上の単位行列では対角変換が恒等変換。次数は高々 1 なので 0 と誤判定してはいけない。
    Rows<StaticModInt<2>> id{{{0, 1}}, {{1, 1}}};
    assert(!try_sparse_matrix_det(id, rng).first);
}
