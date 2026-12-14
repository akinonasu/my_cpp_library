#include "math/stern_brocot_tree.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

// 分子・分母が正のまま同じ方向に進める回数を、互除法でまとめて求める。
std::vector<std::pair<char, long>> read_path() {
    long a, b;
    std::cin >> a >> b;
    std::vector<std::pair<char, long>> path;
    while (a != b) {
        if (a < b) {
            long k = (b - 1) / a;
            path.emplace_back('L', k);
            b -= k * a;
        } else {
            long k = (a - 1) / b;
            path.emplace_back('R', k);
            a -= k * b;
        }
    }
    return path;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        std::string query;
        std::cin >> query;
        SternBrocotTree tree;
        auto step = [&](char dir, long k) {
            if (dir == 'L')
                tree.go_left(k);
            else
                tree.go_right(k);
        };
        if (query == "ENCODE_PATH") {
            auto path = read_path();
            std::cout << path.size();
            for (auto [dir, k] : path) std::cout << ' ' << dir << ' ' << k;
            std::cout << '\n';
            continue;
        }
        if (query == "DECODE_PATH") {
            int n;
            std::cin >> n;
            while (n--) {
                char dir;
                long k;
                std::cin >> dir >> k;
                step(dir, k);
            }
        } else if (query == "LCA") {
            // 連長が違う区間は、短い方の末尾までが共通接頭辞。
            auto x = read_path();
            auto y = read_path();
            for (int i = 0; i < int(std::min(x.size(), y.size())); ++i) {
                if (x[i].first != y[i].first) break;
                step(x[i].first, std::min(x[i].second, y[i].second));
                if (x[i].second != y[i].second) break;
            }
        } else if (query == "ANCESTOR") {
            long depth;
            std::cin >> depth;
            for (auto [dir, k] : read_path()) {
                long take = std::min(depth, k);
                step(dir, take);
                depth -= take;
                if (depth == 0) break;
            }
            if (depth > 0) {
                std::cout << -1 << '\n';
                continue;
            }
        } else {
            for (auto [dir, k] : read_path()) step(dir, k);
            auto [a, b] = tree.lower();
            auto [c, d] = tree.upper();
            std::cout << a << ' ' << b << ' ' << c << ' ' << d << '\n';
            continue;
        }
        auto [a, b] = tree.value();
        std::cout << a << ' ' << b << '\n';
    }
}
