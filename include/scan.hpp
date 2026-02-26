#pragma once

#include "parse.hpp"
#include "types.hpp"

template <typename... Ts>
using expected_scan_result = std::expected<details::scan_result<Ts...>, details::scan_error>;
template <typename... Ts>
    requires(sizeof...(Ts) > 0)
constexpr expected_scan_result<Ts...> scan(std::string_view input, std::string_view format) {
    return details::parsing::parse_sources(input, format).and_then([&](const auto &sources) {
        return details::parsing::parse_inputs<Ts...>(sources, std::index_sequence_for<Ts...>{})
            .transform([&](auto &&res) {
                return details::scan_result<std::remove_cv_t<Ts>...>{std::forward<decltype(res)>(res)};
            });
    });
}
