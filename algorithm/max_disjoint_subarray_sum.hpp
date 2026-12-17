#pragma once
#include <algorithm>
#include <cassert>
#include <vector>

// 互いに重ならない空でない連続部分列を高々 k 個選び、要素の総和を最大化する。
// k >= 0、n = a.size() は int、答えは long に収まること。何も選ばなくてよく、空列なら 0。
// 時間 O(nk)、追加空間 O(k)。k = 0 なら O(1)、k >= ceil(n/2) なら時間 O(n)、追加空間 O(1)。
inline long max_disjoint_subarray_sum(const std::vector<long>& a, int k) {
    assert(k >= 0);
    if (k == 0) return 0;
    int n = int(a.size());
    if (k >= n - n / 2) {
        // 正の要素が連続する部分をすべて選べる。
        long sum = 0;
        for (long x : a)
            if (x > 0) sum += x;
        return sum;
    }

    // best[j] は高々 j 区間での最大和、ending[j] は末尾を必ず選ぶ場合の最大和。
    std::vector<long> best(k + 1), ending(k + 1);
    for (long x : a) {
        for (int j = k; j > 0; --j) {
            // 末尾の区間を延ばすか、x から始める。加算前は非負、加算後は答え以下。
            ending[j] = std::max(ending[j], best[j - 1]) + x;
            best[j] = std::max(best[j], ending[j]);
        }
    }
    return best[k];
}
