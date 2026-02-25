// main.cpp
#include <cstdlib>
#include <iostream>

#include <string_view>

#include "cli.hpp"
#include "console.hpp"
#include "producer.hpp"
#include "logger/logger.hpp"

int main(int argc, char **argv) {
    auto cli_opt = parse_cli(argc, argv);

    if (!cli_opt) return 0;

    const auto &opt = *cli_opt;

    logger::Logger logger(opt.output.value_or("sample.log"), opt.level);
    MessageProducer producer(logger);

    ConsoleInterface ui;
    ui.printWelcome();

    std::string line;
    while (ui.readLine(line)) {
        if (line.empty()) continue;
        if (line == "quit") break;

        logger::Level lvl = opt.level;
        std::string   text = line;

        if (!line.empty() && line.front() == '[') {
            auto closing = line.find(']');
            if (closing != std::string::npos) {
                auto token = std::string_view{line}.substr(1, closing - 1);

                if (auto parsed = util::parseLevel(token)) {
                    lvl  = *parsed;
                    text = std::string{line}.substr(closing + 1);
                }
            }
        }

        producer.push(UiMessage{lvl, std::move(text)});
        logger.flush();
    }

    producer.finish();
    logger.flush();

    return EXIT_SUCCESS;
}
