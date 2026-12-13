#include "string/periodicity/enumerate_runs.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <random>
#include <string>
#include <vector>

std::vector<std::array<int, 3>> brute(const std::string& s) {
    int n = int(s.size());
    std::vector<std::array<int, 3>> ans;
    for (int l = 0; l < n; ++l) {
        for (int r = l + 2; r <= n; ++r) {
            for (int p = 1; 2 * p <= r - l; ++p) {
                if (!std::equal(s.begin() + l, s.begin() + r - p, s.begin() + l + p)) continue;
                if ((l == 0 || s[l - 1] != s[l - 1 + p]) && (r == n || s[r] != s[r - p]))
                    ans.push_back({p, l, r});
                break;
            }
        }
    }
    std::sort(ans.begin(), ans.end());
    return ans;
}

int main() {
    for (int n = 0, ways = 1; n <= 9; ++n, ways *= 3) {
        for (int id = 0; id < ways; ++id) {
            std::string s;
            for (int i = 0, x = id; i < n; ++i, x /= 3) s.push_back(char((x % 3) * 127));
            assert(enumerate_runs(s) == brute(s));
        }
    }
    std::mt19937 rng(161803);
    for (int t = 0; t < 1000; ++t) {
        std::string s(rng() % 40, 'a');
        int sigma = 2 + t % 5;
        for (auto& c : s) c = char(rng() % sigma);
        assert(enumerate_runs(s) == brute(s));
    }
    std::string s(100000, 'x');
    assert((enumerate_runs(s) == std::vector<std::array<int, 3>>{{1, 0, 100000}}));
    for (int i = 1; i < int(s.size()); i += 2) s[i] = 'y';
    assert((enumerate_runs(s) == std::vector<std::array<int, 3>>{{2, 0, 100000}}));
}
