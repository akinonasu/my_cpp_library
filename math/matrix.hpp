#pragma once
#include <cassert>
#include <initializer_list>
#include <iostream>
#include <utility>
#include <vector>

// 行列。各行の長さは同じで、T は 0, 1 から構築でき、途中の計算結果も T に収まること。
// h×w の構築・加減算・ベクトル積は時間 O(hw)、要素参照・更新 O(1)、保持空間 O(hw)。
// w×k 行列との積は時間 O(hwk)、結果の空間 O(hk)。n 次正方行列の非負整数乗は
// 時間 O(n^3 log(e+2))、追加空間 O(n^2)。0 乗は単位行列。
// rank, det, solve, solve_all, inverse は素数法の ModInt など、厳密に除算できる体で使う。
// これらの時間は O(hw min(h,w)+h+w)、追加空間は O(hw+h+w)。solve_all は別途基底の出力分が必要。
template <class T>
struct Matrix {
    Matrix() = default;
    Matrix(int h, int w, T value = T(0)) : w_(w) {
        assert(h >= 0 && w >= 0);
        if (h > 0) a_.assign(h, std::vector<T>(w, value));
    }
    explicit Matrix(const std::vector<std::vector<T>>& a) : a_(a) { check_width(); }
    Matrix(std::initializer_list<std::vector<T>> rows) : a_(rows) { check_width(); }

    int height() const { return int(a_.size()); }
    int width() const { return w_; }
    std::vector<T>& operator[](int i) { return a_[i]; }
    const std::vector<T>& operator[](int i) const { return a_[i]; }

    static Matrix identity(int n) {
        Matrix res(n, n);
        for (int i = 0; i < n; ++i) res[i][i] = T(1);
        return res;
    }

    Matrix& operator+=(const Matrix& b) {
        assert(height() == b.height() && w_ == b.w_);
        for (int i = 0; i < height(); ++i)
            for (int j = 0; j < w_; ++j) a_[i][j] += b[i][j];
        return *this;
    }
    Matrix& operator-=(const Matrix& b) {
        assert(height() == b.height() && w_ == b.w_);
        for (int i = 0; i < height(); ++i)
            for (int j = 0; j < w_; ++j) a_[i][j] -= b[i][j];
        return *this;
    }
    friend Matrix operator+(Matrix a, const Matrix& b) {
        a += b;
        return a;
    }
    friend Matrix operator-(Matrix a, const Matrix& b) {
        a -= b;
        return a;
    }

    Matrix operator*(const Matrix& b) const {
        assert(w_ == b.height());
        Matrix res(height(), b.w_);
        for (int i = 0; i < height(); ++i) {
            for (int k = 0; k < w_; ++k) {
                if (a_[i][k] == T(0)) continue;
                for (int j = 0; j < b.w_; ++j) res[i][j] += a_[i][k] * b[k][j];
            }
        }
        return res;
    }

    std::vector<T> operator*(const std::vector<T>& x) const {
        assert(w_ == int(x.size()));
        std::vector<T> res(height(), T(0));
        for (int i = 0; i < height(); ++i)
            for (int j = 0; j < w_; ++j) res[i] += a_[i][j] * x[j];
        return res;
    }

    Matrix pow(long e) const {
        assert(height() == w_ && e >= 0);
        Matrix a = *this, res = identity(w_);
        while (e > 0) {
            if (e & 1) res = res * a;
            e >>= 1;
            if (e) a = a * a;
        }
        return res;
    }

    int rank() const {
        Matrix a = *this;
        return int(a.eliminate().first.size());
    }

    // 0 次の行列式は 1。
    T det() const {
        assert(height() == w_);
        Matrix a = *this;
        auto [pivot, product] = a.eliminate();
        return int(pivot.size()) == w_ ? product : T(0);
    }

    // 正方行列の逆行列。正則でなければ {false, {}}。0 次では空の単位行列を返す。
    std::pair<bool, Matrix> inverse() const {
        assert(height() == w_);
        Matrix a = *this;
        for (int i = 0; i < w_; ++i) {
            a[i].resize(2 * w_, T(0));
            a[i][w_ + i] = T(1);
        }
        if (int(a.eliminate().first.size()) != w_) return {false, {}};
        for (auto& row : a.a_) row.erase(row.begin(), row.begin() + w_);
        return {true, std::move(a)};
    }

    struct Solution {
        bool ok;
        std::vector<T> particular;
        std::vector<std::vector<T>> basis;
    };

    // Ax = b の解を 1 つ返す。自由変数は 0 に固定し、解がなければ {false, {}}。
    std::pair<bool, std::vector<T>> solve(const std::vector<T>& b) const {
        auto ans = solve_impl(b, false);
        return {ans.ok, std::move(ans.particular)};
    }

    // 特解と核の基底を返す。解なしなら {false, {}, {}}。自由変数の昇順に 1 本ずつ基底を作る。
    // 自由変数が d 個のとき、基底の構築・保持に時間・空間 O(wd) を追加で使う。
    Solution solve_all(const std::vector<T>& b) const { return solve_impl(b, true); }

    void dump() const {
#ifdef LOCAL
        for (const auto& row : a_) {
            std::cerr << '[';
            for (int j = 0; j < w_; ++j) {
                if (j) std::cerr << ' ';
                std::cerr << row[j];
            }
            std::cerr << "]\n";
        }
#endif
    }

   private:
    int w_ = 0;
    std::vector<std::vector<T>> a_;

    void check_width() {
        if (!a_.empty()) w_ = int(a_[0].size());
        for (int i = 0; i < height(); ++i) assert(int(a_[i].size()) == w_);
    }

    Solution solve_impl(const std::vector<T>& b, bool with_basis) const {
        assert(height() == int(b.size()));
        Matrix a = *this;
        for (int i = 0; i < height(); ++i) a[i].push_back(b[i]);
        auto pivot = a.eliminate().first;
        int r = int(pivot.size());
        for (int i = r; i < height(); ++i)
            if (a[i][w_] != T(0)) return {false, {}, {}};
        Solution ans{true, std::vector<T>(w_, T(0)), {}};
        for (int i = 0; i < r; ++i) ans.particular[pivot[i]] = a[i][w_];
        if (!with_basis) return ans;

        // 自由変数を 1 つだけ 1 にしたときの、特解からの差を求める。
        ans.basis.reserve(w_ - r);
        for (int j = 0, p = 0; j < w_; ++j) {
            if (p < r && pivot[p] == j) {
                ++p;
                continue;
            }
            auto& v = ans.basis.emplace_back(w_, T(0));
            v[j] = T(1);
            for (int i = 0; i < r; ++i) v[pivot[i]] = -a[i][j];
        }
        return ans;
    }

    // 先頭 w 列からピボットを選ぶ。追加した右辺や単位行列にも同じ行操作を施す。
    std::pair<std::vector<int>, T> eliminate() {
        std::vector<int> pivot;
        T product = 1;
        int r = 0;
        for (int j = 0; j < w_ && r < height(); ++j) {
            int p = r;
            while (p < height() && a_[p][j] == T(0)) ++p;
            if (p == height()) continue;
            if (r != p) {
                std::swap(a_[r], a_[p]);
                product = -product;
            }
            product *= a_[r][j];
            T inv = T(1) / a_[r][j];
            int end = int(a_[r].size());
            for (int k = j; k < end; ++k) a_[r][k] *= inv;
            for (int i = 0; i < height(); ++i) {
                if (i == r || a_[i][j] == T(0)) continue;
                T factor = a_[i][j];
                for (int k = j; k < end; ++k) a_[i][k] -= factor * a_[r][k];
            }
            pivot.push_back(j);
            ++r;
        }
        return {std::move(pivot), product};
    }
};
