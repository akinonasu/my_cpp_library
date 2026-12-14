#include "utility/input.hpp"
#include "utility/output.hpp"

int main() {
    // 和の絶対値は最大 2 × 10^37。入出力も含めて符号付き 128 bit で扱う。
    int t = read_val<int>();
    while (t--) {
        auto [a, b] = read_pair<__int128_t, __int128_t>();
        out(a + b);
    }
}
