#include "string/kmp.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, w;
    std::cin >> n >> w;
    auto read_differences = [](int length) {
        int prev;
        std::cin >> prev;
        std::vector<int> diff(length - 1);
        for (int& d : diff) {
            int h;
            std::cin >> h;
            d = h - prev;
            prev = h;
        }
        return diff;
    };
    auto wall = read_differences(n);
    auto elephant = read_differences(w);
    // 高さを一律にずらして一致する条件は、隣接する高さの差がすべて一致すること。
    // w=1 でも空の差分列は n 箇所に一致するので、特別扱いは不要。
    std::cout << kmp_search(wall, elephant).size() << '\n';
}
