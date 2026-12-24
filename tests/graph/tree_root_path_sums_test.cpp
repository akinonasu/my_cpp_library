#include "graph/parent_tree.hpp"
#include "math/modint.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <utility>
#include <vector>

template <class T>
void check(const std::vector<int>& parent, const std::vector<T>& values, bool self_is_root = true) {
    const Tree tree(parent, self_is_root);
    auto expected = values;
    // 独立に元の親配列をたどる。頂点番号順に集計してはいけない場合も含む。
    for (int v = 0; v < int(parent.size()); ++v) {
        for (int p = v; parent[p] != -1 && (!self_is_root || parent[p] != p); p = parent[p]) {
            expected[v] += values[parent[p]];
        }
    }
    auto copy = values;
    const auto got = tree.root_path_sums(copy);
    assert(got == expected && copy == values);
}

struct AddOnly {
    long value;
    explicit AddOnly(long value) : value(value) {}
    void operator+=(const AddOnly& other) { value += other.value; }
    bool operator==(const AddOnly&) const = default;
};

int main() {
    assert(Tree{}.root_path_sums(std::vector<long>{}).empty());
    check(std::vector<int>{}, std::vector<long>{});
    check({-1}, std::vector<long>{-7}, false);
    check({0}, std::vector<long>{-7});

    // 根が 0 番以外に複数ある森。自己親と -1 の根を混在させる。
    const std::vector<int> parent{2, 3, 2, 4, -1, 2, -1};
    check(parent, std::vector<long>{3, -4, 5, 6, -7, 8, 9});
    check(parent, std::vector<mint>{3, -4, 5, 6, -7, 8, 9});
    check(parent, std::vector<AddOnly>{AddOnly(3), AddOnly(-4), AddOnly(5),
              AddOnly(6), AddOnly(-7), AddOnly(8), AddOnly(9)});

    const auto tree = Tree::from_graph({{1}, {0, 2, 3}, {1}, {1}}, 3);
    assert((tree.root_path_sums(std::vector<long>{4, -3, 10, 2}) == std::vector<long>{3, -1, 9, 2}));
    assert(tree.parent(3) == -1 && tree.depth(0) == 2 && tree.size() == 4);

    std::mt19937_64 rng(479);
    for (int trial = 0; trial < 1000; ++trial) {
        int n = int(rng() % 101);
        std::vector<int> labels(n), par(n, -1);
        std::vector<long> values(n);
        for (int i = 0; i < n; ++i) labels[i] = i;
        std::shuffle(labels.begin(), labels.end(), rng);
        bool self_is_root = trial % 2 == 0;
        for (int i = 0; i < n; ++i) {
            int u = labels[i];
            if (i > 0 && rng() % 5 != 0) {
                par[u] = labels[rng() % i];
            } else if (self_is_root && rng() % 2) {
                par[u] = u;
            }
            values[u] = long(rng() % 2000000000001L) - 1000000000000L;
        }
        check(par, values, self_is_root);
    }

    // 最大規模・長い根パス・long が必要な和。値渡しの移動ではバッファを維持する。
    constexpr int n = 200000;
    std::vector<int> par(n, -1);
    for (int v = 0; v < n - 1; ++v) par[v] = v + 1;
    const Tree path(par);
    constexpr long weight = 1000000000000L;
    std::vector<long> values(n, weight);
    const long* data = values.data();
    const auto sum = path.root_path_sums(std::move(values));
    assert(sum.data() == data);
    for (int v = 0; v < n; ++v) assert(sum[v] == long(n - v) * weight);
}
