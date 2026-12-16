#pragma once
#include <algorithm>
#include <numeric>
#include <utility>
#include <vector>

// 座標圧縮し、入力順の順位 rank（0 始まり）と、重複を除いた昇順の値 values を返す。
// values[rank[i]] は a[i] と < で同値。空列なら両方とも空。
// n = a.size() は int に収まり、T はコピー可能で < は狭義弱順序とする。
// 比較・コピーが O(1) のとき時間 O(n log(n+1))、追加空間 O(n)。
template <class T>
std::pair<std::vector<int>, std::vector<T>> coordinate_compress(const std::vector<T>& a) {
    int n = int(a.size());
    std::vector<int> order(n), rank(n);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int i, int j) { return a[i] < a[j]; });

    std::vector<T> values;
    values.reserve(n);
    for (int i : order) {
        if (values.empty() || values.back() < a[i]) values.push_back(a[i]);
        rank[i] = int(values.size()) - 1;
    }
    return {std::move(rank), std::move(values)};
}
