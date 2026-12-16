#pragma once
#include <vector>

// 各 i について、j < i かつ a[i] < a[j] を満たす最大の j を返す（0 始まり、なければ -1）。
// 空列には空列を返す。n = a.size() は int に収まり、< は狭義弱順序とする。
// 比較が O(1) のとき時間 O(n)、戻り値を除く追加空間 O(1)。
template <class T>
std::vector<int> previous_greater_indices(const std::vector<T>& a) {
    int n = int(a.size());
    std::vector<int> prev(n);
    for (int i = 0; i < n; ++i) {
        // prev[j] は単調スタックで j の下にある添字。a[i] 以下の要素は今後も i より遠いので外す。
        int j = i - 1;
        while (j != -1 && !(a[i] < a[j])) j = prev[j];
        prev[i] = j;
    }
    return prev;
}
