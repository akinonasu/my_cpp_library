#include "math/convolution/convolution.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> s(n);
    for (int& x : s) std::cin >> x;

    // 係数 k は a+c=k となる順序付きペア数。各 a に対し c は高々 1 つなので法を超えない。
    std::vector<int> present(*std::max_element(s.begin(), s.end()) + 1);
    for (int x : s) present[x] = 1;
    auto pairs = convolution(present, present);

    // 中央を b に固定し、(b,b) を除いて両端の入れ替えをまとめる。
    long ans = 0;
    for (int b : s) ans += (pairs[2 * b] - 1) / 2;
    std::cout << ans << '\n';
}
