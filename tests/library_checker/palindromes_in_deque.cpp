#include "string/palindromic_deque.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;
    PalindromicDeque deque;
    while (q--) {
        int t;
        std::cin >> t;
        if (t < 2) {
            char c;
            std::cin >> c;
            if (t == 0)
                deque.push_front(c);
            else
                deque.push_back(c);
        } else if (t == 2) {
            deque.pop_front();
        } else {
            deque.pop_back();
        }
        std::cout << deque.distinct_count() << ' ' << deque.longest_prefix_length() << ' ' << deque.longest_suffix_length() << '\n';
    }
}
