#pragma once

#include <charconv>
#include <concepts>
#include <optional>
#include <system_error>

#include "format_string.hpp"
#include "types.hpp"

namespace stdx::details {

// Шаблонная функция, возвращающая пару позиций в строке с исходными данными, соотвествующих I-ому плейсхолдеру
// Функция закомментирована, так как еще не реализованы классы, которые она использует

template <int I, format_string fmt, fixed_string source>
consteval auto get_current_source_for_parsing() {
    static_assert(I >= 0 && I < fmt.number_placeholders.value(), "Invalid placeholder index");

    constexpr auto to_sv = [](const auto &fs) { return std::string_view(fs.data, fs.size() - 1); };

    constexpr auto fmt_sv = to_sv(fmt.value);
    constexpr auto src_sv = to_sv(source);
    constexpr auto &positions = fmt.placeholder_positions;

    constexpr auto pos_i = positions[I];
    constexpr size_t fmt_start = pos_i.first, fmt_end = pos_i.second;

    // Находим начало в исходной строке
    constexpr auto src_start = [&] {
        if constexpr (I == 0) {
            return fmt_start;
        } else {
            // Находим конец предыдущего плейсхолдера в исходной строке
            constexpr auto prev_bounds = get_current_source_for_parsing<I - 1, fmt, source>();
            const auto prev_end = prev_bounds.second;

            // Получаем разделитель между текущим и предыдущим плейсхолдерами
            constexpr auto prev_fmt_end = positions[I - 1].second;
            constexpr auto sep = fmt_sv.substr(prev_fmt_end + 1, fmt_start - (prev_fmt_end + 1));

            // Ищем разделитель после предыдущего значения
            auto pos = src_sv.find(sep, prev_end);
            return pos != std::string_view::npos ? pos + sep.size() : src_sv.size();
        }
    }();

    // Находим конец в исходной строке
    constexpr auto src_end = [&] {
        // Получаем разделитель после текущего плейсхолдера
        if constexpr (fmt_end == (fmt_sv.size() - 1)) {
            return src_sv.size();
        }
        constexpr auto sep = fmt_sv.substr(fmt_end + 1, (I < fmt.number_placeholders.value() - 1)
                                                            ? positions[I + 1].first - (fmt_end + 1)
                                                            : fmt_sv.size() - (fmt_end + 1));
        // Ищем разделитель после текущего значения
        constexpr auto pos = src_sv.find(sep, src_start);
        return pos != std::string_view::npos ? pos : src_sv.size();
    }();
    return std::pair{src_start, src_end};
}

template <int I, format_string fmt>
consteval char get_format_specifier() {
    constexpr auto positions = fmt.placeholder_positions;
    constexpr auto pos_i = positions[I];

    constexpr auto start = pos_i.first;
    constexpr auto end = pos_i.second;

    if constexpr (end - start >= 2) {
        if constexpr (fmt.value[start + 1] == '%') {
            return fmt.value[start + 2];
        }
    }

    return '\0';
}

template <typename T>
consteval std::optional<T> parse_value(std::string_view src, char spec);

template <std::signed_integral T>
consteval std::optional<T> parse_value(std::string_view str, char spec) {
    if (spec != 'd') {
        return std::nullopt;
    }

    T result{};

    auto [start, end] = std::from_chars(str.data(), str.data() + str.size(), result);

    if (end == std::errc()) {
        return result;
    }

    return std::nullopt;
}

template <std::unsigned_integral T>
consteval std::optional<T> parse_value(std::string_view src, char spec) {
    if (spec != 'u') {
        return std::nullopt;
    }

    if (!src.empty() && src[0] == '-') {
        return std::nullopt;
    }

    T result{};

    auto [start, end] = std::from_chars(src.data(), src.data() + src.size(), result);

    if (end == std::errc()) {
        return result;
    }

    return std::nullopt;
}

template <>
consteval std::optional<std::string_view> parse_value<std::string_view>(std::string_view src, char spec) {
    if (src.empty())
        return std::nullopt;

    if (spec != 's' && spec != '\0') {
        return std::nullopt;
    }

    return src;
}

// Шаблонная функция, выполняющая преобразования исходных данных в конкретный тип на основе I-го плейсхолдера
template <int I, format_string fmt, fixed_string src, typename T>
consteval T parse_input() {
    constexpr auto bounds = get_current_source_for_parsing<I, fmt, src>();
    constexpr size_t start = bounds.first;
    constexpr size_t end = bounds.second;

    constexpr auto src_sv = std::string_view(src.data, src.size() - 1);

    constexpr auto data_to_parse = src_sv.substr(start, end - start);
    constexpr char spec = get_format_specifier<I, fmt>();
    constexpr auto result = parse_value<T>(data_to_parse, spec);

    static_assert(result.has_value(), "Failed to parse value");
    return result.value();
}

}  // namespace stdx::details
