#pragma once

#include <tuple>
#include <utility>

#include "format_string.hpp"
#include "parse.hpp"
#include "types.hpp"

namespace stdx {

// Главная функция
template <details::format_string fmt, details::fixed_string source, typename... Ts>
consteval details::scan_result<Ts...> scan() {
    constexpr auto num_placeholders = fmt.number_placeholders.has_value() ? fmt.number_placeholders : 0;
    constexpr auto num_types = sizeof...(Ts);

    static_assert(num_types == num_placeholders, "number of types and placeholders dont match");

    return []<std::size_t... Is>(std::index_sequence<Is...>) {
        return details::scan_result<Ts...>{std::tuple<Ts...>{details::parse_input<Is, fmt, source, Ts>()...}};
    }(std::make_index_sequence<sizeof...(Ts)>{});
}

}  // namespace stdx