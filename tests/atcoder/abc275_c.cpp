#include "geometry/geometry.hpp"

#include <iostream>
#include <set>
#include <string>

int main() {
    std::set<Point> pawns;
    for (int r = 0; r < 9; ++r) {
        std::string row;
        std::cin >> row;
        for (int c = 0; c < 9; ++c) {
            if (row[c] == '#') pawns.emplace(r, c);
        }
    }

    // 有向辺 a → b を 90 度回したベクトルを足すと、残り 2 頂点を求められる。
    int count = 0;
    for (auto a : pawns) {
        for (auto b : pawns) {
            if (a == b) continue;
            Point d = b - a;
            Point shift(-d.y, d.x);
            if (pawns.contains(a + shift) && pawns.contains(b + shift)) ++count;
        }
    }
    // 回す向きを固定したので、各正方形は 4 辺から 1 回ずつ数えられる。
    std::cout << count / 4 << '\n';
}
