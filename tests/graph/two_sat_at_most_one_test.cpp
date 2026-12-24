#include "graph/two_sat.hpp"

#include <cassert>
#include <random>
#include <utility>
#include <vector>

#if defined(LOCAL) && !defined(NDEBUG) && defined(__unix__)
#include <cerrno>
#include <csignal>
#include <cstdio>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

using Condition = std::pair<int, bool>;
using Group = std::vector<Condition>;
using Clause = std::pair<Condition, Condition>;

bool holds(int mask, Condition c) { return ((mask >> c.first) & 1) == c.second; }

bool oracle(int mask, const std::vector<Group>& groups, const std::vector<Clause>& clauses) {
    for (const auto& group : groups) {
        int count = 0;
        for (auto c : group) count += holds(mask, c);
        if (count > 1) return false;
    }
    for (auto [a, b] : clauses)
        if (!holds(mask, a) && !holds(mask, b)) return false;
    return true;
}

void check(TwoSat& sat, int n, const std::vector<Group>& groups, const std::vector<Clause>& clauses) {
    bool found = false;
    for (int mask = 0; mask < (1 << n); ++mask) found |= oracle(mask, groups, clauses);
    for (int rep = 0; rep < 2; ++rep) {
        assert(sat.satisfiable() == found);
        if (!found) continue;
        const auto& x = sat.answer();
        assert(int(x.size()) == n);
        int mask = 0;
        for (int i = 0; i < n; ++i) mask |= int(x[i]) << i;
        assert(oracle(mask, groups, clauses));
    }
}

// 全ての公開変数を固定して、補助変数の存在による充足判定を直接照合する。
void check_fixed(int n, const Group& group) {
    for (int mask = 0; mask < (1 << n); ++mask) {
        TwoSat sat(n);
        sat.add_at_most_one(group);
        for (int i = 0; i < n; ++i) sat.add_clause(i, (mask >> i) & 1, i, (mask >> i) & 1);
        int count = 0;
        for (auto c : group) count += holds(mask, c);
        assert(sat.satisfiable() == (count <= 1));
        if (count > 1) continue;
        assert(int(sat.answer().size()) == n);
        for (int i = 0; i < n; ++i) assert(sat.answer()[i] == bool((mask >> i) & 1));
    }
}

#if defined(LOCAL) && !defined(NDEBUG) && defined(__unix__)
template <class F>
void expect_assert(F f) {
    pid_t pid = fork();
    assert(pid >= 0);
    if (pid == 0) {
        const rlimit no_core{0, 0};
        assert(setrlimit(RLIMIT_CORE, &no_core) == 0);
        assert(std::freopen("/dev/null", "w", stderr) != nullptr);
        f();
        _exit(0);
    }
    int status;
    while (waitpid(pid, &status, 0) == -1) assert(errno == EINTR);
    assert(WIFSIGNALED(status) && WTERMSIG(status) == SIGABRT);
}
#endif

int main() {
    {
        TwoSat sat(0);
        assert(sat.satisfiable());
        sat.add_at_most_one({});
        assert(sat.answer().empty());
    }
    {
        TwoSat sat(3);
        sat.add_clause(0, true, 0, true);
        assert(sat.satisfiable());
        auto before = sat.answer();
        sat.add_at_most_one({});
        sat.add_at_most_one({{0, false}});
        assert(sat.answer() == before);
        sat.add_at_most_one({{0, true}, {1, false}, {2, true}});
        assert(sat.satisfiable());
        assert((sat.answer() == std::vector<bool>{true, true, false}));
        sat.add_clause(2, true, 2, true);
        assert(!sat.satisfiable());
    }
    {
        // 同じリテラルは位置ごとに数え、正負が揃えば他の条件は偽に固定される。
        TwoSat sat(3);
        sat.add_at_most_one({{0, true}, {0, false}, {1, true}, {2, true}, {1, true}});
        assert(sat.satisfiable());
        assert(sat.answer().size() == 3 && !sat.answer()[1] && !sat.answer()[2]);
        sat.dump();
        sat.add_at_most_one({{0, true}, {0, true}});
        assert(sat.satisfiable() && !sat.answer()[0]);
        sat.add_clause(0, true, 0, true);
        assert(!sat.satisfiable());
    }

    // 変数 1〜3 個、長さ 0〜5 の全条件列と、変数 1〜2 個、長さ 6 の全条件列。
    for (int n = 1; n <= 3; ++n) {
        int radix = 2 * n, limit = 1;
        for (int k = 0; k <= (n <= 2 ? 6 : 5); ++k, limit *= radix) {
            for (int code = 0; code < limit; ++code) {
                Group group;
                int value = code;
                for (int i = 0; i < k; ++i, value /= radix) {
                    int lit = value % radix;
                    group.emplace_back(lit / 2, bool(lit & 1));
                }
                check_fixed(n, group);
            }
        }
    }

    std::mt19937 rng(210);
    for (int rep = 0; rep < 2500; ++rep) {
        int n = 1 + int(rng() % 8);
        auto condition = [&]() { return Condition{int(rng() % n), bool(rng() & 1)}; };
        TwoSat sat(n);
        std::vector<Group> groups;
        std::vector<Clause> clauses;
        // 問い合わせのたびに、通常の節と高々 1 条件を交互に追加する。
        for (int step = 0; step < 8; ++step) {
            if (rng() & 1) {
                int k = int(rng() % 15);
                Group group(k);
                for (auto& c : group) c = condition();
                sat.add_at_most_one(group);
                groups.push_back(group);
            } else {
                auto a = condition(), b = condition();
                sat.add_clause(a.first, a.second, b.first, b.second);
                clauses.emplace_back(a, b);
            }
            check(sat, n, groups, clauses);
        }
    }

    {
        // 巨大な高々 1 条件と、補助変数追加後の公開変数への節の追加。
        constexpr int n = 200000;
        TwoSat sat(n);
        Group group;
        group.reserve(n);
        for (int i = 0; i < n; ++i) group.emplace_back(i, true);
        sat.add_at_most_one(group);
        sat.add_clause(n - 1, true, n - 1, true);
        assert(sat.satisfiable());
        assert(int(sat.answer().size()) == n);
        for (int i = 0; i < n; ++i) assert(sat.answer()[i] == (i == n - 1));
        sat.add_clause(0, true, 0, true);
        assert(!sat.satisfiable());
    }

#if defined(LOCAL) && !defined(NDEBUG) && defined(__unix__)
    {
        TwoSat sat(2);
        sat.add_at_most_one({{0, true}, {0, true}, {0, true}, {0, true}, {0, true}});
        assert(sat.satisfiable());
        expect_assert([&] { sat.add_clause(2, true, 0, false); });  // 内部の補助変数は公開 ID ではない。
        expect_assert([&] { sat.add_at_most_one({{2, false}}); });
        expect_assert([&] { sat.add_at_most_one({{-1, false}}); });
        sat.add_at_most_one({{0, true}, {1, true}});
        expect_assert([&] { (void)sat.answer(); });  // 再判定前の answer は無効。
        assert(sat.satisfiable());
    }
#endif
}
