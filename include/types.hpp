#pragma once

#include <algorithm>
namespace stdx::details {

// Шаблонный класс, хранящий C-style строку фиксированной длины

template <typename CharT, std::size_t N>
struct fixed_string {
    CharT data[N];
    constexpr std::size_t size() const { return N; }

    constexpr fixed_string(const CharT (&str)[N]) { std::copy_n(str, N, data); }

    template <std::size_t M>
        requires(M != N && M <= N)
    constexpr fixed_string(const CharT (&str)[M]) {
        std::copy_n(str, M, data);
        if constexpr (M < N) {
            std::fill_n(data + M, N - M, CharT{});
        }
    }

    constexpr fixed_string(const CharT *begin, const CharT *end) {
        std::size_t size = end - begin;
        if (size > N) {
            throw "Source range is too large for fixed_string";
        }
        std::copy(begin, end, data);
        if (size < N) {
            std::fill_n(data + size, N - size, CharT{});
        }
    }

    constexpr auto &operator[](size_t idx) { return data[idx]; }
    constexpr const auto &operator[](size_t idx) const { return data[idx]; }
};

// Шаблонный класс, хранящий fixed_string достаточной длины для хранения ошибки парсинга
struct parse_error : fixed_string<char, 64> {
    using fixed_string<char, 64>::fixed_string;
};

// Шаблонный класс для хранения результатов парсинга

template <typename... Ts>
struct scan_result {
    std::tuple<Ts...> scanned_;
    constexpr auto &values() const { return scanned_; }
};

}  // namespace stdx::details
