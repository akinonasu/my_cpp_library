#include "graph/time_dependent_dijkstra.hpp"

#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <utility>
#include <vector>

struct Train {
    int period, travel, last;
};

using Timetable = std::vector<std::vector<std::pair<int, Train>>>;

// 待機を 1 時刻ずつ試し、各時刻に実際に発車できる列車だけで到達性を調べる。
// 最終出発は時刻 25 以下、所要時間は 1 以上 4 以下。
std::vector<long> simulate(const Timetable& g, int start, int start_time) {
    int n = int(g.size());
    std::vector<std::vector<bool>> seen(30, std::vector<bool>(n));
    std::vector<long> dist(n, -1);
    seen[start_time][start] = true;
    for (int t = start_time; t < 30; ++t) {
        for (int v = 0; v < n; ++v) {
            if (!seen[t][v]) continue;
            if (dist[v] == -1) dist[v] = t;
            if (t + 1 < 30) seen[t + 1][v] = true;
            for (const auto& [to, e] : g[v]) {
                if (t <= e.last && t % e.period == 0) seen[t + e.travel][to] = true;
            }
        }
    }
    return dist;
}

int main() {
    using Graph = std::vector<std::vector<std::pair<int, long>>>;
    auto add = [](long t, long cost) { return __int128_t(t) + cost; };
    assert(time_dependent_dijkstra(Graph(1), 0, add) == std::vector<long>{0});

    // 最大値ちょうどの到着と、その先の 0 時間の移動は有効。上限を超える経路は捨てる。
    constexpr long hi = std::numeric_limits<long>::max();
    Graph g = {{{1, 3}, {2, 2}, {2, 1}}, {{3, 0}}, {{1, 1}, {4, 2}}, {{1, 0}}, {}};
    assert(time_dependent_dijkstra(g, 0, add, hi - 2) == (std::vector<long>{hi - 2, hi, hi - 1, hi, -1}));

    // 到着時刻が改善された後は、古い候補から辺を調べ直さない。
    Graph h = {{{1, 8}, {2, 1}}, {{3, 0}}, {{1, 2}}, {}};
    int calls = 0;
    auto dist = time_dependent_dijkstra(h, 0, [&](long t, long cost) {
        ++calls;
        return t + cost;
    });
    assert((dist == std::vector<long>{0, 3, 1, 3}) && calls == 4);

    auto arrival = [](long t, const Train& e) {
        long departure = (t + e.period - 1) / e.period * e.period;
        return departure <= e.last ? departure + e.travel : -1;
    };
    Timetable line = {{{1, {5, 2, 5}}}, {}};
    assert(time_dependent_dijkstra(line, 0, arrival, 5)[1] == 7);
    assert(time_dependent_dijkstra(line, 0, arrival, 6)[1] == -1);

    std::mt19937 rng(192204);
    for (int trial = 0; trial < 2000; ++trial) {
        int n = 1 + rng() % 10, m = rng() % 40;
        Timetable timetable(n);
        while (m--) {
            int a = rng() % n, b = rng() % n;
            Train train{1 + int(rng() % 7), 1 + int(rng() % 4), int(rng() % 26)};
            timetable[a].push_back({b, train});
        }
        int s = rng() % n, t = rng() % 15;
        assert(time_dependent_dijkstra(timetable, s, arrival, t) == simulate(timetable, s, t));
    }
}
