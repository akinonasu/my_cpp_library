#include "string/rolling_hash.hpp"

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::string t;
    std::cin >> n >> t;
    std::string rev(t.rbegin(), t.rend());
    RollingHash forward(t), backward(rev);
    for (int i = 0; i <= n; ++i) {
        // [i, i+n) を除いた残りのハッシュを連結し、除いた部分の反転と比べる。
        long rest = forward.concat(forward.get(0, i), forward.get(i + n, 2 * n), n - i);
        if (rest != backward.get(n - i, 2 * n - i)) continue;

        // 衝突で誤答しないよう、候補だけを実際の文字列で照合する。
        std::string s = t.substr(0, i) + t.substr(i + n);
        if (rev.compare(n - i, n, s) != 0) continue;
        std::cout << s << '\n' << i << '\n';
        return 0;
    }
    std::cout << -1 << '\n';
}
