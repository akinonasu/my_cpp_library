#include "math/convolution/convolution.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// 符号を除き、16 進の各桁を下の位から並べる。
std::vector<int> digits(const std::string& s) {
    std::vector<int> a;
    a.reserve(s.size());
    for (int i = int(s.size()) - 1; i >= 0 && s[i] != '-'; --i) {
        a.push_back(s[i] <= '9' ? s[i] - '0' : s[i] - 'A' + 10);
    }
    return a;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::cin >> t;
    while (t--) {
        std::string a, b;
        std::cin >> a >> b;
        if (a == "0" || b == "0" || a == "-0" || b == "-0") {
            std::cout << "0\n";
            continue;
        }

        // 各係数は 15² × 1,600,000 < 998244353、変換長は最大 2^22。法 1 個で足りる。
        auto c = convolution(digits(a), digits(b));
        constexpr char hex[] = "0123456789ABCDEF";
        std::string ans;
        ans.reserve(c.size() + 2);
        int carry = 0;
        for (int x : c) {
            carry += x;
            ans.push_back(hex[carry % 16]);
            carry /= 16;
        }
        if (carry) ans.push_back(hex[carry]);
        if ((a[0] == '-') != (b[0] == '-')) ans.push_back('-');
        std::reverse(ans.begin(), ans.end());
        std::cout << ans << '\n';
    }
}
