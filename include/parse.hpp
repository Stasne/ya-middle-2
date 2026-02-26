#pragma once

#include <charconv>
#include <expected>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "format_validation.h"

namespace details {

// namespace placeholder

namespace parsing {
namespace error_text {
constexpr std::string_view invalid_bool = "Invalid BOOL value";
constexpr std::string_view invalid_argument = "Invalid argument value";
constexpr std::string_view invalid_range = "Value is out of its type range";
constexpr std::string_view unsupported_type = "Unsupported type";
constexpr std::string_view types_mismatch = "Arguments and types count mismatch";
constexpr std::string_view unknown = "Unknown error";
}  // namespace error_text

template <typename T>
constexpr std::expected<T, parse_error> parse(std::string_view in) {
    return std::unexpected{parse_error{parsing::error_text::unsupported_type, in}};
}
template <IsBool T>
constexpr std::expected<T, parse_error> parse(std::string_view in) {
    // in.to_lower() ?
    constexpr auto TrueTag = "true";
    constexpr auto FalseTag = "false";
    if (in == TrueTag) {
        return true;
    } else if (in == FalseTag) {
        return false;
    } else {
        return std::unexpected(parse_error{parsing::error_text::invalid_bool, in});
    }
}
template <IsText T>
constexpr std::expected<T, parse_error> parse(std::string_view in) {
    return std::remove_cv_t<T>{in};
}

template <typename T>
    requires IsUnsigned<T> || IsSigned<T> || IsFloating<T>
constexpr std::expected<T, parse_error> parse(std::string_view in) {
    std::remove_cv_t<T> result{};
    auto [ptr, ec] = std::from_chars(in.data(), in.data() + in.size(), result);
    if (ec == std::errc()) {
        return result;
    } else if (ec == std::errc::invalid_argument) {
        return std::unexpected(parse_error{parsing::error_text::invalid_argument, in});
    } else if (ec == std::errc::result_out_of_range) {
        return std::unexpected(parse_error{parsing::error_text::invalid_range, in});
    } else {
        return std::unexpected(parse_error{parsing::error_text::unknown, in});
    }
}

template <ValidInputType T>
constexpr std::expected<T, parse_error> parse_value_with_format(std::string_view in, std::string_view fmt) {
    return format::validate<T>(fmt).and_then([&]() { return parse<T>(in); });
}

using svvec_t = std::vector<std::string_view>;
using input_pairs_t = std::pair<svvec_t, svvec_t>;

template <size_t N, typename Tup>
constexpr std::expected<void, parse_error> approve_and_assign(Tup &tup, const svvec_t &vals, const svvec_t &fmts) {
    using value_t = std::tuple_element_t<N, Tup>;
    return parse_value_with_format<value_t>(vals[N], fmts[N])
        .and_then([&tup](auto &&val) -> std::expected<void, parse_error> {
            std::get<N>(tup) = std::forward<decltype(val)>(val);
            return {};
        });
}

template <typename... Ts, size_t... Ns>
constexpr std::expected<std::tuple<Ts...>, scan_error> parse_inputs(const input_pairs_t &inputs,
                                                                    std::index_sequence<Ns...>) {

    const auto &[placeholders, values] = inputs;
    if (auto typesCount = sizeof...(Ts); typesCount != values.size() || typesCount != placeholders.size()) {
        return std::unexpected(scan_error{std::string(parsing::error_text::types_mismatch)});
    }

    std::tuple<Ts...> result;

    std::expected<void, parse_error> assignments_result;
    ((assignments_result.has_value() ? (assignments_result = approve_and_assign<Ns>(result, values, placeholders))
                                     : assignments_result) &&
     ...);

    if (!assignments_result) {
        return std::unexpected{scan_error{std::string(assignments_result.error().message)}};
    }
    return result;
}

constexpr std::expected<input_pairs_t, scan_error> parse_sources(std::string_view in, std::string_view format) {
    std::vector<std::string_view> format_parts;  // Части формата между {}
    std::vector<std::string_view> input_parts;
    size_t start = 0;
    while (true) {
        size_t open = format.find('{', start);
        if (open == std::string_view::npos) {
            break;
        }
        size_t close = format.find('}', open);
        if (close == std::string_view::npos) {
            break;
        }

        // Если между предыдущей } и текущей { есть текст,
        // проверяем его наличие во входной строке
        if (open > start) {
            std::string_view between = format.substr(start, open - start);
            auto pos = in.find(between);
            if (in.size() < between.size() || pos == std::string_view::npos) {
                return std::unexpected(scan_error{"Unformatted text in in and format string are different"});
            }
            if (start != 0) {
                input_parts.emplace_back(in.substr(0, pos));
            }

            in = in.substr(pos + between.size());
        }

        // Сохраняем спецификатор формата (то, что между {})
        format_parts.push_back(format.substr(open + 1, close - open - 1));
        start = close + 1;
    }

    // Проверяем оставшийся текст после последней }
    if (start < format.size()) {
        std::string_view remaining_format = format.substr(start);
        auto pos = in.find(remaining_format);
        if (in.size() < remaining_format.size() || pos == std::string_view::npos) {
            return std::unexpected(scan_error{"Unformatted text in in and format string are different"});
        }
        input_parts.emplace_back(in.substr(0, pos));
        in = in.substr(pos + remaining_format.size());
    } else {
        input_parts.emplace_back(in);
    }
    return std::pair{format_parts, input_parts};
}
}  // namespace parsing

}  // namespace details
