#pragma once

#include <charconv>
#include <expected>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "types.hpp"

namespace details {

namespace placeholder {
constexpr std::string_view boolean = "%b";
constexpr std::string_view decimal_s = "%d";
constexpr std::string_view floating = "%f";
constexpr std::string_view decimal_u = "%u";
constexpr std::string_view text = "%s";
}  // namespace placeholder

template <typename T>
concept IsUnsigned_v = std::is_integral_v<std::remove_cv_t<T>> && std::is_unsigned_v<std::remove_cv_t<T>>;
template <typename T>
concept IsSigned_v = std::is_integral_v<std::remove_cv_t<T>> && std::is_signed_v<std::remove_cv_t<T>>;
template <typename T>
concept IsFloating_v = std::is_floating_point_v<std::remove_cv_t<T>>;
template <typename T>
concept IsBool_v = std::is_same_v<std::remove_cv_t<T>, bool>;  // m?
template <typename T>
concept IsText_v = std::is_same_v<std::remove_cv_t<T>, std::string>;  // m?

template <typename T>
concept ValidType = IsUnsigned_v<T> || IsSigned_v<T> || IsFloating_v<T> || IsBool_v<T> || IsText_v<T>;

template <typename T>
    requires(!ValidType<T>)
bool checkFormatType(std::string_view fmt) {
    return false;
}
template <ValidType T>
constexpr bool checkFormatType(std::string_view fmt) {
    return fmt.empty() ||                                         //
           (fmt == placeholder::decimal_s && IsSigned_v<T>) ||    //
           (fmt == placeholder::decimal_u && IsUnsigned_v<T>) ||  //
           (fmt == placeholder::floating && IsFloating_v<T>) ||   //
           (fmt == placeholder::boolean && IsBool_v<T>) ||        //
           (fmt == placeholder::text && IsText_v<T>);
}

// std::println("TYPE CHECKFAILED. in=<{}> . fmt=<{}>", in, fmt);
template <ValidType T>
constexpr std::expected<T, scan_error> parse_value_with_format(std::string_view in, std::string_view fmt) {
    if (!checkFormatType<T>(fmt)) {
        return std::unexpected(scan_error{"Type is not supported, or fmt string is bad"});
    }

    if constexpr (IsBool_v<T>) {
        constexpr auto TrueTag = "true";
        constexpr auto FalseTag = "false";
        if (in == TrueTag) {
            return true;
        }
        if (in == FalseTag) {
            return false;
        }
        return std::unexpected(scan_error{"Invalid bool value"});
    } else if constexpr (IsText_v<T>) {
        return T{in};
    } else {
        T result{};
        auto [ptr, ec] = std::from_chars(in.data(), in.data() + in.size(), result);

        if (ec == std::errc()) {
            return result;
        } else if (ec == std::errc::invalid_argument) {
            constexpr std::string_view InvalidArgument_text{};
            return std::unexpected(scan_error{std::string("This is not a number: ") + std::string(in)});
        } else if (ec == std::errc::result_out_of_range) {
            return std::unexpected(scan_error{std::string("Value is out of limit: ") + std::string(in) +
                                              std::string(" is not in [") +
                                              std::to_string(std::numeric_limits<T>::min()) + std::string(":") +
                                              std::to_string(std::numeric_limits<T>::max()) + std::string("]")

            });
        }
    }
    return std::unexpected(scan_error{"Parsing ERROR: wtf was that?"});
}

constexpr std::expected<std::pair<std::vector<std::string_view>, std::vector<std::string_view>>, scan_error>
parse_sources(std::string_view in, std::string_view format) {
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

}  // namespace details