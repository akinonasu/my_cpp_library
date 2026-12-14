#include "math/fast_prime_count.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    long n;
    std::cin >> n;
    // 上端 n 自身も数えるので、半開区間の count_primes_fast ではなく prime_pi を使う。
    std::cout << prime_pi(n) << '\n';
}
