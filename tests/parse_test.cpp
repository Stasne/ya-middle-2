#include <print>
#include <string_view>

#include "parse.hpp"
#include "types.hpp"

#include <gtest/gtest.h>

using namespace std::literals::string_view_literals;

TEST(ParseTest, SingleFormattedParsing_with_format_str) {
    {
        constexpr auto str = "number"sv;
        constexpr auto fmt = "%s"sv;
        auto result1 = details::parsing::parse_value_with_format<std::string>(str, fmt);
        ASSERT_TRUE(result1);
        ASSERT_EQ(*result1, str);
    }

    {
        constexpr auto str_bool = "true"sv;
        constexpr auto fmt = "%b"sv;
        auto result2 = details::parsing::parse_value_with_format<bool>(str_bool, fmt);
        ASSERT_TRUE(result2);
        ASSERT_EQ(*result2, true);
    }

    {
        constexpr auto str_uint16 = "5468"sv;
        constexpr auto fmt = "%u"sv;
        auto result3 = details::parsing::parse_value_with_format<uint16_t>(str_uint16, fmt);
        // std::println("result err = {}", result3.error().message);
        ASSERT_TRUE(result3);
        ASSERT_EQ(*result3, 5468);
    }

    {
        constexpr auto str_double = "8465.894503"sv;
        constexpr auto fmt = "%f"sv;
        auto result4 = details::parsing::parse_value_with_format<double>(str_double, fmt);
        ASSERT_TRUE(result4);
        ASSERT_EQ(*result4, 8465.894503);
    }

    {
        constexpr auto str_float = "1234.56789"sv;
        constexpr auto fmt = "%f"sv;
        auto result4 = details::parsing::parse_value_with_format<double>(str_float, fmt);
        ASSERT_TRUE(result4);
        ASSERT_EQ(*result4, 1234.56789);
    }

    {
        constexpr auto str_float = "1234.56789"sv;
        constexpr auto fmt = "bad_fmt"sv;
        auto result4 = details::parsing::parse_value_with_format<double>(str_float, fmt);
        ASSERT_FALSE(result4);
        std::println("Bad fmt check err = {}, fmt = {}", result4.error().message, result4.error().input);
    }
}

TEST(ParseTest, ConstexprTest_bool) {
    constexpr auto str = "true"sv;
    constexpr auto fmt = ""sv;
    constexpr auto result = details::parsing::parse_value_with_format<bool>(str, fmt);
    static_assert(*result == true);
}

TEST(ParseTest, ConstexprTest_integral) {
    constexpr auto str = "6513"sv;
    constexpr auto fmt = ""sv;
    constexpr auto result = details::parsing::parse_value_with_format<uint32_t>(str, fmt);
    static_assert(*result == 6513);
}

TEST(ParseTest, ConstexprTest_double) {
    constexpr auto str = "65.213"sv;
    constexpr auto fmt = ""sv;
    // couldnt be calculated at compile-time
    // std::from_chars() for floating point is not constexpr
    auto result = details::parsing::parse_value_with_format<double>(str, fmt);
    ASSERT_EQ(*result, 65.213);
}

TEST(parse_single, SupportedTypesTest) {
    constexpr auto str = "63"sv;
    {
        auto result = details::parsing::parse<double>(str);
        ASSERT_TRUE(result);
        ASSERT_EQ(*result, 63);
    }
    {
        constexpr auto result = details::parsing::parse<uint16_t>(str);
        ASSERT_TRUE(result);
        static_assert(result.value() == 63);
    }
    {
        auto result = details::parsing::parse<std::string>(str);
        ASSERT_TRUE(result);
        ASSERT_EQ(*result, str);
    }
    {
        auto result = details::parsing::parse<std::string_view>(str);
        ASSERT_TRUE(result);
        ASSERT_EQ(*result, str);
    }
    {
        constexpr auto str = "-8652.3"sv;
        auto result = details::parsing::parse<float>(str);
        ASSERT_TRUE(result);
        ASSERT_NEAR(*result, -8652.3, 10e5);
    }
    {
        constexpr auto str = "-8652"sv;
        constexpr auto result = details::parsing::parse<int32_t>(str);
        ASSERT_TRUE(result);
        static_assert(result.value() == -8652);
    }
}

TEST(parse_single, SupportedTypesTest_cv) {
    constexpr auto str = "63"sv;
    {
        auto result = details::parsing::parse<const double>(str);
        ASSERT_TRUE(result);
        ASSERT_EQ(*result, 63);
    }
    {
        constexpr auto result = details::parsing::parse<volatile uint16_t>(str);
        ASSERT_TRUE(result);
        ASSERT_EQ(*result, 63);
    }
    {
        constexpr auto result = details::parsing::parse<const uint16_t>(str);
        ASSERT_TRUE(result);
        static_assert(result.value() == 63);
    }
}

TEST(parse_single, WrongTypesTest) {
    {  // int -> uint = error
        constexpr auto str = "-8652"sv;
        constexpr auto result = details::parsing::parse<uint32_t>(str);
        static_assert(!result.has_value());
        ASSERT_FALSE(result);
        std::println("WrongTypesTest: check err = {}, fmt = {}", result.error().message, result.error().input);
    }

    {  // double -> float = error
        auto str = std::format("{}", std::numeric_limits<double>::min());
        auto result = details::parsing::parse<float>(str);
        ASSERT_FALSE(result);
        std::println("WrongTypesTest: check err = {}, fmt = {}", result.error().message, result.error().input);
    }
}

using ValidTypes = std::tuple<int8_t, int16_t, int32_t, int64_t, uint8_t, uint16_t, uint32_t, uint64_t, double, float,
                              bool, std::string_view, std::string>;

TEST(format_validation, ValidTypes_empty_fmt) {
    [&]<typename... Ts>(std::tuple<Ts...>) {
        ([&] { ASSERT_TRUE(format::validate<Ts>("").has_value()); }(), ...);
    }(ValidTypes{});
}

TEST(format_validation, ValidTypes_with_fmt) {

    ASSERT_TRUE(format::validate<bool>(format::placeholder::boolean).has_value());

    ASSERT_TRUE(format::validate<int32_t>(format::placeholder::decimal_s).has_value());
    ASSERT_TRUE(format::validate<uint32_t>(format::placeholder::decimal_u).has_value());

    ASSERT_TRUE(format::validate<double>(format::placeholder::floating).has_value());
    ASSERT_TRUE(format::validate<float>(format::placeholder::floating).has_value());

    ASSERT_TRUE(format::validate<std::string>(format::placeholder::text).has_value());
    ASSERT_TRUE(format::validate<std::string_view>(format::placeholder::text).has_value());
}

TEST(parse_inputs, ValidTypes_with_fmt) {
    constexpr auto input{"What a big string, it's 5.4 long"};
    constexpr auto format{"What a big {}, it's {} long"};
    auto inputs = details::parsing::parse_sources(input, format);
    ASSERT_TRUE(inputs);
    using InputTypes = std::tuple<std::string, double>;
    [&]<typename... Ts>(std::tuple<Ts...> tup) {
        auto res = details::parsing::parse_inputs<Ts...>(*inputs, std::index_sequence_for<Ts...>{});
        ASSERT_TRUE(res);
        ASSERT_EQ(std::get<0>(*res), "string");
        ASSERT_EQ(std::get<1>(*res), 5.4);
    }(InputTypes{});
}
