#include "string/periodicity/lyndon_factorization.hpp"
#include <cassert>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

bool is_lyndon(std::string_view word) {
    for (int i = 1; i < int(word.size()); ++i)
        if (!(word < word.substr(i))) return false;
    return !word.empty();
}

void check(std::string_view s) {
    int pos = 0;
    std::string_view prev;
    for (auto [l, r] : lyndon_factorization(s)) {
        assert(l == pos && l < r && r <= int(s.size()));
        auto cur = s.substr(l, r - l);
        assert(is_lyndon(cur));
        if (l != 0) assert(prev >= cur);
        // 最長の Lyndon 接頭辞を愚直に調べて照合する。
        for (int j = r + 1; j <= int(s.size()); ++j)
            assert(!is_lyndon(s.substr(l, j - l)));
        prev = cur;
        pos = r;
    }
    assert(pos == int(s.size()));
}

int main() {
    using Factors = std::vector<std::pair<int, int>>;
    assert(lyndon_factorization("").empty());
    assert((lyndon_factorization("banana") == Factors{{0, 1}, {1, 3}, {3, 5}, {5, 6}}));
    check("abcabcabcd");
    check(std::string("\xff\0\x80\x7f\xff", 5));
    for (int n = 0, all = 1; n <= 9; ++n, all *= 3) {
        for (int mask = 0; mask < all; ++mask) {
            std::string s(n, 'a');
            int v = mask;
            for (char& c : s) {
                c += v % 3;
                v /= 3;
            }
            check(s);
        }
    }
    std::string s(200000, 'a');
    auto many = lyndon_factorization(s);
    assert(int(many.size()) == int(s.size()));
    for (int i = 0; i < int(s.size()); ++i) assert(many[i] == std::pair(i, i + 1));
    s.back() = 'b';
    assert((lyndon_factorization(s) == Factors{{0, int(s.size())}}));
}
