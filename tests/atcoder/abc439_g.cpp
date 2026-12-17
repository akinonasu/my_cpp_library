#include "math/convolution/convolution.hpp"
#include "math/modint.hpp"
#include "math/polynomial/formal_power_series.hpp"
#include "math/polynomial/fps_power_projection.hpp"

#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, l;
    std::cin >> n >> m >> l;
    std::vector<int> dice(n);
    int probability = int(mint(m).inv().val());
    for (int i = 0; i < m; ++i) {
        int a;
        std::cin >> a;
        if (a < n) dice[a] = probability;
    }

    // k 回振った後の未到達確率は dice(x)^k の n 次未満の係数和。1+x+...+x^(n-1) を掛けて一括で求める。
    auto stay = fps_power_projection(dice, std::vector<int>(n, 1), n - 1);
    stay.push_back(0);

    // k 周目の勝率は先頭から (a-b) b^i a^(l-1-i)。a != 0 なら公比 b/a の等比数列。
    std::vector<int> weight, ratio;
    mint last = 0;
    for (int k = 1; k <= n; ++k) {
        mint a = stay[k - 1], b = stay[k];
        if (a == b) continue;
        if (a == 0) {
            // 法を取ると a だけが 0 の場合もある。このとき最後の人にだけ寄与する。
            last -= b.pow(l);
            continue;
        }
        weight.push_back(int(((a - b) * a.pow(l - 1)).val()));
        ratio.push_back(int((b / a).val()));
    }

    // 各周の母関数 weight / (1 - ratio*x) を分割統治で通分して足す。stay[0] = 1, stay[n] = 0 なので 1 項以上ある。
    using Poly = std::vector<int>;
    auto sum = [&](auto&& self, int s, int t) -> std::pair<Poly, Poly> {
        if (t - s == 1) return {{weight[s]}, {1, -ratio[s]}};
        int mid = (s + t) / 2;
        auto [p, q] = self(self, s, mid);
        auto [r, d] = self(self, mid, t);
        auto u = convolution(p, d), v = convolution(r, q);
        for (int i = 0; i < t - s; ++i) u[i] = (u[i] + v[i]) % 998244353;
        return {std::move(u), convolution(q, d)};
    };
    auto [p, q] = sum(sum, 0, int(weight.size()));
    auto ans = convolution(p, fps_inv(q, l));
    ans[l - 1] = int((mint(ans[l - 1]) + last).val());
    for (int i = 0; i < l; ++i) std::cout << ans[i] << '\n';
}
