#include "data_structure/interval/interval_set.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int h, w, q;
    std::cin >> h >> w >> q;
    std::vector<IntervalSet<int>> rows(h), cols(w);
    long remaining = long(h) * w;
    auto remove = [&](int r, int c) {
        rows[r].insert(c);
        cols[c].insert(r);
        --remaining;
    };
    for (int i = 0; i < q; ++i) {
        int r, c;
        std::cin >> r >> c;
        --r;
        --c;
        auto [gone, horizontal] = rows[r].find(c);
        if (!gone) {
            remove(r, c);
            continue;
        }
        auto [top, bottom] = cols[c].find(r).second;
        auto [left, right] = horizontal;
        if (top > 0) remove(top - 1, c);
        if (bottom < h) remove(bottom, c);
        if (left > 0) remove(r, left - 1);
        if (right < w) remove(r, right);
    }
    std::cout << remaining << '\n';
}
