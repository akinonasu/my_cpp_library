#pragma once
#include <vector>

// 最小 Cartesian 木。中順が元の添字順で、各部分木の根はその区間の最左の最小要素。
// < は狭義弱順序。比較 O(1)、n が int に収まるとき時間・空間 O(n)。空なら root = -1。
struct CartesianTree {
    int root = -1;
    std::vector<int> parent, left, right;  // 親・左の子・右の子。なければ -1。
};

template <class T>
CartesianTree cartesian_tree(const std::vector<T>& a) {
    int n = int(a.size());
    CartesianTree t;
    t.parent.assign(n, -1);
    t.left.assign(n, -1);
    t.right.assign(n, -1);
    // 根から右端までの経路を保持する。同じ値は取り除かず、先に現れた方を祖先にする。
    std::vector<int> path;
    for (int i = 0; i < n; ++i) {
        int child = -1;
        while (!path.empty() && a[i] < a[path.back()]) {
            child = path.back();
            path.pop_back();
        }
        if (child != -1) {
            t.left[i] = child;
            t.parent[child] = i;
        }
        if (path.empty()) {
            t.root = i;
        } else {
            t.parent[i] = path.back();
            t.right[path.back()] = i;
        }
        path.push_back(i);
    }
    return t;
}
