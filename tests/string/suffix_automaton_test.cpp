#include "string/suffix/suffix_automaton.hpp"
#include <cassert>
#include <map>
#include <random>
#include <string>
#include <string_view>

void check(const std::string& s) {
    SuffixAutomaton<3> sam;
    std::string t;
    std::map<std::string, int> counts;
    for (int n = 0; n <= int(s.size()); ++n) {
        if (n > 0) {
            sam.push_back(s[n - 1]);
            t += s[n - 1];
            for (int i = 0; i < n; ++i) ++counts[t.substr(i)];
        }
        assert(sam.distinct_count() == long(counts.size()));
        assert(sam.count("") == n + 1 && sam.find("") == 0 && sam.contains(""));
        for (const auto& [pattern, count] : counts) {
            assert(sam.find(pattern) == int(t.find(pattern)));
            assert(sam.contains(pattern));
            assert(sam.count(pattern) == count);
        }
        assert(!sam.contains(t + 'a') && sam.count(t + 'b') == 0 && sam.find(t + 'c') == -1);
    }
    const SuffixAutomaton<3> built(s);
    assert(built.distinct_count() == sam.distinct_count());
    for (int mask = 0; mask < 81; ++mask) {
        std::string p(4, 'a');
        int v = mask;
        for (char& ch : p) {
            ch += v % 3;
            v /= 3;
        }
        assert(built.contains(p) == counts.contains(p));
        assert(built.count(p) == counts[p]);
        assert(sam.count(p) == built.count(p));
    }
}

int main() {
    SuffixAutomaton sam("banana");
    assert(sam.distinct_count() == 15);
    assert(sam.count("ana") == 2 && sam.find("ana") == 1);
    assert(!sam.contains("A") && sam.find("a!") == -1 && sam.count("ß") == 0);
    sam.push_back('s');
    sam.dump();
    assert(sam.count("anas") == 1 && sam.find("anas") == 3);
    const SuffixAutomaton<10, '0'> digits("01010");
    assert(digits.count("010") == 2 && digits.find("10") == 1);
    const SuffixAutomaton<256, 0> bytes(std::string_view("\0\xff\0\x80", 4));
    assert(bytes.find("\xff") == 1 && bytes.count(std::string_view("\0", 1)) == 2);
    assert(bytes.find("\x80") == 3);

    for (int n = 0, all = 1; n <= 8; ++n, all *= 3) {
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
    std::mt19937 rng(49273);
    for (int trial = 0; trial < 300; ++trial) {
        std::string s(24, 'a');
        for (char& c : s) c += rng() % 3;
        check(s);
    }

    // a^n b^n の部分文字列は片側だけ 2n 種、両側にまたがるもの n^2 種。
    constexpr int n = 100000;
    SuffixAutomaton<2> large(std::string(n, 'a') + std::string(n, 'b'));
    assert(large.distinct_count() == long(n) * n + 2 * n);
    assert(large.count("bbb") == n - 2 && large.find("aab") == n - 2);
    assert(large.count("") == 2 * n + 1);
    large.push_back('a');
    assert(large.count("ba") == 1 && large.find("ba") == 2 * n - 1);
}
