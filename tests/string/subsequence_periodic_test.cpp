#include "string/subsequence.hpp"

#include <cassert>
#include <climits>
#include <iostream>
#include <string>

int main() {
    long cases = 0;
    for (int n = 0; n <= 5; ++n) {
        for (int mask = 0; mask < (1 << n); ++mask) {
            std::string s(n, 'a');
            for (int i = 0; i < n; ++i)
                if ((mask >> i) & 1) s[i] = 'b';
            SubsequenceIndex index(s);
            std::string expanded;
            for (int rep = 0; rep < 4; ++rep) expanded += s;
            for (int limit = 0; limit <= int(expanded.size()); ++limit) {
                for (int i = 0; i <= limit; ++i) {
                    for (char c : {'a', 'b', 'x'}) {
                        for (int k = 0; k <= limit - i + 1; ++k) {
                            long want = i;
                            for (int j = 0; j < k; ++j) {
                                while (want < limit && expanded[want] != c) ++want;
                                if (want == limit) {
                                    want = -1;
                                    break;
                                }
                                ++want;
                            }
                            assert(index.advance_periodic(i, c, k, limit) == want);
                            ++cases;
                        }
                    }
                }
            }
        }
    }

    auto check = [&](const std::string& s, long i, char c, long k, long limit, long want) {
        assert(SubsequenceIndex(s).advance_periodic(i, c, k, limit) == want);
        ++cases;
    };
    check("", 0, 'a', 1, LONG_MAX, -1);
    check("", 0, 'a', 0, 0, 0);
    check("", LONG_MAX, 'a', 0, LONG_MAX, LONG_MAX);
    check("a", 0, 'a', LONG_MAX, LONG_MAX, LONG_MAX);
    check("a", LONG_MAX - 1, 'a', 1, LONG_MAX, LONG_MAX);
    check("a", LONG_MAX, 'a', 1, LONG_MAX, -1);
    check("a", LONG_MAX, 'a', 0, LONG_MAX, LONG_MAX);
    check("ba", 0, 'a', LONG_MAX / 2, LONG_MAX, LONG_MAX - 1);
    check("ba", 0, 'a', LONG_MAX / 2 + 1, LONG_MAX, -1);
    check("ba", 0, 'b', LONG_MAX / 2 + 1, LONG_MAX, LONG_MAX);
    check("ba", LONG_MAX - 2, 'b', 1, LONG_MAX, LONG_MAX);
    check("ba", LONG_MAX - 1, 'a', 1, LONG_MAX, -1);
    check("aaa", 0, 'a', LONG_MAX, LONG_MAX, LONG_MAX);
    check("aaaaaaaaab", 0, 'b', LONG_MAX, LONG_MAX, -1);
    check("aaaaaaaaab", 0, 'b', LONG_MAX / 10, LONG_MAX, LONG_MAX / 10 * 10);
    check("aaaaaaaaab", 0, 'b', LONG_MAX / 10 + 1, LONG_MAX, -1);
    check(std::string("\0\xff", 2), 1, '\0', 2, 5, 5);
    check(std::string("\0\xff", 2), 0, char(0xff), 2, 4, 4);
    auto index = SubsequenceIndex("abac");
    assert(index.advance_periodic(1, 'a', 3) == 7);
    ++cases;
    index.dump();
    std::cout << "advance_periodic: " << cases << " cases\n";
}
