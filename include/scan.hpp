#pragma once

#include "parse.hpp"
#include "types.hpp"

//     template <typename T>
// void fillTheTuple(std::string_view in, std::string_view fmt) {
//     std::println(" passed Ts type = {}", typeid(T).name());
//  }
// template <size_t N, typename T, typename... Rest>
// void test_impl(std::vector<std::string_view> in, std::vector<std::string_view> fmt) {
//     // std::println("{} )type is {}", N, typeid(T).name());
//     auto res = details::parse_value_with_format<T>(in[N], fmt[N]);
//     if (!res) {
//         // wtf?
//         std::println("SHIIIIIITT");
//         return;
//     }
//     std::println("{}) parsed type {} to val = {}", N, typeid(T).name(), *res);
//     if constexpr (sizeof...(Rest) > 0) {
//         test_impl<N + 1, Rest...>(in, fmt);
//     }
// }
// template <std::size_t N>
// void test_impl(std::vector<std::string_view> in, std::vector<std::string_view> fmt) {
//     // конец рекурсии
// }
// template <typename... Rest>
// void test(std::vector<std::string_view> in, std::vector<std::string_view> fmt) {
//     test_impl<0, Rest...>(in, fmt);
// }

// template <size_t N, typename T, typename... Ts>
template <typename T>
auto parse_impl(details::svvec in, details::svvec fmt) {

    std::println(" __");

    auto res = details::parse_value_with_format<T>(in[0], fmt[0]);
    if (!res) {
        std::println("ERROR while parsing : ", res.error().message);
        return T{};
    }

    return res.value();
}

template <typename... Ts>
std::expected<details::scan_result<Ts...>, details::scan_error> scan(std::string_view input, std::string_view format) {
    auto argsPairs = details::parse_sources(input, format);
    if (!argsPairs) {
        return std::unexpected(details::scan_error{"Incompatible input-format"});
    }
    if (sizeof...(Ts) != argsPairs->first.size() || sizeof...(Ts) != argsPairs->second.size()) {
        return std::unexpected(details::scan_error{"Passed types count mismatch format"});
    }

    std::tuple<Ts...> result;
    const auto &vals = argsPairs->first;   // vector<std::string_view>
    const auto &fmts = argsPairs->second;  // vector<std::string_view>
    bool success{true};
    [&]<size_t... Ns>(std::index_sequence<Ns...>) {
        (success && ... && [&]() {
            auto res = details::parse_value_with_format<Ts>(vals[Ns], fmts[Ns]);
            if (!res) {
                return false;
            }
            std::get<Ns>(result) = res.value();
            return true;
        }());
    }(std::index_sequence_for<Ts...>{});
    if (!success) {
        return std::unexpected(details::scan_error{"Dumb implementation"});
    }
    return {std::move(result)};
}

// Александр Камордин (с)
// // Главная шаблонная функция scan, агрегирующая результаты работы parse_value_with_format для всех плейсхолдеров
// template <typename... Ts>
//     requires(details::ScanAllowedType<Ts> && ...)
// [[nodiscard]] details::scan_expected<Ts...> scan(std::string_view input, std::string_view format) {
//     using tuple_t = std::tuple<details::pure_t<Ts>...>;
//     return details::parse_sources<Ts...>(input, format)
//         .and_then([](details::source_parts parts) -> details::scan_expected<Ts...> {
//             auto &[format_parts, input_parts] = parts;
//             return details::parse_all<tuple_t>(input_parts, format_parts, std::index_sequence_for<Ts...>{})
//                 .transform(
//                     []<typename U>(U &&t) { return details::scan_result<details::pure_t<Ts>...>{std::forward<U>(t)};
//                     });
//         });
// }

// template <typename T>
// [[nodiscard]] parse_expected<T> parse_value_with_format(std::string_view input, std::string_view fmt) {
//     return validate_format_specifier<T>(fmt).and_then([&]() -> parse_expected<T> { return parse_value<T>(input); });
// }

// // Парсим I-й элемент из входных данных и сохраняем в tuple
// template <std::size_t I, typename Tuple>
// [[nodiscard]] std::expected<void, scan_error> parse_at(Tuple &result, const std::vector<std::string_view> &inputs,
//                                                        const std::vector<std::string_view> &formats) {
//     using T = std::tuple_element_t<I, Tuple>;
//     return parse_value_with_format<T>(inputs[I], formats[I])
//         .and_then([&]<typename V>(V &&val) -> std::expected<void, scan_error> {
//             std::get<I>(result) = std::forward<V>(val);
//             return {};
//         });
// }

// // Обход всех индексов через index_sequence с fold expression
// template <typename Tuple, std::size_t... Is>
// [[nodiscard]] std::expected<Tuple, scan_error> parse_all(const std::vector<std::string_view> &inputs,
//                                                          const std::vector<std::string_view> &formats,
//                                                          std::index_sequence<Is...>) {
//     Tuple result{};
//     std::expected<void, scan_error> status{};
//     ((status.has_value() ? (status = parse_at<Is>(result, inputs, formats)) : status), ...);
//     if (!status) {
//         return std::unexpected(std::move(status).error());
//     }
//     return result;
// }