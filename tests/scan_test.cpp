#include <print>

#include "scan.hpp"
#include "types.hpp"

#include <gtest/gtest.h>

TEST(ScanTest, SimpleWorkflow_1) {
    auto result = scan<std::string, double, int64_t>("string1 is <string1>, val2 is <15.2> and val 3 is <8466>",
                                                     "string1 is <{}>, val2 is <{}> and val 3 is <{}>");
    ASSERT_TRUE(result);
    ASSERT_EQ(std::get<0>(result->values()), "string1");
    ASSERT_EQ(std::get<1>(result->values()), 15.2);
    ASSERT_EQ(std::get<2>(result->values()), 8466);
}

TEST(ScanTest, SimpleWorkflow_2) {
    constexpr auto string{"This text contains only natural values (no gay values), so it hs to be executed "
                          "compile-time, so the numbers are -5951,65412,-9,1020,-999,5"};
    constexpr auto format{"This text contains only natural values (no gay values), so it hs to be executed "
                          "compile-time, so the numbers are {%d},{%u},{%d},{%u},{%d},{%u}"};

    constexpr auto result = scan<int32_t, uint64_t, int8_t, uint16_t, int32_t, uint8_t>(string, format);

    ASSERT_TRUE(result);
    ASSERT_EQ(std::get<0>(result->values()), -5951);
    ASSERT_EQ(std::get<1>(result->values()), 65412);
    ASSERT_EQ(std::get<2>(result->values()), -9);
    ASSERT_EQ(std::get<3>(result->values()), 1020);
    ASSERT_EQ(std::get<4>(result->values()), -999);
    ASSERT_EQ(std::get<5>(result->values()), 5);
}

TEST(ScanTest, FailedScan_broken_bracers_1) {
    auto result = scan<std::string, double, int64_t>("string1 is <string1>, val2 is <15.2> and val 3 is <8466>",
                                                     "string1 is <{>, val2 is <}> and val 3 is <{}>");
    ASSERT_FALSE(result);  // ____________________________________^___________^
    std::println("FailedScan_broken_bracers_1) {}", result.error().message);
}

TEST(ScanTest, FailedScan_broken_bracers_2) {
    auto result = scan<std::string, double, int64_t>("string1 is <string1>, val2 is <15.2> and val 3 is <8466>",
                                                     "string1 is <{{}>, val2 is <}> and val 3 is <{}>");
    ASSERT_FALSE(result);  // ____________________________________^^^____________^
    std::println("FailedScan_broken_bracers_2) {}", result.error().message);
}

TEST(ScanTest, FailedScan_broken_bracers_3) {
    auto result = scan<std::string, double, int64_t>("string1 is <string1>, val2 is <15.2> and val 3 is <8466>",
                                                     "{} {} {} {} {}{}");
    ASSERT_FALSE(result);
    std::println("FailedScan_broken_bracers_3) {}", result.error().message);
}

TEST(ScanTest, FailedScan_broken_bracers_4) {
    auto result = scan<std::string, double, int64_t>("string1 is <string1>, val2 is <15.2> and val 3 is <8466>",
                                                     "{} string1 is <string1>, val2 {} is <15.2> and val 3 is {}");
    ASSERT_FALSE(result);
    std::println("FailedScan_broken_bracers_4) {}", result.error().message);
}

TEST(ScanTest, FailedScan_empty_format) {
    auto result = scan<std::string, double, int64_t>("string1 is <string1>, val2 is <15.2> and val 3 is <8466>", "");
    ASSERT_FALSE(result);
    std::println("FailedScan_empty_format) {}", result.error().message);
}

TEST(ScanTest, FailedScan_empty_vals) {
    auto result = scan<std::string, double, int64_t>("", "string1 is <{{}>, val2 is <}> and val 3 is <{}>");
    ASSERT_FALSE(result);
    std::println("FailedScan_empty_vals) {}", result.error().message);
}
