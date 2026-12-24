#include "algorithm/inversion_window.hpp"

#include <cassert>
#include <climits>
#include <random>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

template <class T>
long brute(const std::vector<T>& a, int l, int r) {
    long ans = 0;
    for (int i = l; i < r; ++i)
        for (int j = i + 1; j < r; ++j) ans += a[j] < a[i];
    return ans;
}

template <class T>
void check_all_moves(const std::vector<T>& a) {
    int n = int(a.size());
    InversionWindow window(a);
    for (int l = 0; l <= n; ++l) {
        for (int r = l; r <= n; ++r) {
            // 任意の窓から任意の窓に移動して元に戻る。
            long ans = brute(a, l, r);
            assert(window.move_to(l, r) == ans);
            for (int x = 0; x <= n; ++x) {
                for (int y = x; y <= n; ++y) {
                    assert(window.move_to(x, y) == brute(a, x, y));
                    assert(window.move_to(l, r) == ans);
                }
            }
        }
    }
}

// コピー不可、比較は < のみ。
struct Key {
    explicit Key(int x) : x(x) {}
    Key(const Key&) = delete;
    Key& operator=(const Key&) = delete;
    Key(Key&&) = default;
    Key& operator=(Key&&) = default;
    bool operator<(const Key& rhs) const { return x < rhs.x; }
    int x;
};

int main() {
    // 小さな値域の全列 × 全窓の遷移（空や交わらない窓も含む）。
    for (int n = 0, kinds = 1; n <= 5; ++n, kinds *= 3) {
        for (int code = 0; code < kinds; ++code) {
            std::vector<int> a(n);
            int v = code;
            for (int& x : a) {
                x = v % 3 - 1;
                v /= 3;
            }
            check_all_moves(a);
        }
    }
    check_all_moves(std::vector<long>{LONG_MAX, LONG_MIN, LONG_MAX, 0, LONG_MIN});
    check_all_moves(std::vector<unsigned long long>{ULLONG_MAX, 0, ULLONG_MAX});
    check_all_moves(std::vector<std::string>{"z", "", "aa", "a", "aa"});
    std::vector<Key> keys;
    for (int x : {4, 1, 4, 0, 2}) keys.emplace_back(x);
    check_all_moves(keys);

    // 入力ベクタの寿命・変更に依存しない。
    InversionWindow owned(std::vector<int>{3, 1, 2, 1});
    assert(owned.move_to(0, 4) == 4);
    assert(owned.move_to(1, 3) == 0);

    // ランダムな往復。
    std::mt19937 rng(61983);
    for (int t = 0; t < 1000; ++t) {
        int n = int(rng() % 50);
        std::vector<int> a(n);
        for (int& x : a) x = int(rng() % (1 + t % 55)) - 27;
        InversionWindow window(a);
        for (int q = 0; q < 100; ++q) {
            int l = int(rng() % (n + 1)), r = int(rng() % (n + 1));
            if (l > r) std::swap(l, r);
            assert(window.move_to(l, r) == brute(a, l, r));
        }
    }
    // 32 bit を超える答え。最大の窓の両端を繰り返し伸縮する。
    constexpr int n = 200000;
    std::vector<int> a(n);
    for (int i = 0; i < n; ++i) a[i] = n - i;
    InversionWindow window(a);
    auto expected = [](int length) { return long(length) * (length - 1) / 2; };
    assert(window.move_to(0, n) == expected(n));
    for (int i = 0; i <= n / 2; ++i)
        assert(window.move_to(i, n - i) == expected(n - 2 * i));
    for (int i = n / 2; i >= 0; --i)
        assert(window.move_to(i, n - i) == expected(n - 2 * i));
    assert(window.move_to(n, n) == 0);
    assert(window.move_to(0, 0) == 0);

    std::ostringstream out;
    auto* old = std::cerr.rdbuf(out.rdbuf());
    assert(window.move_to(1, 4) == 3);
    window.dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "[1, 4): 3\n");
#else
    assert(out.str().empty());
#endif
}
