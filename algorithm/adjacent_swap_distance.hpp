#pragma once
#include <algorithm>
#include <numeric>
#include <vector>
#include "inversion_num.hpp"

// 隣接交換で a を b に一致させる最小回数。長さや多重集合が異なれば -1、空列どうしは 0。
// T の < は厳密弱順序とし、互いに相手より小さくない値は同値として扱う。長さは int に収まること。
// 同値の要素は互いに追い越す必要がないので、出現順に対応させる。時間 O(n log(n+1))、追加空間 O(n)。
template <class T>
long adjacent_swap_distance(const std::vector<T>& a, const std::vector<T>& b) {
    if (a.size() != b.size()) return -1;
    int n = int(a.size());

    auto sorted_indices = [&](const std::vector<T>& values) {
        std::vector<int> indices(n);
        std::iota(indices.begin(), indices.end(), 0);
        std::ranges::sort(indices, [&](int i, int j) {
            if (values[i] < values[j]) return true;
            if (values[j] < values[i]) return false;
            return i < j;
        });
        return indices;
    };

    auto ia = sorted_indices(a);
    auto ib = sorted_indices(b);
    std::vector<int> target(n);
    for (int i = 0; i < n; ++i) {
        if (a[ia[i]] < b[ib[i]] || b[ib[i]] < a[ia[i]]) return -1;
        target[ia[i]] = ib[i];
    }
    return inversion_number(target);
}
