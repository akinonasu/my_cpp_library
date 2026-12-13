#include "string/suffix/longest_common_substring_many.hpp"
#include <cassert>
#include <random>
#include <string>
#include <vector>

int brute(const std::vector<std::string>& texts) {
    if (texts.empty()) return 0;
    for (int len = int(texts[0].size()); len > 0; --len) {
        for (int i = 0; i + len <= int(texts[0].size()); ++i) {
            std::string pattern = texts[0].substr(i, len);
            bool ok = true;
            for (const auto& s : texts) {
                if (s.find(pattern) == std::string::npos) ok = false;
            }
            if (ok) return len;
        }
    }
    return 0;
}

void check(const std::vector<std::string>& texts, int expected = -1) {
    auto [len, pos] = longest_common_substring_many(texts);
    if (expected == -1) expected = brute(texts);
    assert(len == expected && pos.size() == texts.size());
    for (int i = 0; i < int(texts.size()); ++i) {
        assert(0 <= pos[i] && pos[i] + len <= int(texts[i].size()));
        if (len == 0) assert(pos[i] == 0);
        assert(texts[i].substr(pos[i], len) == texts[0].substr(pos[0], len));
    }
    if (texts.size() == 2) assert(int(longest_common_substring(texts[0], texts[1]).size()) == len);
}

int main() {
    check({});
    check({""});
    check({"word"});
    check({"ab", "", "ab"});
    check({"banana", "ananas", "canary"});
    check({"aaaa", "aaa", "aaaaaa"});
    check({"abc", "abc", "abc", "abc"});
    check({"zxy", "xyz", "yzx"});
    std::string bytes;
    for (int i = 0; i < 256; ++i) bytes.push_back(char(i));
    check({bytes, bytes + bytes, bytes}, 256);
    check({bytes, bytes.substr(128) + bytes.substr(0, 128)}, 128);

    std::vector<std::string> words;
    for (int n = 0; n <= 3; ++n) {
        for (int mask = 0; mask < (1 << n); ++mask) {
            std::string s(n, 'a');
            for (int i = 0; i < n; ++i) s[i] += (mask >> i) & 1;
            words.push_back(s);
        }
    }
    for (const auto& x : words) {
        for (const auto& y : words) {
            check({x, y});
            for (const auto& z : words) check({x, y, z});
        }
    }
    std::mt19937 gen(20261213);
    for (int t = 0; t < 4000; ++t) {
        std::vector<std::string> texts(2 + gen() % 6);
        int sigma = 2 + gen() % 4;
        for (auto& s : texts) {
            s.resize(1 + gen() % 12);
            for (char& c : s) c = char((gen() % sigma) * 255 / (sigma - 1));
        }
        check(texts);
    }
    check(std::vector<std::string>(500, std::string(400, 'a')), 400);
}
