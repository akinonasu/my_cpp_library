#include <deque>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    // 両端の追加・削除と 0 始まりの添字アクセスだけなので、標準の deque で各操作 O(1)。
    int q;
    std::cin >> q;
    std::deque<int> a;
    while (q--) {
        int t;
        std::cin >> t;
        if (t == 0 || t == 1) {
            int x;
            std::cin >> x;
            if (t == 0)
                a.push_front(x);
            else
                a.push_back(x);
        } else if (t == 2) {
            a.pop_front();
        } else if (t == 3) {
            a.pop_back();
        } else {
            int i;
            std::cin >> i;
            std::cout << a[i] << '\n';
        }
    }
}
