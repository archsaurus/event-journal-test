#pragma once

#include <string>
#include <optional>

#include "logger/logger.hpp"

struct CliOptions {
    bool verbose = false;
    logger::Level level = logger::Level::Info;
    std::optional<std::string> output = "sample.log";
};

/**
 * @brief Парсит аргументы командной строки, используя GNU argp.
 *
 * @param argc количество аргументов (обычно из main)
 * @param argv массив аргументов (обычно из main)
 * @return std::optional<CliOptions> – пустой, если пользователь запросил
 *         `--help`/`--version` (argp уже вывел их) или произошла ошибка.
 */
[[nodiscard]] std::optional<CliOptions> parse_cli(int argc, char **argv);
