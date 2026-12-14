#pragma once

#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <limits>
#include <vector>

// 区間 [l, r) に値を追加し、任意の追加を ID で取り消す。get(p) は初期値も含む最大値。
// Compare は狭義弱順序。std::greater<T> なら最小値。同順位のどの値を返すかは未規定。
// 0 <= n < 2^30、追加の総数 q は int に収まること。構築 O(n+1)、erase は O(1)。
// 削除済み ID をヒープから除く費用を追加時に数え、add は償却 O(log(n+2) log(q+2))、
// get は償却 O(log(n+2))。取り消した分も含めて空間 O(n+1+q log(n+2))。
template <class T, class Compare = std::less<T>>
struct RetroactiveRangeExtreme {
    explicit RetroactiveRangeExtreme(const std::vector<T>& a, Compare compare = {}) : initial_(a), compare_(compare) {
        assert(a.size() < (1u << 30));
        heaps_.resize(2 * size());
    }

    RetroactiveRangeExtreme(int n, const T& initial, Compare compare = {}) : compare_(compare) {
        assert(0 <= n && n < (1 << 30));
        initial_.assign(n, initial);
        heaps_.resize(2 * n);
    }

    int size() const { return int(initial_.size()); }

    // 空区間も含め、追加した順に 0 から ID を返す。
    int add(int l, int r, const T& x) {
        assert(0 <= l && l <= r && r <= size());
        assert(changes_.size() < std::numeric_limits<int>::max());
        int id = int(changes_.size());
        changes_.push_back({x, true});
        auto push = [&](int k) {
            auto& h = heaps_[k];
            h.push_back(id);
            std::push_heap(h.begin(), h.end(), order());
        };
        for (l += size(), r += size(); l < r; l >>= 1, r >>= 1) {
            if (l & 1) push(l++);
            if (r & 1) push(--r);
        }
        return id;
    }

    // add が返した未取消の ID を指定する。
    void erase(int id) {
        assert(0 <= id && id < int(changes_.size()) && changes_[id].active);
        changes_[id].active = false;
    }

    T get(int p) const {
        assert(0 <= p && p < size());
        T res = initial_[p];
        for (int k = p + size(); k; k >>= 1) {
            auto& h = heaps_[k];
            // 取り消された追加は、ヒープの先頭に来た時点で捨てる。
            while (!h.empty() && !changes_[h.front()].active) {
                std::pop_heap(h.begin(), h.end(), order());
                h.pop_back();
            }
            if (!h.empty() && compare_(res, changes_[h.front()].value)) res = changes_[h.front()].value;
        }
        return res;
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int i = 0; i < size(); ++i) {
            if (i) std::cerr << ' ';
            std::cerr << get(i);
        }
        std::cerr << "]\n";
#endif
    }

   private:
    struct Change {
        T value;
        bool active;
    };
    std::vector<T> initial_;
    Compare compare_;
    std::vector<Change> changes_;
    mutable std::vector<std::vector<int>> heaps_;

    auto order() const {
        return [this](int a, int b) { return compare_(changes_[a].value, changes_[b].value); };
    }
};
