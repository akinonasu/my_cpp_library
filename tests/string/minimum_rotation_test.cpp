#include "string/minimum_rotation.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <limits>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

// 左に 1 要素ずつ回し、全候補を直接比較する。同率の候補では最初の位置を残す。
template <class Seq>
void check(const Seq& seq) {
    Seq cur = seq, best = seq;
    int pos = 0;
    for (int i = 1; i < int(seq.size()); ++i) {
        std::rotate(cur.begin(), cur.begin() + 1, cur.end());
        if (cur < best) {
            best = cur;
            pos = i;
        }
    }
    assert(minimum_rotation_index(seq) == pos);
    assert(minimum_rotation(seq) == best);
}

struct Key {
    int rank, id;
    bool operator<(const Key& other) const { return rank < other.rank; }
};

int main() {
    static_assert(std::is_same_v<decltype(minimum_rotation("ab")), std::string>);
    static_assert(std::is_same_v<decltype(minimum_rotation(std::vector{2L, 1L})), std::vector<long>>);
    assert(minimum_rotation_index({}) == 0 && minimum_rotation({}).empty());
    assert(minimum_rotation_index("baba") == 1);
    assert(minimum_rotation_index(std::string_view("caba!", 4)) == 1);

    // 0xff を含む文字列は符号なしバイト順、負数を含む整数列は数値順。全シフトと照合。
    const int values[] = {std::numeric_limits<int>::min(), -1, std::numeric_limits<int>::max()};
    const unsigned char bytes[] = {0, 128, 255};
    for (int n = 0, count = 1; n <= 9; ++n, count *= 3) {
        for (int mask = 0; mask < count; ++mask) {
            std::vector<int> a;
            std::string s;
            int x = mask;
            for (int j = 0; j < n; ++j) {
                a.push_back(values[x % 3]);
                s += static_cast<char>(bytes[x % 3]);
                x /= 3;
            }
            check(a);
            check(s);
        }
    }

    check(std::vector{1L << 55, std::numeric_limits<long>::min(), 1L, std::numeric_limits<long>::max()});
    check(std::vector{std::numeric_limits<unsigned long>::max(), 0UL, 1UL});
    check(std::vector<bool>{true, false, true, false});
    check(std::vector<signed char>{0, -1, 127, -128});
    // 周期的に同順位になる場合、< だけで最小の開始位置を選び、もとの要素をそのまま返す。
    std::vector<Key> keys{{9, 0}, {1, 1}, {9, 2}, {1, 3}};
    assert(minimum_rotation_index(keys) == 1);
    auto sorted = minimum_rotation(keys);
    for (int j = 0; j < 4; ++j) assert(sorted[j].id == (j + 1) % 4);
    check(std::vector<std::array<long, 3>>{{0, -3, 9}, {-1, 4, 3}, {0, -3, 9}, {-1, 4, 0}});

    std::vector<long> a(200000, -1);
    assert(minimum_rotation_index(a) == 0 && minimum_rotation(a) == a);
    a.back() = -2;
    assert(minimum_rotation_index(a) == int(a.size()) - 1);
    auto b = minimum_rotation(a);
    assert(b.front() == -2 && std::count(b.begin(), b.end(), -1L) == int(a.size()) - 1);
    assert(a.front() == -1 && a.back() == -2);
}
