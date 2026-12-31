#include "math/convolution/divisor_convolution.hpp"

#include <cassert>
#include <limits>
#include <random>
#include <vector>

template <class M>
void check(const std::vector<typename M::S>& a) {
    using S = typename M::S;
    int n = int(a.size());
    std::vector<S> div(n, M::e()), mul(n, M::e());
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (i % j == 0) {
                div[i - 1] = M::op(div[i - 1], a[j - 1]);
                mul[j - 1] = M::op(mul[j - 1], a[i - 1]);
            }
        }
    }
    auto x = a, y = a;
    divisor_fold<M>(x);
    multiple_fold<M>(y);
    assert(x == div && y == mul);
}

struct State {
    long sum;
    int count;
    bool operator==(const State&) const = default;
};

struct StateSum {
    using S = State;
    static constexpr bool commutative = true;
    static S op(S a, S b) { return {a.sum + b.sum, a.count + b.count}; }
    static S e() { return {0, 0}; }
};

struct NonCommutative : monoid::Sum<int> {
    static constexpr bool commutative = false;
};

template <class M>
constexpr bool can_fold = requires(std::vector<typename M::S>& a) {
    divisor_fold<M>(a);
    multiple_fold<M>(a);
};
static_assert(can_fold<StateSum> && !can_fold<NonCommutative>);

int main() {
    // 全長 0..8・値 0..2 の配列を、定義通りの全探索と照合する。
    for (int n = 0, total = 1; n <= 8; ++n, total *= 3) {
        for (int code = 0; code < total; ++code) {
            std::vector<int> a(n);
            int x = code;
            for (int& v : a) {
                v = x % 3;
                x /= 3;
            }
            check<monoid::Max<int>>(a);
            check<monoid::Min<int>>(a);
            check<monoid::Gcd<int>>(a);
            check<monoid::Xor<int>>(a);
            check<monoid::Sum<int>>(a);
            check<monoid::And<int>>(a);
            check<monoid::Or<int>>(a);
        }
    }
    std::mt19937 rng(393);
    for (int rep = 0; rep < 2000; ++rep) {
        int n = int(rng() % 65);
        std::vector<long> a(n);
        std::vector<State> s(n);
        std::vector<bool> b(n);
        for (int i = 0; i < n; ++i) {
            a[i] = long(rng() % 2000001) - 1000000;
            s[i] = {a[i], 1};
            b[i] = bool(rng() % 2);
        }
        check<monoid::Min<long>>(a);
        check<monoid::Max<long>>(a);
        check<monoid::Sum<long>>(a);
        check<StateSum>(s);
        check<monoid::And<bool>>(b);
        check<monoid::Or<bool>>(b);
        auto x = a, y = a;
        divisor_fold<monoid::Sum<long>>(x);
        divisor_zeta_transform(y);
        assert(x == y);
        divisor_zeta_transform(y, true);
        assert(y == a);
        x = y = a;
        multiple_fold<monoid::Sum<long>>(x);
        multiple_zeta_transform(y);
        assert(x == y);
        multiple_zeta_transform(y, true);
        assert(y == a);
    }
    check<monoid::Min<long>>({std::numeric_limits<long>::min(), 0, std::numeric_limits<long>::max()});
    check<monoid::Max<long>>({std::numeric_limits<long>::min(), 0, std::numeric_limits<long>::max()});

    const int n = 1000000;
    std::vector<int> a(n, 1), want(n);
    for (int d = 1; d <= n; ++d) {
        for (int x = d; x <= n; x += d) ++want[x - 1];
    }
    divisor_fold<monoid::Sum<int>>(a);
    assert(a == want);
    a.assign(n, 1);
    multiple_fold<monoid::Sum<int>>(a);
    for (int i = 1; i <= n; ++i) assert(a[i - 1] == n / i);
}
