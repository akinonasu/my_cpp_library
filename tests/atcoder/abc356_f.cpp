#include "data_structure/ordered_set/gap_components.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    long k;
    std::cin >> q >> k;
    std::vector<int> type(q);
    std::vector<long> x(q);
    for (int i = 0; i < q; ++i) std::cin >> type[i] >> x[i];

    GapComponents points(x);
    for (int i = 0; i < q; ++i) {
        if (type[i] == 1) {
            if (!points.insert(x[i])) points.erase(x[i]);
        } else {
            std::cout << points.component(x[i], k).size << '\n';
        }
    }
}
