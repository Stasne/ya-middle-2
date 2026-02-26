#pragma once

#include "types.hpp"

namespace details {

template <typename T>
concept IsBool = std::is_same_v<std::remove_cv_t<T>, bool>;
template <typename T>
concept IsUnsigned = std::is_integral_v<std::remove_cv_t<T>> && std::is_unsigned_v<std::remove_cv_t<T>> && !IsBool<T>;
template <typename T>
concept IsSigned = std::is_integral_v<std::remove_cv_t<T>> && std::is_signed_v<std::remove_cv_t<T>>;
template <typename T>
concept IsFloating = std::is_floating_point_v<std::remove_cv_t<T>>;
template <typename T>
concept IsText =
    std::is_same_v<std::remove_cv_t<T>, std::string> || std::is_same_v<std::remove_cv_t<T>, std::string_view>;

template <typename T>
concept ValidInputType = IsUnsigned<T> || IsSigned<T> || IsFloating<T> || IsBool<T> || IsText<T>;
}  // namespace details