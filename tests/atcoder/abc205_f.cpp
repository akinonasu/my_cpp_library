#include "graph/max_flow.hpp"

#include <iostream>

int main() {
    int h, w, n;
    std::cin >> h >> w >> n;

    // 行 → 駒 → 列の経路が 1 個の配置に対応する。各行・各列は 1 度だけ使える。
    int source = h + w + 2 * n, sink = source + 1;
    MaxFlow flow(sink + 1);
    for (int r = 0; r < h; ++r) flow.add_edge(source, r, 1);
    for (int c = 0; c < w; ++c) flow.add_edge(h + c, sink, 1);
    for (int i = 0; i < n; ++i) {
        int a, b, c, d;
        std::cin >> a >> b >> c >> d;
        // 入口と出口を容量 1 の辺で結び、同じ駒を複数回使えないようにする。
        int in = h + w + 2 * i, out = in + 1;
        flow.add_edge(in, out, 1);
        for (int r = a - 1; r < c; ++r) flow.add_edge(r, in, 1);
        for (int col = b - 1; col < d; ++col) flow.add_edge(out, h + col, 1);
    }
    std::cout << flow.flow(source, sink) << '\n';
}
