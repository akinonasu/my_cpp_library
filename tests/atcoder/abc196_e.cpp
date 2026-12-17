#include "data_structure/add_clamp.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    // 入力順に合成しておけば、各質問では完成した関数を一度評価するだけ。
    using F = monoid::AddClamp;
    F f;
    int n;
    std::cin >> n;
    while (n--) {
        long a;
        int t;
        std::cin >> a >> t;
        if (t == 1) f = f.then(F::add(a));
        if (t == 2) f = f.then(F::chmax(a));
        if (t == 3) f = f.then(F::chmin(a));
    }
    int q;
    std::cin >> q;
    while (q--) {
        long x;
        std::cin >> x;
        std::cout << f(x) << '\n';
    }
}
