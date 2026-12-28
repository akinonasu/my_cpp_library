#include "string/subsequence.hpp"

#include <iostream>
#include <string>

int main() {
    long n;
    std::string s, t;
    std::cin >> n >> s >> t;
    SubsequenceIndex index(s);
    long limit = n * long(s.size());

    // k 個ずつ拾えるかを二分探索する。本文もパターンも実際には展開しない。
    auto can = [&](long k) {
        long pos = 0;
        for (char c : t) {
            pos = index.advance_periodic(pos, c, k, limit);
            if (pos == -1) return false;
        }
        return true;
    };
    long ok = 0, ng = limit / long(t.size()) + 1;
    while (ng - ok > 1) {
        long mid = ok + (ng - ok) / 2;
        (can(mid) ? ok : ng) = mid;
    }
    std::cout << ok << '\n';
}
