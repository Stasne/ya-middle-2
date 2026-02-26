#pragma once

#include "meta_helpers.h"

namespace format {

namespace placeholder {
constexpr std::string_view boolean = "%b";
constexpr std::string_view decimal_s = "%d";
constexpr std::string_view floating = "%f";
constexpr std::string_view decimal_u = "%u";
constexpr std::string_view text = "%s";
}  // namespace placeholder

template <typename T>
constexpr std::expected<void, details::parse_error> validate(std::string_view fmt) {
    static constexpr auto validation_error{"Failed to validate format for unsupported type"};
    return std::unexpected{details::parse_error{validation_error, fmt}};
}
template <details::ValidInputType T>
constexpr std::expected<void, details::parse_error> validate(std::string_view fmt) {
    using namespace details;
    if (fmt.empty() ||                                       //
        (fmt == placeholder::decimal_s && IsSigned<T>) ||    //
        (fmt == placeholder::decimal_u && IsUnsigned<T>) ||  //
        (fmt == placeholder::floating && IsFloating<T>) ||   //
        (fmt == placeholder::boolean && IsBool<T>) ||        //
        (fmt == placeholder::text && IsText<T>))
        return {};

    static constexpr auto validation_error{"Failed to validate format and type"};
    return std::unexpected{details::parse_error{validation_error, fmt}};
}
}  // namespace format
