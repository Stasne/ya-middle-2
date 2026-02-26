#pragma once
#include <tuple>
namespace details {

// Класс для хранения ошибки неуспешного сканирования

struct scan_error {
    std::string message;
};
struct parse_error {
    std::string_view input;
    std::string_view message;
};

// Шаблонный класс для хранения результатов успешного сканирования

template <typename... Ts>
struct scan_result {
    std::tuple<Ts...> args;
    auto values() const { return args; }
};

}  // namespace details
