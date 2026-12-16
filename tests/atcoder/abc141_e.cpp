#include "string/z_algorithm.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <string_view>

int main() {
    int n;
    std::string s;
    std::cin >> n >> s;

    int ans = 0;
    for (int i = 0; i < n; ++i) {
        // i と i+d からの一致は z[d] 文字。重ならないよう長さを d 以下に制限する。
        auto z = z_algorithm(std::string_view(s).substr(i));
        for (int d = 1; i + d < n; ++d) ans = std::max(ans, std::min(d, z[d]));
    }
    std::cout << ans << '\n';
}
