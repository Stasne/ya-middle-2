#pragma once
#include <tuple>
namespace details {

// Класс для хранения ошибки неуспешного сканирования

struct scan_error {
    std::string message;
};

// Шаблонный класс для хранения результатов успешного сканирования

template <typename... Ts>
struct scan_result {
    scan_result(std::tuple<Ts...> tuppey) : args(tuppey) {}
    scan_result(Ts &&...ins) { args = std::tuple<Ts...>(ins...); }
    std::tuple<Ts...> args;
    auto values() const { return args; }
};

}  // namespace details
