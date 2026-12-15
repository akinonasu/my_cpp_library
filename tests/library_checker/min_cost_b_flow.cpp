#include "graph/min_cost_b_flow.hpp"
#include <iostream>
#include <vector>
#include "utility/output.hpp"

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<long> b(n);
    for (auto& x : b) std::cin >> x;
    std::vector<MinCostBFlowEdge> edges(m);
    for (auto& [u, v, l, r, c] : edges) std::cin >> u >> v >> l >> r >> c;

    auto [ok, ans] = min_cost_b_flow(b, edges);
    if (!ok) {
        out("infeasible");
        return 0;
    }
    out(ans.cost);
    out_lines(ans.potential);
    out_lines(ans.flow);
}
