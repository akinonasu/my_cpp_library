#include "math/combination.hpp"
#include "math/modint.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> eligible(n + 1), both(n + 1);
    for (int i = 0; i < n; ++i) {
        int l, r;
        std::cin >> l >> r;
        ++eligible[l];
        --eligible[r + 1];
        // A が k 人なら B は n-k 人。両方に入れる k は [l,r] と [n-r,n-l] の共通部分。
        int lo = std::max(l, n - r), hi = std::min(r, n - l);
        if (lo <= hi) {
            ++both[lo];
            --both[hi + 1];
        }
    }
    for (int k = 1; k < n; ++k) {
        eligible[k] += eligible[k - 1];
        both[k] += both[k - 1];
    }

    Combination<mint> comb(n + 1);
    mint ans = 0;
    for (int k = 1; k < n; ++k) {
        if (eligible[k] + eligible[n - k] - both[k] != n) continue;
        // A にしか入れない人を先に入れ、残りを両方に入れる人から選ぶ。人数が範囲外なら C は 0。
        int only_a = eligible[k] - both[k];
        ans += comb.C(both[k], k - only_a);
    }
    std::cout << ans << '\n';
}
