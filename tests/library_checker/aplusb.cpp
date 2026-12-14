#include "utility/input.hpp"
#include "utility/output.hpp"

int main() {
    // 和は最大 2 × 10^9 なので int に収まる。
    auto [a, b] = read_pair<int, int>();
    out(a + b);
}
