#include "string/sequence/shortest_absent_subsequence.hpp"
#include <cassert>
#include <string>
#include <string_view>

bool present(std::string_view word, std::string_view s) {
    int i = 0;
    for (char c : s)
        if (i < int(word.size()) && c == word[i]) ++i;
    return i == int(word.size());
}

std::string brute(std::string_view s, std::string_view alphabet) {
    int words = 1;
    for (int len = 1; ; ++len) {
        words *= int(alphabet.size());
        for (int id = 0; id < words; ++id) {
            int x = id;
            std::string t(len, ' ');
            for (int i = len - 1; i >= 0; --i) {
                t[i] = alphabet[x % int(alphabet.size())];
                x /= int(alphabet.size());
            }
            if (!present(t, s)) return t;
        }
    }
}

int main() {
    assert(shortest_absent_subsequence("") == "a");
    assert(shortest_absent_subsequence("abcdefghijklmnopqrstuvwxyz") == "aa");
    assert(shortest_absent_subsequence("aba", "ab") == "bb");
    assert(shortest_absent_subsequence("baa", "ba") == "bb");
    std::string bytes;
    for (int i = 0; i < 256; ++i) bytes.push_back(char(i));
    assert(shortest_absent_subsequence(bytes, bytes) == std::string(2, '\0'));
    std::string high{"\xff\0", 2};
    assert(shortest_absent_subsequence(high + high, high) == std::string(3, char(255)));

    int count = 1;
    for (int n = 0; n <= 8; ++n) {
        for (int id = 0; id < count; ++id) {
            std::string s(n, ' ');
            int x = id;
            for (char& c : s) {
                c = "abc!"[x % 4];
                x /= 4;
            }
            for (std::string_view alphabet : {"a", "ab", "cba"}) {
                assert(shortest_absent_subsequence(s, alphabet) == brute(s, alphabet));
            }
        }
        count *= 4;
    }
    assert(shortest_absent_subsequence(std::string(200000, 'x'), "x") == std::string(200001, 'x'));
    std::string s;
    for (int i = 0; i < 100000; ++i) s += "ab";
    assert(shortest_absent_subsequence(s, "ab") == std::string(100001, 'a'));
}
