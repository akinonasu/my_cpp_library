#include "math/rational.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

struct Event {
    Rational time;
    int delta;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, a;
    std::cin >> n >> a;
    std::vector<int> w(n), x(n), v(n);
    for (int i = 0; i < n; ++i) std::cin >> w[i] >> x[i] >> v[i];

    // 左端を捕まえる魚のうち最も左の魚 i に合わせる。
    long ans = 0;
    std::vector<Event> events;
    events.reserve(2 * n);
    for (int i = 0; i < n; ++i) {
        events.clear();
        long sum = 0;
        for (int j = 0; j < n; ++j) {
            int dx = x[j] - x[i], dv = v[j] - v[i];
            if (dv == 0) {
                if (0 <= dx && dx <= a) sum += w[j];
                continue;
            }
            // 0 <= dx + dv * t <= a を満たす非負時刻の閉区間。
            Rational l(-dx, dv), r(a - dx, dv);
            if (l > r) std::swap(l, r);
            if (r < 0) continue;
            events.push_back({std::max(l, Rational(0)), w[j]});
            events.push_back({r, -w[j]});
        }
        // 同じ時刻には入る魚を全て足してから出る魚を引く。
        std::sort(events.begin(), events.end(), [](const Event& a, const Event& b) {
            if (a.time != b.time) return a.time < b.time;
            return a.delta > b.delta;
        });
        ans = std::max(ans, sum);
        for (const auto& e : events) {
            sum += e.delta;
            ans = std::max(ans, sum);
        }
    }
    std::cout << ans << '\n';
}
