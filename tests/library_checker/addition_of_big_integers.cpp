#include <algorithm>
#include <iostream>
#include <string>
#include <string_view>
#include <utility>

// 符号付き十進整数の和を、桁数に対して線形時間で求める。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::cin >> t;
    while (t--) {
        std::string x, y;
        std::cin >> x >> y;
        bool neg = x[0] == '-', other_neg = y[0] == '-';
        std::string_view a(x), b(y);
        if (neg) a.remove_prefix(1);
        if (other_neg) b.remove_prefix(1);

        // 絶対値の大きい方を a にする。異符号なら |a| - |b| を計算する。
        if (a.size() < b.size() || (a.size() == b.size() && a < b)) {
            std::swap(a, b);
            std::swap(neg, other_neg);
        }
        int sign = neg == other_neg ? 1 : -1;
        std::string ans;
        ans.reserve(a.size() + 2);
        int carry = 0;
        for (int i = int(a.size()) - 1, j = int(b.size()) - 1; i >= 0; --i, --j) {
            int v = carry + (a[i] - '0');
            if (j >= 0) v += sign * (b[j] - '0');
            carry = (v >= 10) - (v < 0);
            ans.push_back(char('0' + v - 10 * carry));
        }
        if (carry) ans.push_back('1');
        while (ans.size() > 1 && ans.back() == '0') ans.pop_back();
        if (neg && ans != "0") ans.push_back('-');
        std::reverse(ans.begin(), ans.end());
        std::cout << ans << '\n';
    }
}
