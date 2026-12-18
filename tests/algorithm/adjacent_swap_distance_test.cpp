#include "algorithm/adjacent_swap_distance.hpp"

#include <algorithm>
#include <cassert>
#include <numeric>
#include <queue>
#include <vector>

struct KeyedValue {
    int key;
    int payload;

    bool operator<(const KeyedValue& other) const { return key < other.key; }
};

int main() {
    assert(adjacent_swap_distance(std::vector<int>{}, std::vector<int>{}) == 0);
    assert(adjacent_swap_distance(std::vector<int>{}, std::vector<int>{1}) == -1);
    assert(adjacent_swap_distance(std::vector<int>{1, 1}, std::vector<int>{1, 2}) == -1);
    assert(adjacent_swap_distance(std::vector<int>{2, 1, 2}, std::vector<int>{2, 2, 1}) == 1);
    assert(adjacent_swap_distance(std::vector<KeyedValue>{{2, 1}, {1, 2}}, std::vector<KeyedValue>{{1, 3}, {2, 4}}) == 1);

    // 短い三値の列は、実際の隣接交換を辺とした BFS で最短距離を求める。
    for (int n = 0; n <= 5; ++n) {
        std::vector<int> power(n + 1, 1);
        for (int i = 0; i < n; ++i) power[i + 1] = power[i] * 3;
        int states = power[n];
        std::vector<std::vector<int>> values(states, std::vector<int>(n));
        for (int s = 0; s < states; ++s) {
            for (int i = 0; i < n; ++i) values[s][i] = s / power[i] % 3 - 1;
        }
        for (int start = 0; start < states; ++start) {
            std::vector<int> dist(states, -1);
            std::queue<int> queue;
            queue.push(start);
            dist[start] = 0;
            while (!queue.empty()) {
                int s = queue.front();
                queue.pop();
                for (int i = 0; i + 1 < n; ++i) {
                    int t = s + (values[s][i + 1] - values[s][i]) * (power[i] - power[i + 1]);
                    if (dist[t] != -1) continue;
                    dist[t] = dist[s] + 1;
                    queue.push(t);
                }
            }
            for (int goal = 0; goal < states; ++goal) {
                assert(adjacent_swap_distance(values[start], values[goal]) == dist[goal]);
            }
        }
    }

    int n = 200000;
    std::vector<int> a(n);
    std::iota(a.begin(), a.end(), 0);
    auto b = a;
    std::ranges::reverse(b);
    assert(adjacent_swap_distance(a, b) == long(n) * (n - 1) / 2);
}
