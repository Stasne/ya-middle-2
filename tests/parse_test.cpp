// #include <print>
// #include <string_view>

// #include "parse.hpp"
// #include "types.hpp"

// #include <gtest/gtest.h>

// using namespace std::literals::string_view_literals;

// TEST(CheckFormatType, TypesFilter_no_format_str) {
//     constexpr auto str = "number"sv;
//     constexpr auto fmt = ""sv;

//     ASSERT_FALSE(details::checkFormatType<std::vector<int>>(fmt));

//     ASSERT_FALSE(details::checkFormatType<int32_t &>(fmt));
//     ASSERT_FALSE(details::checkFormatType<int32_t *>(fmt));

//     ASSERT_TRUE(details::checkFormatType<bool>(fmt));

//     ASSERT_TRUE(details::checkFormatType<char>(fmt));  // char seems int8_t for me

//     ASSERT_TRUE(details::checkFormatType<int8_t>(fmt));
//     ASSERT_TRUE(details::checkFormatType<int16_t>(fmt));
//     ASSERT_TRUE(details::checkFormatType<int32_t>(fmt));
//     ASSERT_TRUE(details::checkFormatType<int64_t>(fmt));

//     ASSERT_TRUE(details::checkFormatType<uint8_t>(fmt));
//     ASSERT_TRUE(details::checkFormatType<uint16_t>(fmt));
//     ASSERT_TRUE(details::checkFormatType<uint32_t>(fmt));
//     ASSERT_TRUE(details::checkFormatType<uint64_t>(fmt));

//     ASSERT_TRUE(details::checkFormatType<std::string>(fmt));

//     ASSERT_TRUE(details::checkFormatType<float>(fmt));
//     ASSERT_TRUE(details::checkFormatType<double>(fmt));
// }

// TEST(ParseTest, SingleFormattedParsing_no_format_str) {
//     constexpr auto str = "number"sv;
//     constexpr auto fmt = ""sv;
//     auto result1 = details::parse_value_with_format<std::string>(str, fmt);
//     ASSERT_TRUE(result1);
//     ASSERT_EQ(*result1, str);

//     constexpr auto str_bool = "true"sv;
//     auto result2 = details::parse_value_with_format<bool>(str_bool, fmt);
//     ASSERT_TRUE(result2);
//     ASSERT_EQ(*result2, true);

//     constexpr auto str_uint16 = "5468"sv;
//     auto result3 = details::parse_value_with_format<uint16_t>(str_uint16, fmt);
//     // std::println("result err = {}", result3.error().message);
//     ASSERT_TRUE(result3);
//     ASSERT_EQ(*result3, 5468);

//     constexpr auto str_double = "8465.894503"sv;
//     auto result4 = details::parse_value_with_format<double>(str_double, fmt);
//     ASSERT_TRUE(result4);
//     ASSERT_EQ(*result4, 8465.894503);
// }

// TEST(ParseTest, SingleFormattedParsing_with_format_str) {
//     {
//         constexpr auto str = "number"sv;
//         constexpr auto fmt = "%s"sv;
//         auto result1 = details::parse_value_with_format<std::string>(str, fmt);
//         ASSERT_TRUE(result1);
//         ASSERT_EQ(*result1, str);
//     }

//     {
//         constexpr auto str_bool = "true"sv;
//         constexpr auto fmt = "%b"sv;
//         auto result2 = details::parse_value_with_format<bool>(str_bool, fmt);
//         ASSERT_TRUE(result2);
//         ASSERT_EQ(*result2, true);
//     }

//     {
//         constexpr auto str_uint16 = "5468"sv;
//         constexpr auto fmt = "%u"sv;
//         auto result3 = details::parse_value_with_format<uint16_t>(str_uint16, fmt);
//         // std::println("result err = {}", result3.error().message);
//         ASSERT_TRUE(result3);
//         ASSERT_EQ(*result3, 5468);
//     }

//     {
//         constexpr auto str_double = "8465.894503"sv;
//         constexpr auto fmt = "%f"sv;
//         auto result4 = details::parse_value_with_format<double>(str_double, fmt);
//         ASSERT_TRUE(result4);
//         ASSERT_EQ(*result4, 8465.894503);
//     }

//     {
//         constexpr auto str_float = "1234.56789"sv;
//         constexpr auto fmt = "%f"sv;
//         auto result4 = details::parse_value_with_format<double>(str_float, fmt);
//         ASSERT_TRUE(result4);
//         ASSERT_EQ(*result4, 1234.56789);
//     }

//     {
//         constexpr auto str_float = "1234.56789"sv;
//         constexpr auto fmt = "bad_fmt"sv;
//         auto result4 = details::parse_value_with_format<double>(str_float, fmt);
//         ASSERT_FALSE(result4);
//         std::println("Bad fmt check err = {}", result4.error().message);
//     }
// }

// TEST(ParseTest, ConstexprTest_bool) {
//     constexpr auto str = "true"sv;
//     constexpr auto fmt = ""sv;
//     constexpr auto result = details::parse_value_with_format<bool>(str, fmt);
//     static_assert(*result == true);
// }

// TEST(ParseTest, ConstexprTest_integral) {
//     constexpr auto str = "6513"sv;
//     constexpr auto fmt = ""sv;
//     constexpr auto result = details::parse_value_with_format<uint32_t>(str, fmt);
//     static_assert(*result == 6513);
// }

// TEST(ParseTest, ConstexprTest_double) {
//     constexpr auto str = "65.213"sv;
//     constexpr auto fmt = ""sv;
//     // couldnt be calculated at compile-time
//     // std::from_chars() for floating point is not constexpr
//     auto result = details::parse_value_with_format<double>(str, fmt);
//     ASSERT_EQ(*result, 65.213);
// }
