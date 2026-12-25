#include "string/manacher.hpp"
#include "string/longest_palindromic_subsequence.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <string>
#include <utility>
#include <vector>

// すべての区間およびすべての部分列と比較する。列長はこのテストでは 8 以下。
template <class T>
void check(const std::vector<T>& a) {
    int n = int(a.size());
    Manacher pal(a);
    std::vector<int> len(n ? 2 * n - 1 : 0);
    std::pair<int, int> best = {0, 0};
    long count = 0;
    for (int l = 0; l <= n; ++l) {
        for (int r = l; r <= n; ++r) {
            bool ok = true;
            for (int i = 0; i < (r - l) / 2; ++i) ok &= a[l + i] == a[r - 1 - i];
            assert(pal.is_palindrome(l, r) == ok);
            if (!ok || l == r) continue;
            ++count;
            len[l + r - 1] = std::max(len[l + r - 1], r - l);
            if (r - l > best.second - best.first) best = {l, r};
        }
    }
    assert(manacher(a) == len && pal.longest() == best && pal.count() == count);

    int opt = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        std::vector<int> idx;
        for (int i = 0; i < n; ++i)
            if ((mask >> i) & 1) idx.push_back(i);
        bool ok = true;
        for (int j = 0; j < int(idx.size()) / 2; ++j) ok &= a[idx[j]] == a[idx[idx.size() - 1 - j]];
        if (ok) opt = std::max(opt, int(idx.size()));
    }
    auto idx = longest_palindromic_subsequence(a);
    assert(int(idx.size()) == opt);
    for (int i = 0; i < opt; ++i) {
        assert(0 <= idx[i] && idx[i] < n);
        if (i) assert(idx[i - 1] < idx[i]);
    }
    for (int i = 0; i < opt / 2; ++i) assert(a[idx[i]] == a[idx[opt - 1 - i]]);
}

int main() {
    for (int n = 0, ways = 1; n <= 7; ++n, ways *= 3)
        for (int mask = 0; mask < ways; ++mask) {
            int x = mask;
            std::vector<long> a(n);
            for (auto& v : a) {
                constexpr long labels[] = {LONG_MIN, -1, LONG_MAX};
                v = labels[x % 3];
                x /= 3;
            }
            check(a);
        }
    check(std::vector<int>{1, 257, 513, 257, 1, -255});
    check(std::vector<bool>{false, true, true, false});
    struct Label {
        int value;
        bool operator==(const Label&) const = default;
    };
    check(std::vector<Label>{{7}, {9}, {0}, {7}, {4}});
    std::string bytes("\0\xff\0", 3);
    assert(manacher(bytes) == manacher(std::vector<int>{0, 255, 0}));
    assert(Manacher("aba").count() == 4);
    assert(longest_palindromic_subsequence("aba") == (std::vector<int>{0, 1, 2}));

    int n = 200000;
    Manacher repeated(std::vector<int>(n, INT_MIN));
    assert(repeated.count() == long(n) * (n + 1) / 2);
    assert(repeated.longest() == std::make_pair(0, n));
}
