#include "string/suffix/shortest_unique_substring.hpp"

#include <cassert>
#include <random>
#include <string>
#include <string_view>
#include <vector>

void check(std::string_view s) {
    int n = int(s.size());
    std::vector<int> want(n, -1);
    for (int i = 0; i < n; ++i) {
        for (int len = 1; len <= n - i; ++len) {
            auto t = s.substr(i, len);
            if (s.find(t) == s.rfind(t)) {
                want[i] = len;
                break;
            }
        }
    }
    assert(shortest_unique_substring(s) == want);
}

int main() {
    check("banana");
    check("aabaaabaaa");
    check(std::string("\0\xff\0\xff\0", 5));
    for (int n = 0, words = 1; n <= 9; ++n, words *= 3) {
        for (int m = 0; m < words; ++m) {
            std::string s(n, 'a');
            int v = m;
            for (char& c : s) {
                c += v % 3;
                v /= 3;
            }
            check(s);
        }
    }
    std::mt19937 rng(48);
    for (int it = 0; it < 1000; ++it) {
        std::string s(rng() % 50, 0);
        for (char& c : s) c = char(rng() % 256);
        check(s);
    }
    int n = 200000;
    auto ans = shortest_unique_substring(std::string(n, 'x'));
    assert(ans[0] == n);
    for (int i = 1; i < n; ++i) assert(ans[i] == -1);
}
