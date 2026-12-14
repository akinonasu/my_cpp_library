#include "math/convolution/convolution.hpp"
#include "math/modint.hpp"

#include <iostream>
#include <vector>

// g(z) = f(az) を相異なる r^i 上で補間し、最後に係数を a^{-i} 倍する。
// 時間 O(n log(n+2))、追加空間 O(n)。
std::vector<mint> interpolate(mint a, mint r, const std::vector<mint>& y) {
    int n = int(y.size());
    if (n <= 1) return y;
    if (r == 0) return {y[1], (y[0] - y[1]) / a}; // 相異なる点は a, 0 の 2 点だけ。

    // F_i = ∏_{j=1}^i (1-r^j)。r^n = 1 の場合でも F_{n-1} までは非零。
    std::vector<mint> q(n + 1, 1), inv_f(n, 1);
    for (int i = 1; i <= n; ++i) q[i] = q[i - 1] * r;
    for (int i = 1; i < n; ++i) inv_f[n - 1] *= 1 - q[i];
    inv_f[n - 1] = inv_f[n - 1].inv();
    for (int i = n - 1; i > 0; --i) inv_f[i - 1] = inv_f[i] * (1 - q[i]);

    // P(z) = ∏(z-r^i)、T(i) = i(i-1)/2。
    // P'(r^i) r^T(i) = (-1)^i r^{i(n-2)} F_i F_{n-1-i}。
    std::vector<mint> w(n), chirp(2 * n - 1, 1);
    mint scale = 1, ratio = -q[n - 2].inv();
    for (int i = 0; i < n; ++i) {
        w[n - 1 - i] = y[i] * inv_f[i] * inv_f[n - 1 - i] * scale;
        scale *= ratio;
    }
    mint step = 1;
    for (int i = 1; i < 2 * n - 1; ++i) {
        chirp[i] = chirp[i - 1] * step;
        step *= r;
    }

    // ik = T(i+k)-T(i)-T(k) より m_k = Σ y[i] r^{ik} / P'(r^i) を畳み込みで求める。
    auto sums = convolution(w, chirp);
    std::vector<mint> m(n), p(n, 1);
    mint inv_r = r.inv(), inv_chirp = 1, numerator = 1;
    step = 1;
    for (int k = 0; k < n; ++k) {
        m[k] = sums[n - 1 + k] * inv_chirp;
        inv_chirp *= step;
        step *= inv_r;
        // p[k] は P の降べき順の係数。q 二項定理で分子の積を順に延ばす。
        if (k > 0) numerator *= -q[k - 1] * (1 - q[n - k + 1]);
        p[k] = numerator * inv_f[k];
    }

    // g(z) = P(z) Σ m_k / z^{k+1} の非負次数の部分を取る。
    auto rev = convolution(p, m);
    std::vector<mint> ans(n);
    mint inv_a = a.inv();
    scale = 1;
    for (int i = 0; i < n; ++i) {
        ans[i] = rev[n - 1 - i] * scale;
        scale *= inv_a;
    }
    return ans;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    mint a, r;
    std::cin >> n >> a >> r;
    std::vector<mint> y(n);
    for (auto& v : y) std::cin >> v;
    auto f = interpolate(a, r, y);
    for (int i = 0; i < n; ++i) std::cout << (i ? " " : "") << f[i];
    std::cout << '\n';
}
