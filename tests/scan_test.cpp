#include <print>

#include "scan.hpp"
#include "types.hpp"

#include <gtest/gtest.h>

// TEST(ScanTest, SimpleTest) {
//     auto result = scan<std::string>("number", "{}");
//     ASSERT_FALSE(result);
// }

TEST(ScanTest, SimpleTest2) {
    auto result = scan<std::string>("number", "{}");
    ASSERT_FALSE(result);

    auto res = details::parse_sources("number is 45.3 string is YOO", "number is {u} string is {s}");

    // details::scan_result<int, float> res{12, 55.3};
    for (int i = 0; i < res->first.size(); ++i) {
        std::println("<{}>    |    <{}>", res->first[i], res->second[i]);
    }
    // auto [i, f] = res.values();
    // std::println("int = {}, float = {}", i, f);
}