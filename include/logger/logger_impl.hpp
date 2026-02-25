// logger_impl.hpp
#pragma once

#include <fstream>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <chrono>
#include <string>

#include "logger.hpp"

namespace logger {

/**
 * @private
 * Реализация Logger, скрытая от пользователя.
 *
 * Внутри реализована очередь сообщений, отдельный фоновой поток,
 * атомарные флаги и кросс‑платформенный вывод времени.
 */
class Logger::Impl {
public:
    explicit Impl(const std::string& path, Level lvl);
    
    Impl(const Impl&) = delete;
    Impl& operator=(const Impl&) = delete;
    Impl(Impl&&) = delete;
    Impl& operator=(Impl&&) = delete;

    ~Impl();

    void enqueue(Message&& msg);

    void set_default_level(Level lvl) noexcept { default_level_.store(lvl); }
    Level get_default_level() const;
    
    static std::string level_to_string(Level lvl);

    void flush();

private:
    void worker_loop();


    static std::string format_time(
        const std::chrono::system_clock::time_point& tp
    );

    std::ofstream file_;
    std::atomic<Level> default_level_;
    std::atomic<bool> stop_{false};

    std::mutex q_mtx_;
    std::condition_variable q_cv_;
    std::queue<Message> q_;

    std::mutex write_mtx_;

    std::thread worker_;

};

} // namespace logger