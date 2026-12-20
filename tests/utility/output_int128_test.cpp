#include "utility/output.hpp"

#include <cstdio>
#include <limits>
#include <optional>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>
#include <unistd.h>

int main() {
    constexpr auto lo = std::numeric_limits<__int128_t>::min();
    constexpr auto hi = std::numeric_limits<__int128_t>::max();
    constexpr auto uhi = std::numeric_limits<__uint128_t>::max();

    // CI では公開 API の標準出力を 10 進表記と直接比較する。
    std::FILE* const file = std::tmpfile();
    if (file == nullptr || dup2(fileno(file), STDOUT_FILENO) < 0) return 1;

    // GCC C++23 の公開出力 API で 128-bit 整数の境界値を扱う。
    out(lo, lo + 1, hi - 1, hi, __uint128_t(0), uhi - 1, uhi);
    pr(std::pair{lo, uhi}, std::tuple{42, lo, uhi}, std::optional<__int128_t>{hi});
    out_grid(std::vector<std::vector<__int128_t>>{{lo, lo + 1, hi - 1, hi}});
    out_1indexed(std::vector{__uint128_t(0), uhi - 1, uhi});

    // plus1 をスカラーと再帰的なコンテナに使う。加算結果は型の範囲内。
    out(plus1(lo), plus1(uhi - 1));
    out(plus1(std::vector{lo, hi - 1}), plus1(std::pair<const __int128_t, __uint128_t>{hi - 1, uhi - 1}));

    const std::string lo_str = "-170141183460469231731687303715884105728";
    const std::string next_str = "-170141183460469231731687303715884105727";
    const std::string prev_str = "170141183460469231731687303715884105726";
    const std::string hi_str = "170141183460469231731687303715884105727";
    const std::string uprev_str = "340282366920938463463374607431768211454";
    const std::string uhi_str = "340282366920938463463374607431768211455";
    const std::string signed_values = lo_str + " " + next_str + " " + prev_str + " " + hi_str;
    const std::string expected = signed_values + " 0 " + uprev_str + " " + uhi_str + "\n" +
                                 lo_str + " " + uhi_str + " 42 " + lo_str + " " + uhi_str + " " + hi_str + "\n" +
                                 signed_values + "\n" + uprev_str + " " + uhi_str + "\n" +
                                 next_str + " " + uhi_str + "\n" + next_str + " " + hi_str + " " + hi_str + " " + uhi_str + "\n";
    if (std::fflush(stdout) != 0 || std::fseek(file, 0, SEEK_SET) != 0) return 1;
    char bytes[1024];
    const auto size = std::fread(bytes, 1, sizeof(bytes), file);
    const bool ok = std::string_view(bytes, size) == expected;
    std::fclose(file);
    return ok ? 0 : 1;
}
