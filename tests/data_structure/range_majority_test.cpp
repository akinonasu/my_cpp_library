#include "data_structure/range_query/range_majority.hpp"
#include <cassert>
#include <climits>
#include <sstream>
#include <string>
#include <vector>

template <class T>
void check(const std::vector<T>& a) {
    int n = int(a.size());
    const RangeMajority rm(a);
    assert(rm.size() == n);
    for (int l = 0; l <= n; ++l) {
        for (int r = l; r <= n; ++r) {
            int want = -1;
            for (int i = l; i < r; ++i) {
                int count = 0;
                for (int j = l; j < r; ++j)
                    if (!(a[i] < a[j]) && !(a[j] < a[i])) ++count;
                if (count > (r - l) / 2) {
                    want = i;
                    break;
                }
            }
            assert(rm.query(l, r) == want);
        }
    }
}

struct Key {
    int x;
    bool operator<(const Key& other) const { return x < other.x; }
};

int main() {
    check<long>({LONG_MAX, LONG_MIN, LONG_MIN, -1, LONG_MAX, LONG_MIN, LONG_MIN});
    check<std::string>({"", "cpp", "cpp", "x", "", ""});
    check<Key>({{2}, {1}, {2}, {1}, {2}});
    check<bool>({false, true, false, false});
    // 3 種類からなる長さ 0〜8 の全列で全区間を照合。
    for (int n = 0, limit = 1; n <= 8; ++n, limit *= 3) {
        std::vector<int> a(n);
        for (int code = 0; code < limit; ++code) {
            int k = code;
            for (auto& x : a) {
                x = k % 3;
                k /= 3;
            }
            check(a);
        }
    }

    std::ostringstream out;
    auto old = std::cerr.rdbuf(out.rdbuf());
    RangeMajority<int>({}).dump();
    RangeMajority<int>({3, -1, 3}).dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "[]\n[3 -1 3]\n");
#else
    assert(out.str().empty());
#endif
}
