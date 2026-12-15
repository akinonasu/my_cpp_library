#include "math/discrete_log.hpp"
#include "math/ext_gcd.hpp"

#include <iostream>

long first_hit(long p, long a, long b, long s, long g) {
    if (s == g) return 0;
    // a = 1 では x_i = s + ib なので、一次合同式を解く。
    if (a == 1) return linear_congruence(b, g - s, p).first;

    // y = (a - 1)x + b とおけば y は毎回 a 倍になる。p は素数なので変換は一対一。
    auto transform = [&](long x) { return ((a - 1) * x + b) % p; };
    long start = transform(s);
    if (start == 0) return -1;  // 初期値が不動点。
    long ratio = transform(g) * mod_inv(start, p) % p;
    return discrete_log(a, ratio, p);  // a = 0 でも最小の指数を返す。
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
    while (t--) {
        long p, a, b, s, g;
        std::cin >> p >> a >> b >> s >> g;
        std::cout << first_hit(p, a, b, s, g) << '\n';
    }
}
