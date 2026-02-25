#include <iostream>

#include "console.hpp"

void ConsoleInterface::printPrompt() const {
    std::cout << "> " << std::flush;
}

bool ConsoleInterface::readLine(std::string &out) {
    printPrompt();
    return static_cast<bool>(std::getline(std::cin, out));
}

void ConsoleInterface::printWelcome() const {
    std::cout <<
        "Введите сообщения. При желании укажите уровень в квадратных скобках.\n"
        "Формат: [debug|info|error] Текст сообщения\n"
        "Для выхода введите \"quit\" или нажмите Ctrl+D.\n";
}