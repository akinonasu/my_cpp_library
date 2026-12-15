#pragma once
#include <cassert>
#include <vector>
#include "../convolution/convolution.hpp"
#include "formal_power_series.hpp"
#include "fps_composition.hpp"

// 法 998244353 で f(g(x)) = x を満たす合成逆元 g の先頭 n 項を昇べき順で返す。
// 0 <= n <= 2^21、係数は任意の int、不足分は 0。n > 0 なら f(0) = 0、n >= 2 なら f'(0) != 0。
// 時間 O(n log²(n+2))、追加空間 O(n log(n+2))。
inline std::vector<int> fps_compositional_inverse(const std::vector<int>& f, int n) {
    namespace fps = internal::fps;
    assert(0 <= n && n <= (1 << 21));
    if (!n) return {};
    assert(f.empty() || fps::normalize(f[0]) == 0);
    if (n == 1) return {0};
    assert(f.size() >= 2 && fps::normalize(f[1]) != 0);
    if (n == 2) return {0, fps::power(fps::normalize(f[1]), fps::mod - 2)};

    // E = f(g) - x は m 次以上。f'(g)g' = 1 + E' より 1/f'(g) ≡ g' (mod x^(m-1))。
    // Newton 法の補正 -E/f'(g) は、2m-1 次未満なら -E g' だけでよい。
    int m = n / 2 + 1;
    auto g = fps_compositional_inverse(f, m);
    auto h = fps_compose(f, g, n);
    std::vector<int> error(h.begin() + m, h.end()), derivative(n - m);
    for (int i = 1; i <= n - m; ++i) derivative[i - 1] = fps::mul(g[i], i);
    auto correction = convolution(error, derivative);
    for (int i = 0; i < n - m; ++i) g.push_back(fps::normalize(-correction[i]));
    return g;
}
