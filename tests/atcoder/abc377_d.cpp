#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::vector<int> stop(m + 1);
    for (int i = 0; i < n; ++i) {
        int l, r;
        std::cin >> l >> r;
        stop[r] = std::max(stop[r], l);
    }
    int bad = 0;
    long ans = 0;
    for (int r = 1; r <= m; ++r) {
        // 右端 r までに終了した禁止区間を含まない左端は (bad, r]。
        bad = std::max(bad, stop[r]);
        ans += r - bad;
    }
    std::cout << ans << '\n';
}
