#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> last(n + 1, -1);
    long ans = 0;
    for (int i = 0; i < n; ++i) {
        int x;
        std::cin >> x;
        // 区間中の x を最初の出現位置 i だけで数える。
        ans += long(i - last[x]) * (n - i);
        last[x] = i;
    }
    std::cout << ans << '\n';
}
