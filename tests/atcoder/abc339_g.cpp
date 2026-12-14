#include "data_structure/wavelet_matrix.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& v : a) std::cin >> v;
    WaveletMatrix<int> wm(a);

    int q;
    std::cin >> q;
    long ans = 0;
    while (q--) {
        long alpha, beta, gamma;
        std::cin >> alpha >> beta >> gamma;
        // 直前の答えで復号してから、区間を 0 始まりの半開区間に直す。
        int l = int(alpha ^ ans) - 1;
        int r = int(beta ^ ans);
        int x = int(gamma ^ ans);
        // 値をそのまま重みに使う。X 以下は X+1 未満（X は最大 10^9）。
        ans = wm.sum_less(l, r, x + 1);
        std::cout << ans << '\n';
    }
}
