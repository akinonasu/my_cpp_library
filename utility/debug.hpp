#pragma once

#ifdef LOCAL
#include <algorithm>
#include <cstddef>
#include <bitset>
#include <complex>
#include <cstdio>
#include <format>
#include <iterator>
#include <optional>
#include <ostream>
#include <print>
#include <queue>
#include <sstream>
#include <stack>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

// =========================================================================
// デバッグ出力ライブラリ
// - 概要: 変数名・行番号付きで任意型を stderr に整形出力する
// - 事前条件: -std=c++23, ローカルデバッグ時のみ -DLOCAL を指定してビルド
// =========================================================================

namespace internal {

template <class T>
inline constexpr bool dbg_is_string_like_v =
    !std::is_same_v<std::remove_cvref_t<T>, std::nullptr_t> && std::is_convertible_v<T, std::string_view>;

template <class T>
inline constexpr bool dbg_is_range_v = !dbg_is_string_like_v<T> && requires(const T& x) {
    std::begin(x);
    std::end(x);
};

template <class T>
inline constexpr bool dbg_is_map_like_v = dbg_is_range_v<T> && requires {
    typename T::key_type;
    typename T::mapped_type;
};

template <class T>
inline constexpr bool dbg_is_set_like_v = dbg_is_range_v<T> && requires { typename T::key_type; } && !requires { typename T::mapped_type; };

template <class T>
inline constexpr bool dbg_is_2d_range_v = dbg_is_range_v<T> && requires(const T& x) {
    requires dbg_is_range_v<std::remove_cvref_t<decltype(*std::begin(x))>> ||
                 dbg_is_string_like_v<std::remove_cvref_t<decltype(*std::begin(x))>>;
};

template <class T>
inline constexpr bool dbg_has_dump_v = requires(const T& x) { x.dump(); };

// 前方宣言
template <class T>
inline void dbg_print_val(const T& val);
template <class T, class U>
inline void dbg_print_val(const std::pair<T, U>& p);
template <class... Ts>
inline void dbg_print_val(const std::tuple<Ts...>& t);
template <class T>
inline void dbg_print_val(const std::optional<T>& opt);
template <class... Ts>
inline void dbg_print_val(const std::variant<Ts...>& v);
inline void dbg_print_val(std::monostate);
template <class T, class C>
inline void dbg_print_val(const std::queue<T, C>& q_orig);
template <class T, class C>
inline void dbg_print_val(const std::stack<T, C>& s_orig);
template <class T, class C, class Comp>
inline void dbg_print_val(const std::priority_queue<T, C, Comp>& pq_orig);
template <std::size_t N>
inline void dbg_print_val(const std::bitset<N>& b);
template <class T>
inline void dbg_print_val(const std::complex<T>& c);

#ifdef __SIZEOF_INT128__
inline std::string dbg_int128_to_string(__int128_t val) {
    if (val == 0) return "0";
    bool neg = val < 0;
    __uint128_t u = neg ? static_cast<__uint128_t>(-(val + 1)) + 1 : static_cast<__uint128_t>(val);
    std::string s;
    while (u > 0) {
        s.push_back(static_cast<char>('0' + u % 10));
        u /= 10;
    }
    if (neg) s.push_back('-');
    std::reverse(s.begin(), s.end());
    return s;
}

inline std::string dbg_uint128_to_string(__uint128_t val) {
    if (val == 0) return "0";
    std::string s;
    while (val > 0) {
        s.push_back(static_cast<char>('0' + val % 10));
        val /= 10;
    }
    std::reverse(s.begin(), s.end());
    return s;
}
#endif

template <class T, class U>
inline void dbg_print_val(const std::pair<T, U>& p) {
    std::print(stderr, "(");
    dbg_print_val(p.first);
    std::print(stderr, ", ");
    dbg_print_val(p.second);
    std::print(stderr, ")");
}

template <class Tuple, std::size_t... Is>
inline void dbg_print_tuple_helper(const Tuple& t, std::index_sequence<Is...>) {
    std::print(stderr, "(");
    long i = 0;
    auto print_elem = [&](const auto& elem) {
        if (i++ > 0) std::print(stderr, ", ");
        dbg_print_val(elem);
    };
    (print_elem(std::get<Is>(t)), ...);
    std::print(stderr, ")");
}

template <class... Ts>
inline void dbg_print_val(const std::tuple<Ts...>& t) {
    dbg_print_tuple_helper(t, std::index_sequence_for<Ts...>{});
}

template <class T>
inline void dbg_print_val(const std::optional<T>& opt) {
    if (opt) {
        std::print(stderr, "opt(");
        dbg_print_val(*opt);
        std::print(stderr, ")");
    } else {
        std::print(stderr, "nullopt");
    }
}

template <class... Ts>
inline void dbg_print_val(const std::variant<Ts...>& v) {
    if (v.valueless_by_exception()) {
        std::print(stderr, "valueless");
    } else {
        std::visit([](const auto& elem) { dbg_print_val(elem); }, v);
    }
}

inline void dbg_print_val(std::monostate) {
    std::print(stderr, "monostate");
}

template <class T, class C>
inline void dbg_print_val(const std::queue<T, C>& q_orig) {
    auto q = q_orig;
    std::print(stderr, "queue[");
    bool first = true;
    while (!q.empty()) {
        if (!first) std::print(stderr, ", ");
        first = false;
        dbg_print_val(q.front());
        q.pop();
    }
    std::print(stderr, "]");
}

template <class T, class C>
inline void dbg_print_val(const std::stack<T, C>& s_orig) {
    auto s = s_orig;
    std::vector<T> v;
    v.reserve(s.size());
    while (!s.empty()) {
        v.push_back(s.top());
        s.pop();
    }
    std::reverse(v.begin(), v.end());
    std::print(stderr, "stack[");
    bool first = true;
    for (const auto& elem : v) {
        if (!first) std::print(stderr, ", ");
        first = false;
        dbg_print_val(elem);
    }
    std::print(stderr, "]");
}

template <class T, class C, class Comp>
inline void dbg_print_val(const std::priority_queue<T, C, Comp>& pq_orig) {
    auto pq = pq_orig;
    std::print(stderr, "priority_queue[");
    bool first = true;
    while (!pq.empty()) {
        if (!first) std::print(stderr, ", ");
        first = false;
        dbg_print_val(pq.top());
        pq.pop();
    }
    std::print(stderr, "]");
}

template <std::size_t N>
inline void dbg_print_val(const std::bitset<N>& b) {
    std::print(stderr, "{}", b.to_string());
}

template <class T>
inline void dbg_print_val(const std::complex<T>& c) {
    std::print(stderr, "(");
    dbg_print_val(c.real());
    std::print(stderr, ", ");
    dbg_print_val(c.imag());
    std::print(stderr, ")");
}

template <class T>
inline void dbg_print_val(const T& val) {
    using U = std::remove_cvref_t<T>;
    if constexpr (dbg_is_string_like_v<U>) {
        if constexpr (std::is_pointer_v<U>) {
            if (val == nullptr) {
                std::print(stderr, "nullptr");
                return;
            }
        }
        std::print(stderr, "{}", std::string_view(val));
    } else if constexpr (dbg_is_map_like_v<U>) {
        std::print(stderr, "{{");
        bool first = true;
        for (const auto& [k, v] : val) {
            if (!first) std::print(stderr, ", ");
            first = false;
            dbg_print_val(k);
            std::print(stderr, ": ");
            dbg_print_val(v);
        }
        std::print(stderr, "}}");
    } else if constexpr (dbg_is_set_like_v<U>) {
        std::print(stderr, "{{");
        bool first = true;
        for (const auto& elem : val) {
            if (!first) std::print(stderr, ", ");
            first = false;
            dbg_print_val(elem);
        }
        std::print(stderr, "}}");
    } else if constexpr (dbg_is_range_v<U>) {
        std::print(stderr, "[");
        bool first = true;
        for (const auto& elem : val) {
            if (!first) std::print(stderr, ", ");
            first = false;
            dbg_print_val(elem);
        }
        std::print(stderr, "]");
    } else if constexpr (std::is_same_v<U, bool> || std::is_same_v<U, std::vector<bool>::reference>) {
        bool b = val;
        std::print(stderr, "{}", b ? "true" : "false");
    } else if constexpr (std::is_same_v<U, char>) {
        std::print(stderr, "'{}'", val);
    } else if constexpr (std::is_same_v<U, std::nullptr_t>) {
        std::print(stderr, "nullptr");
#ifdef __SIZEOF_INT128__
    } else if constexpr (std::is_same_v<U, __int128_t>) {
        std::print(stderr, "{}", dbg_int128_to_string(val));
    } else if constexpr (std::is_same_v<U, __uint128_t>) {
        std::print(stderr, "{}", dbg_uint128_to_string(val));
#endif
    } else if constexpr (std::formattable<U, char>) {
        std::print(stderr, "{}", val);
    } else if constexpr (requires(std::ostream& os, const U& v) { os << v; }) {
        std::ostringstream oss;
        oss << val;
        std::print(stderr, "{}", oss.str());
    } else {
        std::print(stderr, "<unprintable>");
    }
}

inline std::string_view dbg_trim(std::string_view sub) {
    while (!sub.empty() && (sub.front() == ' ' || sub.front() == '\t' || sub.front() == '\n')) {
        sub.remove_prefix(1);
    }
    while (!sub.empty() && (sub.back() == ' ' || sub.back() == '\t' || sub.back() == '\n')) {
        sub.remove_suffix(1);
    }
    return sub;
}

inline std::vector<std::string_view> dbg_split_names(std::string_view s) {
    long n = std::ssize(s);
    long paren = 0;
    bool in_str = false;
    bool in_char = false;

    std::vector<long> commas;
    std::vector<long> pending_commas;
    std::vector<std::pair<long, long>> angle_stack;  // {paren_depth, pending_start}

    for (long i = 0; i < n; ++i) {
        char c = s[i];
        if (c == '\\' && (in_str || in_char)) {
            ++i;
            continue;
        }
        if (c == '"' && !in_char) {
            in_str = !in_str;
        } else if (c == '\'' && !in_str) {
            in_char = !in_char;
        } else if (!in_str && !in_char) {
            if (i + 2 < n && c == '<' && s[i + 1] == '=' && s[i + 2] == '>') {
                i += 2;
                continue;
            }
            if (i + 1 < n) {
                char next = s[i + 1];
                if ((c == '<' && (next == '<' || next == '=')) || (c == '>' && (next == '>' || next == '=')) || (c == '-' && next == '>')) {
                    ++i;
                    continue;
                }
            }
            if (c == '(' || c == '[' || c == '{') {
                ++paren;
            } else if (c == ')' || c == ']' || c == '}') {
                --paren;
                while (!angle_stack.empty() && angle_stack.back().first > paren) {
                    angle_stack.pop_back();
                }
            } else if (c == '<') {
                angle_stack.push_back({paren, std::ssize(pending_commas)});
            } else if (c == '>') {
                if (!angle_stack.empty() && angle_stack.back().first == paren) {
                    long start = angle_stack.back().second;
                    angle_stack.pop_back();
                    pending_commas.resize(start);
                }
            } else if (c == ',' && paren == 0) {
                if (angle_stack.empty()) {
                    commas.push_back(i);
                } else {
                    pending_commas.push_back(i);
                }
            }
        }
    }

    if (!pending_commas.empty()) {
        for (long pos : pending_commas)
            commas.push_back(pos);
        std::sort(commas.begin(), commas.end());
    }

    std::vector<std::string_view> names;
    long start = 0;
    for (long pos : commas) {
        auto sub = dbg_trim(s.substr(start, pos - start));
        if (!sub.empty()) names.push_back(sub);
        start = pos + 1;
    }
    auto last = dbg_trim(s.substr(start));
    if (!last.empty()) names.push_back(last);
    return names;
}

template <class... Args>
inline void dbg_print(int line, std::string_view names_str, const Args&... args) {
    auto names = dbg_split_names(names_str);
    std::print(stderr, "[Line {:>3}] ", line);

    long idx = 0;
    bool prev_was_block = false;

    auto print_one = [&](const auto& val) {
        using T = std::remove_cvref_t<decltype(val)>;
        std::string_view name = (idx < std::ssize(names)) ? names[idx] : "";
        constexpr bool is_2d = dbg_is_2d_range_v<T>;
        constexpr bool has_void_dump = [] {
            if constexpr (dbg_has_dump_v<T>) {
                return std::is_void_v<decltype(val.dump())>;
            }
            return false;
        }();
        bool is_literal_label = dbg_is_string_like_v<T> && std::ssize(name) >= 2 && name.front() == '"' && name.back() == '"';
        bool is_block = is_2d || has_void_dump;

        if (idx > 0) {
            if (is_block || prev_was_block) {
                std::print(stderr, "\n  ");
            } else {
                std::print(stderr, ", ");
            }
        }

        if (is_literal_label) {
            dbg_print_val(val);
        } else if constexpr (has_void_dump) {
            std::print(stderr, "{} =>\n", name);
            val.dump();
        } else if constexpr (dbg_has_dump_v<T>) {
            std::print(stderr, "{} = ", name);
            dbg_print_val(val.dump());
        } else if constexpr (is_2d) {
            std::print(stderr, "{} = ", name);
            if (std::empty(val)) {
                std::print(stderr, "[]");
            } else {
                std::print(stderr, "[\n");
                long width = 1;
                if constexpr (requires(const T& x) { std::ssize(x); }) {
                    long sz = std::ssize(val);
                    if (sz > 1) width = std::ssize(std::to_string(sz - 1));
                }
                long r = 0;
                for (const auto& row : val) {
                    std::print(stderr, "    [{:>{}}] ", r++, width);
                    dbg_print_val(row);
                    std::print(stderr, "\n");
                }
                std::print(stderr, "  ]");
            }
        } else {
            std::print(stderr, "{} = ", name);
            dbg_print_val(val);
        }

        prev_was_block = is_block;
        ++idx;
    };

    (print_one(args), ...);
    std::print(stderr, "\n");
}

inline void dbg_print(int line, std::string_view) {
    std::print(stderr, "[Line {:>3}]\n", line);
}

}  // namespace internal

#define debug(...) internal::dbg_print(__LINE__, #__VA_ARGS__ __VA_OPT__(, ) __VA_ARGS__)

#else

#define debug(...) ((void)0)

#endif