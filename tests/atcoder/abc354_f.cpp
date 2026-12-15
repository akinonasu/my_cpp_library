#include "algorithm/lis.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        int n;
        std::cin >> n;
        std::vector<int> a(n);
        for (int& x : a) std::cin >> x;

        // 1 本だけを復元するのではなく、いずれかの狭義 LIS に使える位置をすべて拾う。
        auto keep = lis_in_any(a);
        std::vector<int> ans;
        for (int i = 0; i < n; ++i) {
            if (keep[i]) ans.push_back(i + 1);
        }
        std::cout << ans.size() << '\n';
        for (int i = 0; i < int(ans.size()); ++i) {
            if (i > 0) std::cout << ' ';
            std::cout << ans[i];
        }
        std::cout << '\n';
    }
}
