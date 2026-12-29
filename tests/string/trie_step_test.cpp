#include "string/trie.hpp"

#include <cassert>
#include <map>
#include <random>
#include <string>
#include <vector>

template <int A, char B>
void test(std::mt19937& rng) {
    Trie<A, B> trie;
    // 挿入順に作られた接頭辞の番号と、現在の単語の多重集合を独立に管理する。
    std::map<std::string, int> allocated{{"", 0}}, words;
    auto word = [&] {
        std::string s(rng() % 9, B);
        for (char& c : s) c = char(B + rng() % A);
        return s;
    };
    auto node = [&](const std::string& s) {
        auto it = allocated.find(s);
        return it == allocated.end() ? -1 : it->second;
    };
    auto verify = [&](const std::string& s) {
        const auto& ct = trie;
        int v = 0;
        std::string prefix;
        for (char c : s) {
            prefix += c;
            v = ct.step(v, c);
            assert(v == node(prefix));
        }
        assert(ct.find(s) == v);
        int count = words.contains(s) ? words.at(s) : 0;
        int sum = 0, prefixes = 0, longest = 0;
        for (const auto& [w, n] : words) {
            if (w.starts_with(s)) sum += n;
            if (s.starts_with(w)) prefixes += n;
            if (!n) continue;
            int k = 0;
            while (k < int(s.size()) && k < int(w.size()) && s[k] == w[k]) ++k;
            if (k > longest) longest = k;
        }
        assert(ct.count_prefixes_of(s) == prefixes);
        assert(ct.longest_prefix_length(s) == longest);
        assert(ct.count(s) == count);
        assert(ct.contains(s) == (count != 0));
        assert(ct.count_prefix(s) == sum);
        if (v != -1) {
            assert(ct.nodes[v].exist_count == count);
            assert(ct.nodes[v].subtree_count == sum);
            for (int k = 0; k < A; ++k) {
                char c = char(B + k);
                assert(ct.step(v, c) == node(s + c));
            }
        }
        assert(ct.step(v, char(B - 1)) == -1);
        assert(ct.step(v, char(B + A)) == -1);
        assert(ct.step(v, '\0') == -1);
        assert(ct.step(-1, B) == -1);
        assert(ct.step(-1, char(B - 1)) == -1);
    };
    verify("");
    verify(std::string(4, B));
    for (int t = 0; t < 2000; ++t) {
        auto s = word();
        int n = 1 + int(rng() % 4);
        if (rng() % 2) {
            trie.insert(s, -1, n);
            words[s] += n;
            for (int k = 1; k <= int(s.size()); ++k) {
                allocated.try_emplace(s.substr(0, k), int(allocated.size()));
            }
        } else {
            bool ok = words[s] >= n;
            assert(trie.erase(s, n) == ok);
            if (ok) words[s] -= n;
        }
        assert(trie.node_count() == int(allocated.size()));
        verify(s);
        verify(word());
        verify(std::string(1, char(B + A)));
        if (t % 40 == 0) verify("");
    }
    verify("");
    for (auto [s, id] : allocated) {
        assert(trie.find(s) == id);
        verify(s);
    }
    trie.clear();
    assert(trie.find("") == 0);
    assert(trie.size() == 0 && trie.node_count() == 1);
    assert(trie.step(0, B) == -1);
}

int main() {
    Trie words(std::vector<std::string>{"", "ab", "ab", "abc", "a"});
    assert(words.size() == 5 && words.get_id("ab") == 2 && words.get_id("") == 0);
    assert(words.count_prefixes_of("abd") == 4 && words.count_prefix("ab") == 3);
    assert(words.longest_prefix_length("abc", 3) == 2);
    assert(words.longest_prefix_length("abc", 4) == 1);
    assert(words.longest_prefix_length("abc", 6) == 0);
    assert(words.erase("ab", 2) && words.longest_prefix_length("abc", 2) == 1);
    assert(words.erase("abc") && words.longest_prefix_length("ab") == 1);
    words.dump();

    std::mt19937 rng(1458179);
    test<26, 'a'>(rng);
    test<2, '0'>(rng);
    test<3, 'A'>(rng);

    Trie<2, '0'> trie;
    trie.insert("", 12);
    assert(trie.get_id("") == 12);
    assert(trie.step(0, '0') == -1 && trie.find("") == 0);
    assert(trie.erase(""));
    assert(trie.get_id("") == -1 && trie.find("") == 0);
    trie.insert("01", 23);
    int u = trie.step(trie.step(0, '0'), '1');
    assert(u != -1 && trie.get_id("01") == 23);
    assert(trie.erase("01"));
    assert(trie.step(trie.step(0, '0'), '1') == u);
    assert(trie.nodes[u].subtree_count == 0 && trie.count_prefix("01") == 0);
    trie.insert("01", 42);
    assert(trie.find("01") == u && trie.get_id("01") == 42);

    // 200,000 文字の列でも全接頭辞を 1 回ずつたどるだけ。
    constexpr int n = 200000;
    Trie<2, '0'> chain;
    std::string s(n, '1');
    chain.insert(s);
    int v = 0;
    for (char c : s) {
        v = chain.step(v, c);
        assert(v >= 1 && chain.nodes[v].subtree_count == 1);
    }
    assert(v == n && chain.find(s) == n);
    assert(chain.erase(s));
    v = 0;
    for (char c : s) {
        v = chain.step(v, c);
        assert(v >= 1 && chain.nodes[v].subtree_count == 0);
    }
    assert(v == n && chain.count_prefix(s) == 0);
    chain.insert(s);
    assert(chain.node_count() == n + 1 && chain.count(s) == 1);
}
