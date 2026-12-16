#include "algorithm/previous_greater_indices.hpp"

#include <cassert>
#include <limits>
#include <vector>

int main() {
    // 空列を含め、値が -1, 0, 1 の短い列を全列挙し、左へ 1 つずつ探した結果と比較。
    for (int n = 0, count = 1; n <= 9; ++n, count *= 3) {
        std::vector<int> a(n);
        for (int code = 0; code < count; ++code) {
            int x = code;
            for (int& v : a) {
                v = x % 3 - 1;
                x /= 3;
            }
            std::vector<int> expected(n);
            for (int i = 0; i < n; ++i) {
                int j = i - 1;
                while (j >= 0 && a[j] <= a[i]) --j;
                expected[i] = j;
            }
            assert(previous_greater_indices(a) == expected);
        }
    }

    using Limits = std::numeric_limits<long>;
    std::vector<long> b{Limits::max(), Limits::min(), Limits::min(), 0, Limits::max()};
    assert((previous_greater_indices(b) == std::vector<int>{-1, 0, 0, 0, -1}));

    // 単調減少列を最後の 1 要素でまとめて外す。全要素が等しい場合も線形時間。
    int n = 200000;
    std::vector<int> a(n);
    for (int i = 0; i < n - 1; ++i) a[i] = n - i;
    a.back() = n;
    auto prev = previous_greater_indices(a);
    for (int i = 0; i < n - 1; ++i) assert(prev[i] == i - 1);
    assert(prev.back() == -1);
    assert(previous_greater_indices(std::vector<int>(n, 42)) == std::vector<int>(n, -1));
}
