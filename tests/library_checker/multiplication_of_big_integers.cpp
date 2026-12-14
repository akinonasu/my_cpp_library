#include "math/convolution/convolution.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// 符号を除き、1 の位から順に並べる。
std::vector<int> digits(const std::string& s) {
    std::vector<int> a;
    a.reserve(s.size());
    for (int i = int(s.size()) - 1; i >= 0 && s[i] != '-'; --i) a.push_back(s[i] - '0');
    return a;
}

// 各係数は 9² × 2,000,000 < 998244353、結果の長さは 2^23 以下。法 1 個で正確な積が得られる。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::cin >> t;
    while (t--) {
        std::string a, b;
        std::cin >> a >> b;
        auto c = convolution(digits(a), digits(b));
        std::string ans;
        ans.reserve(c.size() + 2);
        int carry = 0;
        for (int x : c) {
            carry += x;
            ans.push_back(char('0' + carry % 10));
            carry /= 10;
        }
        if (carry) ans.push_back(char('0' + carry));
        while (ans.size() > 1 && ans.back() == '0') ans.pop_back();
        if (ans != "0" && (a[0] == '-') != (b[0] == '-')) ans.push_back('-');
        std::reverse(ans.begin(), ans.end());
        std::cout << ans << '\n';
    }
}
