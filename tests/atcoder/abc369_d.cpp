#include <algorithm>
#include <iostream>
#include <limits>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    long even = 0, odd = std::numeric_limits<long>::lowest() / 4;
    for (int i = 0; i < n; ++i) {
        long a;
        std::cin >> a;
        // 倒した個数の偶奇で、次に得られる経験値が変わる。
        long next_even = std::max(even, odd + 2 * a);
        long next_odd = std::max(odd, even + a);
        even = next_even;
        odd = next_odd;
    }
    std::cout << std::max(even, odd) << '\n';
}
