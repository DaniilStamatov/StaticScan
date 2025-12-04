#pragma once

#include <expected>

#include "types.hpp"
#include <array>
namespace stdx::details {

// Шаблонный класс для хранения форматирующей строчки и ее особенностей
// ваш код здесь
template <fixed_string str>
class format_string {
public:
    static constexpr auto value = str;

    static consteval std::expected<size_t, parse_error> get_number_placeholders() {
        constexpr size_t N = str.size();
        if (!N)
            return 0;
        size_t placeholder_count = 0;
        size_t pos = 0;
        const size_t size = N - 1;  // -1 для игнорирования нуль-терминатора

        while (pos < size) {
            // Пропускаем все символы до '{'
            if (str.data[pos] != '{') {
                ++pos;
                continue;
            }

            // Проверяем незакрытый плейсхолдер
            if (pos + 1 >= size) {
                return std::unexpected(parse_error{"Unclosed last placeholder"});
            }

            // Начало плейсхолдера
            ++placeholder_count;
            ++pos;

            // Проверка спецификатора формата
            if (str.data[pos] == '%') {
                ++pos;
                if (pos >= size) {
                    return std::unexpected(parse_error{"Unclosed last placeholder"});
                }

                // Проверяем допустимые спецификаторы
                const char spec = str.data[pos];
                constexpr char valid_specs[] = {'d', 'u', 'f', 's'};
                bool valid = false;

                for (const char s : valid_specs) {
                    if (spec == s) {
                        valid = true;
                        break;
                    }
                }

                if (!valid) {
                    return std::unexpected(parse_error{"Invalid specifier."});
                }
                ++pos;
            }

            // Проверяем закрывающую скобку
            if (pos >= size || str.data[pos] != '}') {
                return std::unexpected(parse_error{"\'}\' hasn't been found in appropriate place"});
            }
            ++pos;
        }

        return placeholder_count;
    }

    static constexpr auto number_placeholders = get_number_placeholders();

    static consteval auto get_placeholder_positions() {
        constexpr size_t count = number_placeholders.has_value() ? number_placeholders.value() : 0;
        std::array<std::pair<size_t, size_t>, count> result{};

        constexpr auto N = str.size();

        size_t idx = 0;
        size_t pos = 0;

        constexpr auto size = N - 1;

        while (pos < size && idx < count) {
            if (str[pos] != '{') {
                pos++;
                continue;
            }

            size_t start = pos++;
            if (pos < size && str[pos] == '%') {
                ++pos;
                if (pos < size) {
                    ++pos;
                }
            }

            size_t end = pos;
            if (pos >= size || str.data[pos] != '}') {
                throw "\'}\' hasn't been found in appropriate place";
            }
            result[idx] = {start, end};
            ++pos;
            ++idx;
        }

        return result;
    }

    static constexpr auto placeholder_positions = get_placeholder_positions();
};

// Пользовательский литерал
/*
ваш код здесь
ваш код здесь operator"" _fs()  сигнатуру также поменяйте
{
ваш код здесь
}
*/

template <fixed_string str>
consteval auto operator""_fs() -> std::expected<format_string<str>, parse_error> {
    if constexpr (!format_string<str>::number_placeholders.has_value()) {
        return std::unexpected(format_string<str>::number_placeholders.error());
    }
    return format_string<str>{};
}

}  // namespace stdx::details
