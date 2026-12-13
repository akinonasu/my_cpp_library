#pragma once
#include <algorithm>
#include <cassert>
#include <compare>
#include <initializer_list>
#include <iostream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

// 半開区間 [r1, r2) × [c1, c2)。空なら各座標は -1。各操作・空間 O(1)。
struct GridRect {
    int r1 = -1, c1 = -1, r2 = -1, c2 = -1;
    bool is_empty() const { return r1 == -1; }
    int height() const { return is_empty() ? 0 : r2 - r1; }
    int width() const { return is_empty() ? 0 : c2 - c1; }
};

// 盤面の空き文字とピースの透明文字は別々に指定できる。反転のみなら上下・左右とその合成を許す。
struct TilingOptions {
    char empty_char = '.';
    bool allow_rotate = true;
    bool allow_flip = true;
    char transparent_char = '.';
};

// 長方形の文字盤面。添字は (行, 列)、全行同じ幅で、変形後も各寸法・マス数は int に収まること。
// 構築・走査・回転・反転は時間 O(HW)、盤面の空間 O(HW)、1 マスの参照・更新は O(1)。
// 切り出し・拡大・繰り返しは出力サイズに比例する時間・空間。変形は新しい盤面を返す。
struct StringGrid {
    int H = 0;
    int W = 0;
    std::vector<std::string> g;

    static constexpr int DR4[4] = {-1, 0, 1, 0};
    static constexpr int DC4[4] = {0, 1, 0, -1};
    static constexpr int DR8[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
    static constexpr int DC8[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

    StringGrid() = default;
    StringGrid(int h, int w, char fill = '.') : H(h), W(w) {
        assert(h >= 0 && w >= 0);
        if (h > 0) g.assign(h, std::string(w, fill));
    }
    StringGrid(const std::vector<std::string>& grid)
        : H(int(grid.size())), W(H ? int(grid[0].size()) : 0), g(grid) {
        for (int r = 0; r < H; ++r) assert(int(g[r].size()) == W);
    }
    // {"ab", "cd"} と {{"ab", "cd"}} のどちらも 2 行として受け取る。
    template <class Row>
        requires std::is_constructible_v<std::string, const Row&>
    StringGrid(std::initializer_list<Row> rows) : H(int(rows.size())), g(rows.begin(), rows.end()) {
        W = H ? int(g[0].size()) : 0;
        for (int r = 0; r < H; ++r) assert(int(g[r].size()) == W);
    }

    static StringGrid read(int h, int w) {
        StringGrid res(h, w);
        if (w == 0) return res;
        for (auto& row : res.g) {
            std::cin >> row;
            assert(int(row.size()) == w);
        }
        return res;
    }

    static StringGrid from_coordinates(const std::vector<std::pair<int, int>>& coords) {
        if (coords.empty()) return StringGrid(0, 0);
        int min_r = coords[0].first, max_r = coords[0].first;
        int min_c = coords[0].second, max_c = coords[0].second;
        for (const auto& [r, c] : coords) {
            min_r = std::min(min_r, r);
            max_r = std::max(max_r, r);
            min_c = std::min(min_c, c);
            max_c = std::max(max_c, c);
        }
        int h = max_r - min_r + 1;
        int w = max_c - min_c + 1;
        StringGrid res(h, w, '.');
        for (const auto& [r, c] : coords) {
            res(r - min_r, c - min_c) = '#';
        }
        return res;
    }

    bool empty() const { return H == 0 || W == 0; }
    int count(char ch) const {
        int res = 0;
        for (const auto& row : g) res += int(std::count(row.begin(), row.end(), ch));
        return res;
    }
    bool in_bounds(int r, int c) const { return 0 <= r && r < H && 0 <= c && c < W; }
    std::string& operator[](int r) { return g[r]; }
    const std::string& operator[](int r) const { return g[r]; }
    char& operator()(int r, int c) { return g[r][c]; }
    char operator()(int r, int c) const { return g[r][c]; }
    auto operator<=>(const StringGrid&) const = default;

    // 時計回りに 90 度ずつ回転する。rotate(-1) は反時計回りに 90 度。
    StringGrid rotate(int turns = 1) const {
        int k = (turns % 4 + 4) % 4;
        if (k == 0) return *this;
        if (k == 2) return rotate180();
        StringGrid res(W, H);
        for (int r = 0; r < H; ++r) {
            for (int c = 0; c < W; ++c) {
                if (k == 1) res[c][H - 1 - r] = g[r][c];
                else res[W - 1 - c][r] = g[r][c];
            }
        }
        return res;
    }

    StringGrid rotate90() const { return rotate(1); }
    StringGrid rotate270() const { return rotate(3); }
    StringGrid rotate180() const {
        StringGrid res = flip_h();
        std::reverse(res.g.begin(), res.g.end());
        return res;
    }

    StringGrid transpose() const {
        StringGrid res(W, H);
        for (int r = 0; r < H; ++r) {
            for (int c = 0; c < W; ++c) res[c][r] = g[r][c];
        }
        return res;
    }

    // flip_h は左右反転、flip_v は上下反転。
    StringGrid flip_h() const {
        StringGrid res = *this;
        for (auto& row : res.g) std::reverse(row.begin(), row.end());
        return res;
    }

    StringGrid flip_v() const {
        StringGrid res = *this;
        std::reverse(res.g.begin(), res.g.end());
        return res;
    }

    std::vector<StringGrid> all_transformations(bool unique = false) const {
        std::vector<StringGrid> res;
        res.reserve(8);
        StringGrid cur = *this;
        for (int i = 0; i < 4; ++i) {
            res.push_back(cur);
            res.push_back(cur.flip_h());
            cur = cur.rotate90();
        }
        if (unique) {
            std::sort(res.begin(), res.end());
            res.erase(std::unique(res.begin(), res.end()), res.end());
        }
        return res;
    }

    StringGrid subgrid(int r1, int c1, int r2, int c2) const {
        assert(0 <= r1 && r1 <= r2 && r2 <= H);
        assert(0 <= c1 && c1 <= c2 && c2 <= W);
        StringGrid res(r2 - r1, c2 - c1);
        for (int r = r1; r < r2; ++r) res[r - r1] = g[r].substr(c1, c2 - c1);
        return res;
    }

    GridRect bounding_box(char ignore_char = '.') const {
        int r_min = H, r_max = -1, c_min = W, c_max = -1;
        for (int r = 0; r < H; ++r) {
            for (int c = 0; c < W; ++c) {
                if (g[r][c] != ignore_char) {
                    r_min = std::min(r_min, r);
                    r_max = std::max(r_max, r);
                    c_min = std::min(c_min, c);
                    c_max = std::max(c_max, c);
                }
            }
        }
        if (r_max == -1) return {};
        return {r_min, c_min, r_max + 1, c_max + 1};
    }

    StringGrid trim(char ignore_char = '.') const {
        auto rect = bounding_box(ignore_char);
        if (rect.is_empty()) return StringGrid(0, 0);
        return subgrid(rect.r1, rect.c1, rect.r2, rect.c2);
    }

    // 透明でないマスを行・列の辞書順で列挙する。
    std::vector<std::pair<int, int>> coordinates(char ignore_char = '.') const {
        std::vector<std::pair<int, int>> cells;
        for (int r = 0; r < H; ++r) {
            for (int c = 0; c < W; ++c) {
                if (g[r][c] != ignore_char) cells.emplace_back(r, c);
            }
        }
        return cells;
    }

    // 左上を (r, c) に合わせたとき、透明でない全マスが盤内の空きマスに収まるか。
    // can_place, paste, place は相手の盤面サイズに比例する時間、追加空間 O(1)。
    // 自身を貼り付けるときだけコピーに O(HW) の追加空間を使う。
    bool can_place(int r, int c, const StringGrid& piece, char empty_char = '.', char transparent_char = '.') const {
        for (int i = 0; i < piece.H; ++i) {
            for (int j = 0; j < piece.W; ++j) {
                if (piece[i][j] == transparent_char) continue;
                if (r < -i || r >= H - i || c < -j || c >= W - j || g[r + i][c + j] != empty_char) return false;
            }
        }
        return true;
    }

    // 盤外を切り捨てて上書きする。既定では '.' もコピーする。
    void paste(int r, int c, const StringGrid& other, char transparent_char = '\0') {
        if (this == &other) {
            paste(r, c, StringGrid(other), transparent_char);
            return;
        }
        for (int dr = 0; dr < other.H; ++dr) {
            if (r < -dr || r >= H - dr) continue;
            for (int dc = 0; dc < other.W; ++dc) {
                if (c < -dc || c >= W - dc) continue;
                char ch = other[dr][dc];
                if (ch != transparent_char) g[r + dr][c + dc] = ch;
            }
        }
    }

    // 置ける場合のみ盤面を更新する。失敗時は変更しない。
    bool place(int r, int c, const StringGrid& piece, char empty_char = '.', char transparent_char = '.') {
        if (!can_place(r, c, piece, empty_char, transparent_char)) return false;
        paste(r, c, piece, transparent_char);
        return true;
    }

    // 各マスを縦 kr 倍、横 kc 倍に拡大
    StringGrid scale(int kr, int kc) const {
        assert(kr >= 1 && kc >= 1);
        StringGrid res(H * kr, W * kc);
        for (int r = 0; r < res.H; ++r) {
            const auto& row = g[r / kr];
            for (int c = 0; c < W; ++c) std::fill_n(res[r].begin() + c * kc, kc, row[c]);
        }
        return res;
    }
    StringGrid scale(int k) const { return scale(k, k); }

    // グリッド全体を縦 rep_r 回、横 rep_c 回繰り返す
    StringGrid repeat(int rep_r, int rep_c) const {
        assert(rep_r >= 1 && rep_c >= 1);
        StringGrid res(H * rep_r, W * rep_c);
        for (int r = 0; r < res.H; ++r) {
            const auto& row = g[r % H];
            for (int c = 0; c < res.W; c += W) std::copy(row.begin(), row.end(), res[r].begin() + c);
        }
        return res;
    }

    // target_h x target_w の盤面を、本パターンの周期充填で埋める
    StringGrid tile_to(int target_h, int target_w, int offset_r = 0, int offset_c = 0) const {
        assert(target_h >= 0 && target_w >= 0 && H > 0 && W > 0);
        StringGrid res(target_h, target_w);
        for (int r = 0; r < target_h; ++r) {
            int orig_r = int(((long(r) + offset_r) % H + H) % H);
            for (int c = 0; c < target_w; ++c) {
                int orig_c = int(((long(c) + offset_c) % W + W) % W);
                res[r][c] = g[orig_r][orig_c];
            }
        }
        return res;
    }

    // 小盤面の敷き詰め。全ピースを 1 回ずつ使う。透明マスだけのピースは不可。
    // 空きがなくピースもなければ成功。失敗は {false, {}}。元の盤面は変更しない。
    // 盤面とピースの総マス数 S、ピース数 k、探索状態数 T として時間 O((T+1)(S+k))、
    // 追加空間 O(S+k)。最悪 T は O(8^k × k!)。同じピースの繰り返しでは k は必要個数。
    // 成功時はマスごとの 0 始まりのピース番号を返す。元から埋まっていたマスは -1。
    std::pair<bool, std::vector<std::vector<int>>> solve_tiling_ids(
        const std::vector<StringGrid>& pieces, TilingOptions options = {}) const {
        return search_tiling(pieces, options, false);
    }

    bool can_tile(const std::vector<StringGrid>& pieces, TilingOptions options = {}) const {
        return solve_tiling_ids(pieces, options).first;
    }

    // 結果を英大文字・英小文字・数字の順に表示する。空き文字を除き、使い切ると先頭に戻る。
    std::pair<bool, StringGrid> solve_tiling(const std::vector<StringGrid>& pieces, TilingOptions options = {}) const {
        auto [ok, ids] = solve_tiling_ids(pieces, options);
        if (!ok) return {false, {}};
        return {true, labeled(ids, options.empty_char)};
    }

    // 必要な個数を空き面積から求める。回転・反転の候補は 1 個分だけ作る。
    std::pair<bool, StringGrid> tile_with_single_piece(const StringGrid& piece, TilingOptions options = {}) const {
        auto [ok, ids] = search_tiling({piece}, options, true);
        if (!ok) return {false, {}};
        return {true, labeled(ids, options.empty_char)};
    }

    // 従来の位置引数も使用可能。第 2 引数の {} は TilingOptions として扱う。
    template <class C>
        requires std::is_convertible_v<C, char>
    std::pair<bool, StringGrid> solve_tiling(const std::vector<StringGrid>& pieces, C empty_char,
                                             bool allow_rotate = true, bool allow_flip = true) const {
        return solve_tiling(pieces, TilingOptions{char(empty_char), allow_rotate, allow_flip});
    }

    template <class C>
        requires std::is_convertible_v<C, char>
    std::pair<bool, StringGrid> tile_with_single_piece(const StringGrid& piece, C empty_char,
                                                       bool allow_rotate = true, bool allow_flip = true) const {
        return tile_with_single_piece(piece, TilingOptions{char(empty_char), allow_rotate, allow_flip});
    }

    // ==================== 定番ピースのプリセット生成 ====================
    static StringGrid domino() { return StringGrid({"##"}); }
    static StringGrid tromino_L() { return StringGrid({"#.", "##"}); }
    static StringGrid tromino_I() { return StringGrid({"###"}); }
    static StringGrid tetromino(char type) {
        switch (type) {
            case 'I':
                return StringGrid({"####"});
            case 'O':
                return StringGrid({"##", "##"});
            case 'T':
                return StringGrid({".#.", "###"});
            case 'L':
                return StringGrid({"#..", "###"});
            case 'J':
                return StringGrid({"..#", "###"});
            case 'S':
                return StringGrid({".##", "##."});
            case 'Z':
                return StringGrid({"##.", ".##"});
            default:
                assert(false && "Invalid tetromino type");
        }
        return {};
    }

    void print() const {
        for (const auto& row : g) std::cout << row << '\n';
    }

    void dump() const {
#ifdef LOCAL
        for (const auto& row : g) std::cerr << row << '\n';
#endif
    }

private:
    using PieceShape = std::vector<std::pair<int, int>>;

    // 一番上の行の左端の実マスを原点にする。下の行の列座標は負になることもある。
    std::vector<PieceShape> variants(TilingOptions options) const {
        std::vector<PieceShape> forms;
        auto add = [&](const StringGrid& piece) {
            auto pts = piece.coordinates(options.transparent_char);
            if (pts.empty()) return;
            auto [r0, c0] = pts.front();
            for (auto& [r, c] : pts) {
                r -= r0;
                c -= c0;
            }
            forms.push_back(std::move(pts));
        };
        if (options.allow_rotate) {
            for (int i = 0; i < 4; ++i) {
                StringGrid piece = rotate(i);
                add(piece);
                if (options.allow_flip) add(piece.flip_h());
            }
        } else {
            add(*this);
            if (options.allow_flip) {
                add(flip_h());
                add(flip_v());
                add(rotate180());
            }
        }
        std::sort(forms.begin(), forms.end());
        forms.erase(std::unique(forms.begin(), forms.end()), forms.end());
        return forms;
    }

    std::pair<bool, std::vector<std::vector<int>>> search_tiling(
        const std::vector<StringGrid>& pieces, TilingOptions options, bool repeat_one) const {
        int n = int(pieces.size());
        int area = count(options.empty_char);
        std::vector<int> left(n, 1);
        for (int i = 0; i < n; ++i) {
            const auto& piece = pieces[i];
            int size = piece.H * piece.W - piece.count(options.transparent_char);
            if (size == 0 || (!repeat_one && size > area)) return {false, {}};
            if (repeat_one) left[i] = area / size;
            area -= size * left[i];
        }
        if (area != 0) return {false, {}};

        std::vector<std::vector<PieceShape>> forms(n);
        for (int i = 0; i < n; ++i) forms[i] = pieces[i].variants(options);

        // -1 は障害物、-2 は空き。表示文字と独立に管理する。
        std::vector<std::vector<int>> ids(H, std::vector<int>(W, -1));
        for (int r = 0; r < H; ++r) {
            for (int c = 0; c < W; ++c) {
                if (g[r][c] == options.empty_char) ids[r][c] = -2;
            }
        }
        auto dfs = [&](auto&& self, int pos, int depth) -> bool {
            while (pos < H * W && ids[pos / W][pos % W] != -2) ++pos;
            if (pos == H * W) return true;
            int r = pos / W, c = pos % W;
            for (int i = 0; i < n; ++i) {
                if (left[i] == 0) continue;
                if (i > 0 && left[i - 1] && forms[i] == forms[i - 1]) continue;
                for (const auto& shape : forms[i]) {
                    bool fits = true;
                    for (auto [dr, dc] : shape) {
                        if (dr >= H - r || dc < -c || dc >= W - c || ids[r + dr][c + dc] != -2) {
                            fits = false;
                            break;
                        }
                    }
                    if (!fits) continue;
                    --left[i];
                    for (auto [dr, dc] : shape) ids[r + dr][c + dc] = repeat_one ? depth : i;
                    if (self(self, pos + 1, depth + 1)) return true;
                    for (auto [dr, dc] : shape) ids[r + dr][c + dc] = -2;
                    ++left[i];
                }
            }
            return false;
        };
        if (!dfs(dfs, 0, 0)) return {false, {}};
        return {true, std::move(ids)};
    }

    StringGrid labeled(const std::vector<std::vector<int>>& ids, char empty_char) const {
        std::string labels = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
        std::erase(labels, empty_char);
        StringGrid res = *this;
        for (int r = 0; r < H; ++r) {
            for (int c = 0; c < W; ++c) {
                if (ids[r][c] >= 0) res[r][c] = labels[ids[r][c] % int(labels.size())];
            }
        }
        return res;
    }
};
