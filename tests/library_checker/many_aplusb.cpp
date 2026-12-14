#include "utility/input.hpp"
#include "utility/output.hpp"

int main() {
    // 和は最大 2 × 10^18。全ケースを保存せず、1 組ずつ処理する。
    int t = read_val<int>();
    while (t--) {
        auto [a, b] = read_pair<long, long>();
        out(a + b);
    }
}
