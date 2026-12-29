#include "graph/parent_tree.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <vector>

using Graph = std::vector<std::vector<int>>;

#if defined(LOCAL) && !defined(NDEBUG) && defined(__unix__)
#include <cerrno>
#include <csignal>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>

void expect_invalid(const Graph& g, int root = 0) {
    pid_t child = fork();
    assert(child >= 0);
    if (child == 0) {
        close(STDERR_FILENO);
        const rlimit no_core{0, 0};
        if (setrlimit(RLIMIT_CORE, &no_core) == -1) _exit(1);
        (void)Tree::from_graph(g, root);
        _exit(0);
    }
    int status;
    while (waitpid(child, &status, 0) == -1) assert(errno == EINTR);
    assert(WIFSIGNALED(status) && WTERMSIG(status) == SIGABRT);
}
#endif

int main() {
    assert(Tree::from_graph(Graph(1)).parent(0) == -1);
    assert(Tree(Graph(1)).parent(0) == -1);
    assert(Tree({-1}).parent(0) == -1);
    assert(Tree({0}).parent(0) == -1);
    assert(Tree::from_graph({{1}, {0}}).parent(1) == 0);
    // 親配列からは今まで通り空の森、複数の根を持つ森も構築できる。
    assert(Tree(std::vector<int>{}).size() == 0);
    assert(Tree({-1, 0, 2}).dist(1, 2) == -1);

    std::mt19937 rng(267);
    for (int n = 1; n <= 20; ++n) {
        for (int rep = 0; rep < 5; ++rep) {
            Graph g(n);
            std::vector<int> parent(n, -1);
            for (int v = 1; v < n; ++v) {
                int p = int(rng() % v);
                parent[v] = p;
                g[p].push_back(v);
                g[v].push_back(p);
            }
            for (auto& adj : g) std::shuffle(adj.begin(), adj.end(), rng);
            for (int root = 0; root < n; ++root) {
                // 元の親配列の root→0 の経路だけ逆転させ、隣接リストの探索と独立に期待値を作る。
                auto expected = parent;
                for (int v = root, prev = -1; v != -1; v = parent[v]) {
                    expected[v] = prev;
                    prev = v;
                }
                const Tree ref(expected);
                const auto tree = Tree::from_graph(g, root);
                const Tree direct(g, root);
                assert(tree.size() == n && tree.roots() == std::vector<int>{root});
                for (int v = 0; v < n; ++v) {
                    assert(direct.parent(v) == expected[v]);
                    if (v != root) {
                        assert(direct.edge_to_child(v, expected[v]) == v);
                        assert(direct.edge_to_child(expected[v], v) == v);
                    }
                    assert(direct.subtree_range(v) == tree.subtree_range(v));
                    assert(tree.parent(v) == expected[v] && tree.depth(v) == ref.depth(v));
                    assert(tree.subtree_range(v) == ref.subtree_range(v));
                    for (int u = 0; u < n; ++u) {
                        assert(tree.lca(v, u) == ref.lca(v, u));
                        assert(tree.dist(v, u) == ref.dist(v, u));
                    }
                }
            }
        }
    }

    constexpr int n = 200000;
    Graph path(n);
    for (int v = 1; v < n; ++v) {
        path[v - 1].push_back(v);
        path[v].push_back(v - 1);
    }
    const auto tree = Tree::from_graph(path, n - 1);
    assert(tree.depth(0) == n - 1 && tree.jump(0, n - 1, n - 1) == n - 1);

#if defined(LOCAL) && !defined(NDEBUG) && defined(__unix__)
    expect_invalid({});
    expect_invalid({{}}, -1);
    expect_invalid({{}}, 1);
    expect_invalid({{-1}});
    expect_invalid({{1}});
    expect_invalid({{}, {}});                 // 非連結
    expect_invalid({{0}});                    // 自己ループ
    expect_invalid({{1, 2}, {0, 2}, {0, 1}}); // 閉路
    expect_invalid({{1, 1}, {0, 0}});         // 多重辺
    expect_invalid({{1}, {}});                // 逆辺の欠落
    expect_invalid({{1, 2}, {0, 0}, {}});     // 辺の総数は正しいが逆辺が重複・欠落
#endif
}
