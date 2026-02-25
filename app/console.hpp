#pragma once

#include <string>

#include "level.hpp"

class ConsoleInterface {
public:
    /** @brief Вывести приглашение и считать строку. Возвращает false при EOF. */
    bool readLine(std::string &out);

    /** @brief Вывести подсказку перед вводом. */
    void printPrompt() const;

    /** @brief Вывести стартовое сообщение. */
    void printWelcome() const;
};
