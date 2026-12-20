#include "utility/input.hpp"

#include <cassert>
#include <cmath>
#include <cstdio>
#include <limits>
#include <string>

int main() {
#if defined(__unix__) || defined(__APPLE__)
    constexpr int buffer_size = 1 << 17;
    std::string input = "+1.5 +1.5e2 1677721.7 -0.0 +.5e+1 +5.0000000001e+9 ";
    input.resize(buffer_size - 1, ' ');
    input += "+1.5 ";
    input.resize(2 * buffer_size - 3, ' ');
    input += "+1.25e1 -9223372036854775808 9223372036854775807 18446744073709551615 ";
    input += "-170141183460469231731687303715884105728 ";
    input += "+170141183460469231731687303715884105727 ";
    input += "340282366920938463463374607431768211455 +0 1 2 +1.5";

    std::FILE* f = std::tmpfile();
    if (!f) return 1;
    if (std::fwrite(input.data(), 1, input.size(), f) != input.size()) return 1;
    std::rewind(f);
    if (dup2(fileno(f), STDIN_FILENO) < 0) return 1;
    std::fclose(f);

    assert(read_val<double>() == 1.5);
    assert(read_val<double>() == 150);
    assert(read_val<float>() == 1677721.75f);
    assert(std::signbit(read_val<double>()));
    assert(read_val<double>() == 5);
    assert(read_val<long double>() == 5000000000.1L);
    // 符号直後と小数点直後でバッファが切れても結果は変わらない。
    assert(read_val<double>() == 1.5);
    assert(read_val<double>() == 12.5);

    assert(read_val<long long>() == std::numeric_limits<long long>::min());
    assert(read_val<long long>() == std::numeric_limits<long long>::max());
    assert(read_val<unsigned long long>() == std::numeric_limits<unsigned long long>::max());
    assert(read_val<__int128_t>() == std::numeric_limits<__int128_t>::min());
    assert(read_val<__int128_t>() == std::numeric_limits<__int128_t>::max());
    assert(read_val<__uint128_t>() == std::numeric_limits<__uint128_t>::max());
    assert(read_val<__int128_t>() == 0);
    assert(read_zero_idx<__int128_t>() == 0);
    assert(read_zero_idx<__uint128_t>() == 1);
    assert(read_val<double>() == 1.5);  // 末尾改行なし
#endif
}
