#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> a(n), next(n + 1, n), stop(n), last(n + 1, -1);
    for (int& x : a) std::cin >> x;
    for (int i = n - 1; i >= 0; --i) {
        int x = a[i];
        stop[i] = next[x - 1];
        next[x] = i;
    }
    long ans = 0;
    for (int i = 0; i < n; ++i) {
        int x = a[i];
        // 値の連続塊の始点 x があり、x-1 はない区間を数える。
        // x の代表を最初の出現 i に固定して重複を消す。
        ans += long(i - std::max(last[x], last[x - 1])) * (stop[i] - i);
        last[x] = i;
    }
    std::cout << ans << '\n';
}
