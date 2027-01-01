// ABC491向け独自練習問題（公式問題の解答ではありません）。
// Source: https://github.com/akinonasu/my_cpp_library/blob/main/math/predictions/abc491/pair_waiting/solution.cpp
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<int> last(n + 1), odd(n + 1);
    long ans = 0;
    for (int i = 1; i <= n; ++i) {
        int c;
        std::cin >> c;
        if (last[c] != 0) {
            ans += long(i - last[c]) * odd[c] * (n - i + 1);
        }
        // [L, i] に所属 c の人が奇数人含まれる左端 L の個数。
        odd[c] = i - odd[c];
        last[c] = i;
    }
    std::cout << ans << '\n';
}
