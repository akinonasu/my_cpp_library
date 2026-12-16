#include "grid_graph/neighbors.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    int h, w, r, c;
    std::cin >> h >> w >> r >> c;
    --r;
    --c;
    std::vector<std::string> rows(h);
    for (auto& row : rows) std::cin >> row;
    std::string moves;
    std::cin >> moves;

    int houses = 0;
    for (char ch : moves) {
        // 外周はすべて壁なので、移動先が盤外になることはない。
        int d = dir_index(ch);
        int nr = r + dr4[d], nc = c + dc4[d];
        if (rows[nr][nc] == '#') continue;
        r = nr;
        c = nc;
        if (rows[r][c] == '@') {
            ++houses;
            rows[r][c] = '.';  // 再訪しても数えない。
        }
    }
    std::cout << r + 1 << ' ' << c + 1 << ' ' << houses << '\n';
}
