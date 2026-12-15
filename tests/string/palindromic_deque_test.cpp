#include <algorithm>
#include <cassert>
#include <random>
#include <set>
#include <string>
#include "string/palindromic_deque.hpp"

template <int Sigma, char Base>
static void check(const PalindromicDeque<Sigma, Base>& q, const std::string& s) {
    int n = int(s.size()), prefix = 0, suffix = 0;
    std::set<std::string> found;
    for (int l = 0; l < n; ++l) {
        for (int r = l + 1; r <= n; ++r) {
            if (!std::equal(s.begin() + l, s.begin() + r, s.rbegin() + (n - r))) continue;
            found.insert(s.substr(l, r - l));
            if (l == 0) prefix = std::max(prefix, r - l);
            if (r == n) suffix = std::max(suffix, r - l);
        }
    }
    assert(q.size() == n && q.empty() == s.empty());
    assert(q.distinct_count() == int(found.size()));
    assert(q.longest_prefix_length() == prefix);
    assert(q.longest_suffix_length() == suffix);
}

// 2 文字の全操作列を試す。巻き戻し後に同じ回文が別の向きから現れる場合も含む。
static void explore(PalindromicDeque<2>& q, const std::string& s, int depth) {
    check(q, s);
    if (depth == 0) return;
    for (char c : {'a', 'b'}) {
        q.push_front(c);
        explore(q, c + s, depth - 1);
        q.pop_front();
        q.push_back(c);
        explore(q, s + c, depth - 1);
        q.pop_back();
    }
    if (!s.empty()) {
        q.pop_front();
        explore(q, s.substr(1), depth - 1);
        q.push_front(s.front());
        q.pop_back();
        explore(q, s.substr(0, s.size() - 1), depth - 1);
        q.push_back(s.back());
    }
}

int main() {
    PalindromicDeque<2> binary;
    explore(binary, "", 7);
    check(binary, "");

    PalindromicDeque<256, 0> bytes;
    bytes.push_front('\0');
    bytes.push_back('\xff');
    bytes.push_front('\xff');
    check(bytes, std::string("\xff\0\xff", 3));
    bytes.pop_back();
    check(bytes, std::string("\xff\0", 2));

    PalindromicDeque q;
    std::mt19937 rng(64131);
    std::string s;
    for (int i = 0; i < 20000; ++i) {
        int op = rng() % 4;
        if (s.empty()) op %= 2;
        if (s.size() == 32) op |= 2;
        char c = char('a' + rng() % 3);
        if (op == 0) {
            q.push_front(c);
            s = c + s;
        } else if (op == 1) {
            q.push_back(c);
            s += c;
        } else if (op == 2) {
            q.pop_front();
            s.erase(0, 1);
        } else {
            q.pop_back();
            s.pop_back();
        }
        check(q, s);
    }

    // 毎回真の回文を順に調べると二乗時間になる操作列。
    int n = 125000;
    for (int i = 0; i < n; ++i) binary.push_back('a');
    for (int i = 0; i < n; ++i) {
        if (i % 2 == 0) {
            binary.push_front('b');
            assert(binary.longest_prefix_length() == 1 && binary.longest_suffix_length() == n);
            binary.pop_front();
        } else {
            binary.push_back('b');
            assert(binary.longest_prefix_length() == n && binary.longest_suffix_length() == 1);
            binary.pop_back();
        }
        assert(binary.distinct_count() == n);
    }
    while (!binary.empty()) {
        int len = binary.size();
        assert(binary.longest_prefix_length() == len && binary.longest_suffix_length() == len);
        assert(binary.distinct_count() == len);
        if (len % 2 == 0)
            binary.pop_front();
        else
            binary.pop_back();
    }
    check(binary, "");
    binary.push_front('a');
    binary.push_back('b');
    binary.dump();
}
