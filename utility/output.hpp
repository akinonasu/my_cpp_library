#pragma once
#include <cstddef>
#include <iterator>
#include <optional>
#include <print>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

namespace internal::output {

template <class T>
inline constexpr bool is_string_like_v = [] {
    using U = std::remove_cvref_t<T>;
    return std::is_same_v<U, std::string> || std::is_same_v<U, std::string_view> ||
           (std::is_array_v<U> && std::is_same_v<std::remove_cv_t<std::remove_extent_t<U>>, char>) ||
           (std::is_pointer_v<U> && std::is_same_v<std::remove_cv_t<std::remove_pointer_t<U>>, char>);
}();

template <class T>
inline constexpr bool is_iterable_v = !is_string_like_v<T> && requires(const T& x) {
    std::begin(x);
    std::end(x);
};

}  // namespace internal::output

// plus1 は数値やコンテナを参照し、出力時に各数値に 1 を足す。参照先は出力まで有効とする。
template <class T>
struct Plus1Wrapper {
    const T& val;
};

namespace internal::output {

template <class T>
inline constexpr bool is_plus1_number_v =
#if defined(__SIZEOF_INT128__)
    std::is_same_v<T, __int128_t> || std::is_same_v<T, __uint128_t> ||
#endif
    std::is_arithmetic_v<T>;

template <class T, class = void>
struct is_plus1_supported : std::false_type {};

template <class T>
struct is_plus1_supported<
    T, std::enable_if_t<is_plus1_number_v<std::remove_cvref_t<T>> && !std::is_same_v<std::remove_cvref_t<T>, bool> &&
                        !std::is_same_v<std::remove_cvref_t<T>, char> && !std::is_same_v<std::remove_cvref_t<T>, signed char> &&
                        !std::is_same_v<std::remove_cvref_t<T>, unsigned char> && !std::is_same_v<std::remove_cvref_t<T>, wchar_t> &&
#if defined(__cpp_char8_t)
                        !std::is_same_v<std::remove_cvref_t<T>, char8_t> &&
#endif
                        !std::is_same_v<std::remove_cvref_t<T>, char16_t> && !std::is_same_v<std::remove_cvref_t<T>, char32_t>>>
    : std::true_type {
};

template <class T1, class T2>
struct is_plus1_supported<std::pair<T1, T2>> : std::bool_constant<is_plus1_supported<T1>::value && is_plus1_supported<T2>::value> {};

template <class... Args>
struct is_plus1_supported<std::tuple<Args...>> : std::bool_constant<(is_plus1_supported<Args>::value && ...)> {};

template <class T>
struct is_plus1_supported<T, std::void_t<decltype(std::begin(std::declval<const T&>())), decltype(std::end(std::declval<const T&>())),
                                         decltype(*std::begin(std::declval<const T&>()))>>
    : std::bool_constant<!is_string_like_v<T> &&
                         is_plus1_supported<std::remove_cvref_t<decltype(*std::begin(std::declval<const T&>()))>>::value> {};

template <class T>
inline constexpr bool is_plus1_supported_v = is_plus1_supported<std::remove_cvref_t<T>>::value;

}  // namespace internal::output

template <class T>
    requires internal::output::is_plus1_supported_v<T>
constexpr Plus1Wrapper<T> plus1(const T& x) {
    return Plus1Wrapper<T>{x};
}

// 要素を空白で区切って標準出力に書く。時間は走査する要素数と出力長の和、追加空間はネストの深さに比例する。
template <class T>
void print_val(const T& val);

template <class T, class U>
void print_val(const std::pair<T, U>& p);

template <class... Args>
void print_val(const std::tuple<Args...>& t);

template <class T>
void print_val(const std::optional<T>& opt);

template <class T, class U>
void print_val(const Plus1Wrapper<std::pair<T, U>>& w);

template <class... Args>
void print_val(const Plus1Wrapper<std::tuple<Args...>>& w);

template <class T>
void print_val(const Plus1Wrapper<T>& w);

namespace internal::output {

template <class Func, class... Args>
void print_separated(Func&& print_one, const Args&... args) {
    bool first = true;
    [[maybe_unused]] auto emit = [&](const auto& x) {
        if (!first) std::print(" ");
        first = false;
        print_one(x);
    };
    (emit(args), ...);
}

template <class It, class End, class F>
void print_range(It it, End end, F print_one) {
    bool first = true;
    for (; it != end; ++it) {
        if (!first) std::print(" ");
        first = false;
        print_one(*it);
    }
}

}  // namespace internal::output

template <class T>
void print_val(const T& val) {
    if constexpr (internal::output::is_iterable_v<T>) {
        internal::output::print_range(std::begin(val), std::end(val), [](const auto& x) { print_val(x); });
    } else {
        std::print("{}", val);
    }
}

template <class T, class U>
void print_val(const std::pair<T, U>& p) {
    print_val(p.first);
    std::print(" ");
    print_val(p.second);
}

namespace internal::output {

template <class Tuple, std::size_t... I>
void print_tuple_impl(const Tuple& t, std::index_sequence<I...>) {
    print_separated([](const auto& x) { print_val(x); }, std::get<I>(t)...);
}

}  // namespace internal::output

template <class... Args>
void print_val(const std::tuple<Args...>& t) {
    internal::output::print_tuple_impl(t, std::index_sequence_for<Args...>{});
}

template <class T>
void print_val(const std::optional<T>& opt) {
    if (opt.has_value()) {
        print_val(*opt);
    } else {
        std::print("-1");
    }
}

template <class T, class U>
void print_val(const Plus1Wrapper<std::pair<T, U>>& w) {
    print_val(plus1(w.val.first));
    std::print(" ");
    print_val(plus1(w.val.second));
}

namespace internal::output {

template <class Tuple, std::size_t... I>
void print_plus1_tuple_impl(const Tuple& t, std::index_sequence<I...>) {
    print_separated([](const auto& x) { print_val(plus1(x)); }, std::get<I>(t)...);
}

}  // namespace internal::output

template <class... Args>
void print_val(const Plus1Wrapper<std::tuple<Args...>>& w) {
    internal::output::print_plus1_tuple_impl(w.val, std::index_sequence_for<Args...>{});
}

template <class T>
void print_val(const Plus1Wrapper<T>& w) {
    if constexpr (internal::output::is_iterable_v<T>) {
        internal::output::print_range(std::begin(w.val), std::end(w.val), [](const auto& x) { print_val(plus1(x)); });
    } else {
        print_val(w.val + 1);
    }
}

template <class Container>
void out_1indexed(const Container& c) {
    auto it = std::begin(c);

    if (it != std::end(c)) {
        ++it;
    }

    internal::output::print_range(std::move(it), std::end(c), [](const auto& x) { print_val(x); });
    std::println();
}

template <class Container>
void out_from1(const Container& c) {
    out_1indexed(c);
}

inline void out() {
    std::println();
}

template <class... Args>
void out(const Args&... args) {
    internal::output::print_separated([](const auto& x) { print_val(x); }, args...);

    std::println();
}

template <class... Args>
void pr(const Args&... args) {
    out(args...);
}

template <class Container>
void out_lines(const Container& c) {
    for (const auto& x : c) {
        print_val(x);
        std::println();
    }
}

template <class Grid>
void out_grid(const Grid& grid) {
    for (const auto& row : grid) {
        out(row);
    }
}

inline void Yes(bool condition = true, std::string_view true_str = "Yes", std::string_view false_str = "No") {
    std::println("{}", condition ? true_str : false_str);
}

inline void No(bool condition = true) {
    Yes(!condition);
}
