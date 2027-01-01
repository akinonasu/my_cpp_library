#include "algorithm/coordinate_compress.hpp"
#include "data_structure/segtree/lazy_segtree.hpp"

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

struct Event {
    long x;
    int l, r, delta;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<Event> events;
    std::vector<long> ys{0};
    auto add_rectangle = [&](long xl, long xr, long yl, long yr) {
        if (xl >= xr || yl >= yr) return;
        int i = int(ys.size());
        ys.push_back(yl);
        ys.push_back(yr);
        events.push_back({xl, i, i + 1, 1});
        events.push_back({xr, i, i + 1, -1});
    };
    constexpr long lim = 1000000000;
    while (n--) {
        long l, r;
        std::cin >> l >> r;
        // 答える区間 [x,y] を点 (x,y) とみなすと、交差条件は二つの長方形になる。
        add_rectangle(0, l, l + 1, r);
        add_rectangle(l + 1, r, r + 1, lim + 1);
    }
    auto [rank, values] = coordinate_compress(ys);
    for (auto& e : events) {
        e.l = rank[e.l];
        e.r = rank[e.r];
    }
    std::sort(events.begin(), events.end(), [](const Event& a, const Event& b) { return a.x < b.x; });
    RangeAddMax<int> seg(std::vector<int>(values.size(), 0));
    int best = 0;
    std::pair<long, long> ans{0, 1};
    for (int i = 0; i < int(events.size());) {
        long x = events[i].x;
        // 同一 x の増減をまとめて反映し、最大の交差数を取る最小の y を探す。
        do {
            const auto& e = events[i++];
            seg.apply(e.l, e.r, e.delta);
        } while (i < int(events.size()) && events[i].x == x);
        int mx = seg.all_prod();
        if (mx > best) {
            best = mx;
            ans = {x, values[seg.first_at_least(0, seg.size(), mx)]};
        }
    }
    std::cout << ans.first << ' ' << ans.second << '\n';
}
