#include <iostream>

#include <argp.h>

#include "cli.hpp"
#include "level.hpp"

using logger::Level;

const char *argp_program_version = "Simple Logger v1.0";
const char *argp_developer_mail = "archsaurus@gmail.com";

static constexpr const char *doc =
    "Simple Logger – утилита для записи журналов.\v"
    "Если опция output не указана, вывод будет направлен в файл ./sample.log.\n";

static constexpr const char *args_doc = nullptr;

static struct argp_option options[] = {
    {
        "verbose", 'v', nullptr, 0,
        "Подробный вывод (verbose)"
    },
    {
        "level", 'l', "LEVEL", 0,
        "Уровень логов (debug|info|error). По умолчанию – info"
    },
    {
        "output", 'o', "FILE",  0,
        "Файл журнала (по умолчанию – sample.log)"
    },
    { nullptr }
};

struct ParseState { CliOptions *out; };

static error_t parse_opt(int key, char *arg, struct argp_state *state) {
    ParseState *ps = static_cast<ParseState *>(state->input);
    CliOptions *opt = ps->out;

    switch (key) {
        case 'v':
            opt->verbose = true;
            break;

        case 'l':
            if (arg) {
                auto lvl = util::parseLevel(arg);
                if (lvl) opt->level = *lvl;
                else {
                    std::cerr << "Неизвестный уровень: " << arg << "\n";
                    return ARGP_ERR_UNKNOWN;
                }
            }
            break;

        case 'o':
            if (arg) opt->output = arg;
            break;

        case ARGP_KEY_ARG:
            argp_usage(state);
            break;

        default:
            return ARGP_ERR_UNKNOWN;
    }
    return 0;
}

static struct argp argp = {
    options,
    parse_opt,
    args_doc,
    doc
};

std::optional<CliOptions> parse_cli(int argc, char **argv) {
    CliOptions result;
    ParseState ps{ &result };

    error_t err = argp_parse(
        &argp, argc, argv, 0, nullptr, &ps
    );

    if (err) {
        std::cerr << "Ошибка разбора аргументов (code " << err << ")\n";
        return std::nullopt;
    }

    return result;
}
