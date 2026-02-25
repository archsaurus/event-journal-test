#pragma once

#include <string>
#include <chrono>
#include <atomic>
#include <memory>

namespace logger {

/**
 * @brief Уровни важности сообщения.
 */
enum class Level : int {
    Debug = 0,
    Info  = 1,
    Error = 2
};

/**
 * @brief Сообщение, которое попадает в журнал.
 *
 * Хранит уровень, время создания и текст.
 */
struct Message {
    Level lvl;
    std::string text;
    std::chrono::system_clock::time_point ts;

    Message(
        Level l,
        std::string t,
        std::chrono::system_clock::time_point when = std::chrono::system_clock::now()
    ): lvl(l), ts(when), text(std::move(t)) {}

};

/**
 * @brief Основной класс журнала.
 *
 * Потокобезопасен, использует отдельный фоновой поток для записи.
 */
class Logger {
public:
    /**
     * @param file_path Путь к файлу журнала (открывается в режиме append).
     * @param default_lvl Минимальный уровень, который будет записываться.
     *
     * @throws std::runtime_error если файл открыть не удалось.
     */
    explicit Logger(
        const std::string& file_path,
        Level default_lvl = Level::Info
    );

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    Logger(Logger&&) noexcept;
    Logger& operator=(Logger&&) noexcept;

    ~Logger();

    void set_default_level(Level lvl) noexcept;

    /**
     * @brief Поместить сообщение в очередь.
     *
     * Сообщения с уровнем ниже текущего `default_level` игнорируются.
     */
    void push(Message&& msg);

    void flush();

private:
    struct Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace logger
