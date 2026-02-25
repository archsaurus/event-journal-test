// logger.cpp
#include "logger/logger.hpp"
#include "logger/logger_impl.hpp"

namespace logger {

Logger::Logger(
    const std::string& file_path, Level default_lvl
): pimpl_(std::make_unique<Impl>(file_path, default_lvl)) {}

Logger::Logger(Logger&&) noexcept = default;
Logger& Logger::operator=(Logger&&) noexcept = default;

Logger::~Logger() = default;

void Logger::set_default_level(Level lvl) noexcept {
    pimpl_->set_default_level(lvl);
}

/**
 * @brief Добавляем сообщение в журнал.
 *
 * Фильтрация уровня происходит в `push` (чтобы клиент мог увидеть,
 * что сообщение отбрасывается без лишних затрат). Затем делегируем
 * в `Impl::enqueue`.
 */
void Logger::push(logger::Message &&msg) {
    if (
        static_cast<int>(msg.lvl) < static_cast<int>(pimpl_->get_default_level())
    ) { return; }

    pimpl_->enqueue(std::move(msg));
}

/**
 * @brief Сбросить всё, что уже записано в файл.
 *
 * Блокирует запись, чтобы гарантировать согласованность.
 */
void Logger::flush() {
    pimpl_->flush();
}

} // namespace logger