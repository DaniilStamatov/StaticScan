#include "scan.hpp"
#include <print>
int main() {
    using namespace stdx;
    using namespace stdx::details;
    {
        constexpr auto fmt = format_string<"Value: {%d}">{};
        constexpr fixed_string src = "Value: 42";
        constexpr auto result = scan<fmt, src, int>();
        constexpr int value = std::get<0>(result.values());
        static_assert(value == 42, "Value should be 42");
        std::println("Test 1 passed: {}", value);
    }
    {
        constexpr auto fmt2 = format_string<"A: {%d}, B: {%u}, C: {%s}">{};
        constexpr fixed_string src2 = "A: -10, B: 20, C: hello";

        constexpr auto result2_1 = scan<format_string<"A: {%d}">{}, fixed_string{"A: -10"}, int>();
        constexpr int a1 = std::get<0>(result2_1.values());
        static_assert(a1 == -10);
        std::println("Test 2.1 passed: a = {}", a1);

        constexpr auto result2_2 =
            scan<format_string<"A: {%d}, B: {%u}">{}, fixed_string{"A: -10, B: 20"}, int, unsigned>();
        constexpr int a2 = std::get<0>(result2_2.values());
        constexpr unsigned b2 = std::get<1>(result2_2.values());
        static_assert(a2 == -10);
        static_assert(b2 == 20);
        std::println("Test 2.2 passed: a = {}, b = {}", a2, b2);
    }
    {
        constexpr auto result2_3 = scan<format_string<"A: {%d}, B: {%u}, C: {%s}">{},
                                        fixed_string{"A: -10, B: 20, C: hello"}, int, unsigned, std::string_view>();

        constexpr int a3 = std::get<0>(result2_3.values());
        constexpr unsigned b3 = std::get<1>(result2_3.values());
        auto c3 = std::get<2>(result2_3.values());

        std::println("a = {}", a3);
        std::println("b = {}", b3);
        std::println("c = {}", c3);

        static_assert(a3 == -10);
        static_assert(b3 == 20);
    }

    {
        constexpr auto result = scan<format_string<"Name: {%s}">{}, fixed_string{"Name: Alice"}, std::string_view>();

        auto name = std::get<0>(result.values());
        std::println("Test 5: String only = {}", name);
    }

    {
        constexpr auto result = scan<format_string<"X: {%d}, Y: {%d}">{}, fixed_string{"X: -100, Y: -200"}, int, int>();

        constexpr int x = std::get<0>(result.values());
        constexpr int y = std::get<1>(result.values());

        static_assert(x == -100);
        static_assert(y == -200);
        std::println("Test 6: Negative numbers: x={}, y={}", x, y);
    }

    {
        constexpr auto result =
            scan<format_string<"{%u} {%u} {%u}">{}, fixed_string{"10 20 30"}, unsigned, unsigned, unsigned>();

        constexpr unsigned a = std::get<0>(result.values());
        constexpr unsigned b = std::get<1>(result.values());
        constexpr unsigned c = std::get<2>(result.values());

        static_assert(a == 10);
        static_assert(b == 20);
        static_assert(c == 30);
        std::println("Test 6: multiple unsigned = {}, {}, {}", a, b, c);
    }

    return 0;
}
