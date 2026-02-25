#pragma once

#include <string_view>
#include <optional>

#include "logger/logger.hpp"

namespace util {
/**
 * @brief Преобразует строку в уровень логов.
 *
 * Принимает любые регистровые варианты: "debug", "DEBUG", "DeBuG" …
 * Возвращает std::nullopt, если строка не распознана.
 */
[[nodiscard]] constexpr std::optional<logger::Level>
parseLevel(std::string_view token) noexcept {
    auto lowered = [](char c1, char c2) {
        return
            std::tolower(static_cast<unsigned char>(c1)) ==
            std::tolower(static_cast<unsigned char>(c2));
    };

    // Хочется избегать создания временных std::string.
    if (token.size() == 5 && std::equal(token.begin(), token.end(), "debug", lowered)) {
        return logger::Level::Debug;
    }
    
    if (token.size() == 4 && std::equal(token.begin(), token.end(), "info", lowered)) {
        return logger::Level::Info;
    }
    
    if (token.size() == 5 && std::equal(token.begin(), token.end(), "error", lowered)) {
        return logger::Level::Error;
    }

    return std::nullopt;
}

} // namespace util