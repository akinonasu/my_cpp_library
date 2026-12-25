#pragma once
#include <algorithm>
#include <cassert>
#include <iostream>
#include <string_view>
#include <utility>
#include <vector>

namespace internal {

template <class Seq>
std::vector<int> manacher_lengths(const Seq& s) {
    int n = int(s.size());
    if (n == 0) return {};
    std::vector<int> len(2 * n - 1);
    // 右端 r が最も遠い既知の回文の中心を覚え、内側では鏡像の情報を使う。
    int center = 0, r = 0;
    for (int i = 0; i < int(len.size()); ++i) {
        int a = (i + 1) / 2, b = i / 2 + 1;
        if (b < r) {
            int mirror = center - (i - center);
            int k = std::min(len[mirror] / 2, r - b);
            a -= k;
            b += k;
        }
        while (a > 0 && b < n && s[a - 1] == s[b]) {
            --a;
            ++b;
        }
        len[i] = b - a;
        if (b > r) {
            center = i;
            r = b;
        }
    }
    return len;
}

}  // namespace internal

// 各中心の最長回文の長さを返す。添字 2i は要素 i、2i+1 は要素 i と i+1 の間。
// 空なら空配列。2n が int に収まること。時間 O(n)、結果を除く追加空間 O(1)。
inline std::vector<int> manacher(std::string_view s) { return internal::manacher_lengths(s); }

// 配列版。要素は == で比較し、座標圧縮は不要。
template <class T>
std::vector<int> manacher(const std::vector<T>& a) {
    return internal::manacher_lengths(a);
}

// 静的な文字列・配列の区間回文判定。2n が int に収まること。構築時間・空間 O(n)、各問い合わせ O(1)。
// 空区間も回文。count() は空でない回文の出現数、longest() は最長のうち左端が最小の [l, r)。
struct Manacher {
    explicit Manacher(std::string_view s) : Manacher(int(s.size()), manacher(s)) {}

    template <class T>
    explicit Manacher(const std::vector<T>& a) : Manacher(int(a.size()), manacher(a)) {}

    bool is_palindrome(int l, int r) const {
        assert(0 <= l && l <= r && r <= n_);
        return l == r || len_[l + r - 1] >= r - l;
    }

    long count() const { return count_; }
    std::pair<int, int> longest() const { return best_; }  // 空なら [0, 0)

    void dump() const {
#ifdef LOCAL
        std::cerr << '[';
        for (int i = 0; i < int(len_.size()); ++i) {
            if (i) std::cerr << ' ';
            std::cerr << len_[i];
        }
        std::cerr << "]\n";
#endif
    }

private:
    Manacher(int n, std::vector<int> len) : n_(n), len_(std::move(len)) {
        for (int i = 0; i < int(len_.size()); ++i) {
            int d = len_[i];
            count_ += (d + 1) / 2;
            if (d > best_.second - best_.first) {
                int l = (i + 1 - d) / 2;
                best_ = {l, l + d};
            }
        }
    }

    int n_;
    std::vector<int> len_;
    long count_ = 0;
    std::pair<int, int> best_ = {0, 0};
};
