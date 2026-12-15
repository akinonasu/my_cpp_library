#include <bit>
#include <charconv>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include "math/convolution/convolution_large.hpp"

namespace {
constexpr int size = 1 << 16;
char buf[size + 1];
int pos = 0, end = 0;
int read_int() {
    if (pos + 10 > end) {
        end -= pos;
        std::memmove(buf, buf + pos, end);
        pos = 0;
        end += int(std::fread(buf + end, 1, size - end, stdin));
        buf[end] = '\n';
    }
    // 入力は 1～9 桁で区切りは 1 文字。先頭が 8 桁以上なら 2 桁、4 桁、8 桁の順にまとめる。
    unsigned x = 0;
    if constexpr (std::endian::native == std::endian::little) {
        std::uint64_t v;
        std::memcpy(&v, buf + pos, 8);
        v -= 0x3030303030303030ULL;
        if (!(v & 0x8080808080808080ULL)) {
            v = (v * 10 + (v >> 8)) & 0x00ff00ff00ff00ffULL;
            v = (v * 100 + (v >> 16)) & 0x0000ffff0000ffffULL;
            x = unsigned(v * 10000 + (v >> 32));
            pos += 8;
        }
    }
    while (buf[pos] >= '0') x = x * 10 + (buf[pos++] - '0');
    ++pos;
    return int(x);
}
} // namespace

int main() {
    int n = read_int(), m = read_int();
    std::vector<int> a(n), b(m);
    for (auto& x : a) x = read_int();
    for (auto& x : b) x = read_int();
    auto c = convolution_large(a, b);
    pos = 0;
    char digits[10000][4];
    for (int i = 0; i < 10000; ++i) {
        int x = i;
        for (int j = 3; j >= 0; --j) {
            digits[i][j] = char('0' + x % 10);
            x /= 10;
        }
    }
    for (int i = 0; i < int(c.size()); ++i) {
        if (pos + 12 > size) {
            std::fwrite(buf, 1, pos, stdout);
            pos = 0;
        }
        int x = c[i];
        if (x >= 100000000) {
            buf[pos++] = char('0' + x / 100000000);
            std::memcpy(buf + pos, digits[x / 10000 % 10000], 4);
            std::memcpy(buf + pos + 4, digits[x % 10000], 4);
            pos += 8;
        } else
            pos = int(std::to_chars(buf + pos, buf + size, x).ptr - buf);
        buf[pos++] = (i + 1 == int(c.size()) ? '\n' : ' ');
    }
    std::fwrite(buf, 1, pos, stdout);
}
