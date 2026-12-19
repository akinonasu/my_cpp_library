#include "graph/functional_graph.hpp"
#include "graph/dijkstra.hpp"
#include "graph/heavy_light_decomposition.hpp"
#include "graph/warshall_floyd.hpp"

#include <cassert>
#include <vector>

#if defined(LOCAL) && !defined(NDEBUG) && defined(__unix__)
#include <cerrno>
#include <csignal>
#include <string>
#include <string_view>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>

// SIGSEGV ではなく、build() を名指しした assert で止まることを確認する。
template <class F>
void expect_build_assert(F f, std::string_view class_name) {
    int fd[2];
    assert(pipe(fd) == 0);
    pid_t pid = fork();
    assert(pid >= 0);
    if (pid == 0) {
        close(fd[0]);
        assert(dup2(fd[1], STDERR_FILENO) != -1);
        close(fd[1]);
        const rlimit no_core{0, 0};
        assert(setrlimit(RLIMIT_CORE, &no_core) == 0);
        f();
        _exit(0);
    }
    close(fd[1]);
    std::string message;
    char buf[512];
    while (true) {
        ssize_t n = read(fd[0], buf, sizeof(buf));
        if (n == -1 && errno == EINTR) continue;
        assert(n >= 0);
        if (n == 0) break;
        message.append(buf, n);
    }
    close(fd[0]);
    int status;
    while (waitpid(pid, &status, 0) == -1) assert(errno == EINTR);
    assert(WIFSIGNALED(status) && WTERMSIG(status) == SIGABRT);
    assert(message.find(class_name) != std::string::npos && message.find("build()") != std::string::npos);
}

void check_missing_build() {
    FunctionalGraph fg(1);
    fg.add_edge(0, 0);
    expect_build_assert([&] { (void)fg.in_cycle(0); }, "FunctionalGraph");
    expect_build_assert([&] { (void)fg.cycle_length(0); }, "FunctionalGraph");
    expect_build_assert([&] { (void)fg.jump(0, 0); }, "FunctionalGraph");
    expect_build_assert([&] { (void)fg.dist(0, 0); }, "FunctionalGraph");

    Dijkstra<long> d(2);
    d.add_edge(0, 1, 3);
    expect_build_assert([&] { (void)d[1]; }, "Dijkstra");
    expect_build_assert([&] { (void)d.get_dist(1); }, "Dijkstra");
    expect_build_assert([&] { (void)d.get_distances(); }, "Dijkstra");
    expect_build_assert([&] { (void)d.restore_path(1); }, "Dijkstra");
    expect_build_assert([&] { (void)d.restore_edge_path(1); }, "Dijkstra");
    d.build(0);
    d.add_edge(0, 1, 2);
    expect_build_assert([&] { (void)d.reachable(1); }, "Dijkstra");

    HeavyLightDecomposition hld(2);
    hld.add_edge(0, 1);
    auto noop = [](int, int) {};
    expect_build_assert([&] { (void)hld.parent(0); }, "HeavyLightDecomposition");
    expect_build_assert([&] { (void)hld.lca(0, 1); }, "HeavyLightDecomposition");
    expect_build_assert([&] { (void)hld.kth_ancestor(1, -1); }, "HeavyLightDecomposition");
    expect_build_assert([&] { hld.path_query(0, 1, true, noop); }, "HeavyLightDecomposition");
    expect_build_assert([&] { hld.path_non_commutative_query(0, 1, false, noop, noop); }, "HeavyLightDecomposition");
    expect_build_assert([&] { hld.subtree_query(0, true, noop); }, "HeavyLightDecomposition");

    DynamicFloydWarshall<long> fw(2);
    fw.add_edge(0, 1, 3);
    expect_build_assert([&] { (void)fw[0, 1]; }, "DynamicFloydWarshall");
    expect_build_assert([&] { (void)fw.is_reachable(0, 0); }, "DynamicFloydWarshall");
    expect_build_assert([&] { (void)fw.has_negative_cycle(); }, "DynamicFloydWarshall");
    expect_build_assert([&] { (void)fw.get_path(0, 0); }, "DynamicFloydWarshall");
    expect_build_assert([&] { (void)fw.update(0, 1, 3); }, "DynamicFloydWarshall");
}
#endif

int main() {
    FunctionalGraph fg(6);
    const int to[] = {2, 2, 3, 4, 3, 5};
    for (int v = 0; v < 6; ++v) fg.add_edge(v, to[v]);
    fg.build();
    assert(fg.in_deg[0] == 0 && fg.in_deg[1] == 0 && fg.in_deg[5] == 1);
    assert(fg.root[0] == 3 && fg.root[1] == 3);
    assert(!fg.in_cycle(2) && fg.in_cycle(5));
    assert(fg.cycle_length(0) == 2 && fg.cycle_length(5) == 1);
    assert(fg.jump(0, 0) == 0 && fg.jump(0, 3) == 4);
    assert(fg.dist(0, 3) == 2 && fg.dist(1, 5) == -1);

    Dijkstra<long> d(3);
    d.add_edge(0, 1, 3, 7);
    d.build({0});
    assert(d[1] == 3 && !d.reachable(2) && d.get_dist(2) == -1);
    assert(d.restore_path(1) == std::vector<int>({0, 1}));
    assert(d.restore_edge_path(1) == std::vector<int>({7}));
    d.add_edge(1, 2, 2);
    d.build(0);
    assert(d.get_distances() == std::vector<long>({0, 3, 5}));
    d.build(std::vector<int>{});
    assert(d.get_distances() == std::vector<long>({-1, -1, -1}));

    HeavyLightDecomposition hld(3);
    hld.add_edge(0, 1);
    hld.add_edge(1, 2);
    hld.build();
    assert(hld.lca(0, 2) == 0 && hld.dist(0, 2) == 2 && hld.parent(1) == 0);
    hld.build(2);
    assert(hld.lca(0, 2) == 2 && hld.parent(1) == 2 && hld.subtree_size(2) == 3);
    assert(hld.kth_ancestor(0, 2) == 2 && hld.jump(2, 0, 1) == 1);

    DynamicFloydWarshall<long> fw(3);
    fw.add_edge(0, 1, 3, true);
    fw.add_edge(1, 2, 2, true);
    fw.build();
    assert(fw.dist(0, 2) == 5 && !fw.has_negative_cycle());
    assert(fw.get_path(0, 2) == std::vector<int>({0, 1, 2}));
    assert(fw.update(0, 2, 4, true));
    assert(fw.get_path(0, 2) == std::vector<int>({0, 2}));
    DynamicFloydWarshall<long> empty(0);
    empty.build();
    assert(!empty.has_negative_cycle());

#if defined(LOCAL) && !defined(NDEBUG) && defined(__unix__)
    check_missing_build();
#endif
}
