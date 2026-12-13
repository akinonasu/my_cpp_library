#include "graph/constraints/two_sat.hpp"
#include <cassert>
#include <random>
#include <utility>
#include <vector>

using Clause = std::pair<int, int>;  // 2*i+f は x[i] == f

void check(int n, const std::vector<Clause>& clauses) {
    TwoSat sat(n);
    for (auto [a, b] : clauses) sat.add_clause(a / 2, a & 1, b / 2, b & 1);
    bool found = false;
    for (int mask = 0; mask < (1 << n); ++mask) {
        auto holds = [&](int a) { return ((mask >> (a / 2)) & 1) == (a & 1); };
        bool ok = true;
        for (auto [a, b] : clauses) {
            if (!holds(a) && !holds(b)) {
                ok = false;
                break;
            }
        }
        if (ok) {
            found = true;
            break;
        }
    }
    for (int rep = 0; rep < 2; ++rep) {
        assert(sat.satisfiable() == found);
        if (!found) continue;
        const auto& x = sat.answer();
        assert(int(x.size()) == n);
        for (auto [a, b] : clauses)
            assert(x[a / 2] == (a & 1) || x[b / 2] == (b & 1));
    }
}

int main() {
    check(0, {});
    TwoSat sat(1);
    sat.add_clause(0, true, 0, true);
    assert(sat.satisfiable() && sat.answer()[0]);
    sat.dump();
    sat.add_clause(0, false, 0, false);
    assert(!sat.satisfiable());

    std::vector<Clause> all;
    for (int a = 0; a < 4; ++a)
        for (int b = a; b < 4; ++b) all.emplace_back(a, b);
    for (int mask = 0; mask < (1 << int(all.size())); ++mask) {
        std::vector<Clause> clauses;
        for (int i = 0; i < int(all.size()); ++i)
            if ((mask >> i) & 1) clauses.push_back(all[i]);
        check(2, clauses);
    }

    std::mt19937 rng(1729);
    for (int i = 0; i < 3000; ++i) {
        int n = 1 + int(rng() % 8), m = int(rng() % 28);
        std::vector<Clause> clauses;
        for (int j = 0; j < m; ++j) clauses.emplace_back(rng() % (2 * n), rng() % (2 * n));
        check(n, clauses);
    }

    constexpr int n = 200000;
    TwoSat chain(n);
    for (int i = 1; i < n; ++i) chain.add_clause(i - 1, false, i, true);
    chain.add_clause(0, true, 0, true);
    assert(chain.satisfiable());
    for (bool x : chain.answer()) assert(x);
    chain.add_clause(n - 1, false, n - 1, false);
    assert(!chain.satisfiable());
}
