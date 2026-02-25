#include "logger/logger_impl.hpp"

#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <ctime>

namespace logger {

namespace detail {
static std::tm to_local_tm(std::time_t tt) {
    std::tm tm{};
#if defined(_WIN32) && !defined(__MINGW32__)
    localtime_s(&tm, &tt); // Windows Secure CRT
#else    
    localtime_r(&tt, &tm); // POSIX
#endif
    return tm;
}

} // namespace detail

Logger::Impl::Impl(
    const std::string& path, Level lvl
): file_(path, std::ios::app), default_level_(lvl) {
    if (!file_) {
        throw std::runtime_error("cannot open log file: " + path);
    }

    worker_ = std::thread(&Impl::worker_loop, this);
}

Logger::Impl::~Impl() {
    stop_.store(true);
    q_cv_.notify_one();

    if (worker_.joinable()) {
        worker_.join();
    }

    std::lock_guard<std::mutex> lk(write_mtx_);
    file_.flush();
}

void Logger::Impl::flush() {
    std::lock_guard<std::mutex> lk(this->write_mtx_);
    file_.flush();
}

/**
 * @brief Добавляет сообщение в очередь.
 *
 * Фильтрация уровня уже выполнена в публичном `Logger::push`,
 * поэтому здесь просто помещаем сообщение.
 */
void Logger::Impl::enqueue(Message&& msg) {
    {
        std::lock_guard<std::mutex> lk(q_mtx_);
        q_.emplace(std::move(msg));
    }
    q_cv_.notify_one();
}

void Logger::Impl::worker_loop() {
    while (true) {
        std::unique_lock<std::mutex> lk(q_mtx_);
        q_cv_.wait(lk, [&] { return stop_.load() || !q_.empty(); });

        if (stop_.load() && q_.empty())
            break;

        Message msg = std::move(q_.front());
        q_.pop();
        lk.unlock();

        std::ostringstream oss;
        oss << format_time(msg.ts)
            << " [" << level_to_string(msg.lvl) << "] "
            << msg.text << '\n';

        {
            std::lock_guard<std::mutex> wlk(write_mtx_);
            file_ << oss.str();
        }

    }

}

logger::Level Logger::Impl::get_default_level() const {
    return default_level_.load();
}

std::string Logger::Impl::level_to_string(Level lvl) {
    switch (lvl) {
        case Level::Debug: return "Debug";
        case Level::Info: return "Info";
        case Level::Error: return "Error";
        default: throw std::logic_error("Unknown level");
    }

}

/**
 * @brief Форматирует `std::chrono::system_clock::time_point`
 *        в строку вида `YYYY-MM-DD HH:MM:SS`.
 */
std::string Logger::Impl::format_time(
    const std::chrono::system_clock::time_point& tp
) {
    std::time_t tt = std::chrono::system_clock::to_time_t(tp);
    const std::tm tm = detail::to_local_tm(tt);

    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");

    return oss.str();

}

} // namespace logger