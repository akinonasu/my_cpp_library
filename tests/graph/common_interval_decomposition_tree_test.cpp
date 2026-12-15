#include "graph/common_interval_decomposition_tree.hpp"

#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

void check(const std::vector<int>& p) {
    int n = int(p.size());
    auto tree = common_interval_decomposition_tree(p);
    // 定義から全共通区間を列挙し、部分的に重なる区間を持つものを除く。
    std::vector<std::vector<bool>> common(n, std::vector<bool>(n + 1));
    std::vector<std::pair<int, int>> intervals;
    for (int l = 0; l < n; ++l) {
        for (int r = n; r > l; --r) {
            auto [lo, hi] = std::minmax_element(p.begin() + l, p.begin() + r);
            if (*hi - *lo + 1 == r - l) {
                common[l][r] = true;
                intervals.emplace_back(l, r);
            }
        }
    }
    std::vector<std::pair<int, int>> strong;
    for (auto [l, r] : intervals) {
        bool ok = true;
        for (auto [a, b] : intervals) {
            if ((l < a && a < r && r < b) || (a < l && l < b && b < r)) ok = false;
        }
        if (ok) strong.emplace_back(l, r);
    }
    assert(tree.size() == strong.size());
    int m = int(tree.size());
    std::vector<std::vector<int>> children(m);
    for (int i = 0; i < m; ++i) {
        auto [l, r] = strong[i];
        assert(tree[i].l == l && tree[i].r == r);
        int parent = i - 1;
        while (parent >= 0 && strong[parent].second < r) --parent;
        assert(tree[i].parent == parent);
        if (parent >= 0) children[parent].push_back(i);
    }
    // 連続する子の和を全通り調べる。葉では常に真。
    for (int i = 0; i < m; ++i) {
        bool linear = true;
        for (int a : children[i]) {
            for (int b : children[i]) {
                if (a <= b && !common[strong[a].first][strong[b].second]) linear = false;
            }
        }
        assert(tree[i].linear == linear);
    }
}

int main() {
    for (int n = 0; n <= 8; ++n) {
        std::vector<int> p(n);
        std::iota(p.begin(), p.end(), 0);
        do {
            check(p);
        } while (std::next_permutation(p.begin(), p.end()));
    }
    std::mt19937 rng(148);
    for (int t = 0; t < 500; ++t) {
        std::vector<int> p(30);
        std::iota(p.begin(), p.end(), 0);
        if (t % 2 == 0) {
            std::shuffle(p.begin(), p.end(), rng);
        } else {
            for (int i = 0; i < 30; i += 5) std::shuffle(p.begin() + i, p.begin() + i + 5, rng);
        }
        check(p);
    }

    // 最小値と最大値を交互に末尾へ追加し、深さ n-1 の二分木を作る。
    constexpr int n = 500000;
    std::vector<int> p(n);
    int lo = 0, hi = n;
    for (int i = n - 1; i >= 0; --i) p[i] = i % 2 == 0 ? --hi : lo++;
    auto tree = common_interval_decomposition_tree(p);
    assert(int(tree.size()) == 2 * n - 1);
    for (int i = 0; i < n; ++i) {
        auto v = tree[i];
        assert(v.l == 0 && v.r == n - i && v.parent == i - 1 && v.linear);
        if (i == 0) continue;
        auto leaf = tree[n - 1 + i];
        assert(leaf.l == i && leaf.r == i + 1 && leaf.parent == n - i - 1 && leaf.linear);
    }
}
