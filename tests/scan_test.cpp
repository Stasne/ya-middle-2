#include <print>

#include "scan.hpp"
#include "types.hpp"

#include <gtest/gtest.h>

// TEST(ScanTest, SimpleTest) {
//     auto result = scan<std::string>("number", "{}");
//     ASSERT_FALSE(result);
// }

TEST(ScanTest, SimpleTest2) {
    // auto result = scan<std::string, int8_t, float, bool, uint64_t, double>("number, 6, 43.4, true, 243432432,
    // 999.554",
    //                                                                        "{}, {}, {}, {}, {}, {}");

    auto result = scan<std::string, double, int64_t>("string1 is <string1>, val2 is <15.2> and val 3 is <8466>",
                                                     "string1 is <{}>, val2 is <{}> and val 3 is <{}>");
    ASSERT_TRUE(result);

    // details::scan_result<int, float> res{12, 55.3};
    // for (int i = 0; i < result->first.size(); ++i) {
    //     std::println("<{}>    |    <{}>", res->first[i], res->second[i]);
    // }
    // auto [i, f] = res.values();
    // std::println("int = {}, float = {}", i, f);
}
