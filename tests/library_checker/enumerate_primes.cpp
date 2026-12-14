#include "math/fast_prime_sieve.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, a, b;
    std::cin >> n >> a >> b;
    // n 自身も含めて列挙し、0 始まりの添字が b, b+a, ... の素数だけを保存する。
    int count = 0, next = b;
    std::vector<int> ans;
    enumerate_primes(n + 1, [&](long p) {
        if (count == next) {
            ans.push_back(int(p));
            next += a;
        }
        ++count;
    });
    std::cout << count << ' ' << ans.size() << '\n';
    for (int i = 0; i < int(ans.size()); ++i) {
        if (i) std::cout << ' ';
        std::cout << ans[i];
    }
    std::cout << '\n';
}
