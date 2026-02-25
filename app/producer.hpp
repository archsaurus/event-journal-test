#pragma once
#include <atomic>
#include <thread>
#include <queue>
#include <mutex>

#include <condition_variable>

#include "logger/logger.hpp"

struct UiMessage {
    logger::Level lvl;
    std::string   text;
};

/**
 * @brief Обёртка основного потока.
 *
 * При вызове деструктора гарантирует корректное завершение потока.
 */
class MessageProducer {
public:
    explicit MessageProducer(logger::Logger &logger);
    ~MessageProducer(); // join() + уведомление

    /** @brief Добавить сообщение в очередь. */
    void push(UiMessage &&msg);

    /** @brief Остановить поток после обработки всех сообщений. */
    void finish();

private:
    void threadFunc();

    logger::Logger &logger_;
    std::queue<UiMessage> queue_;
    std::mutex mtx_;
    std::condition_variable cv_;
    std::atomic_bool finished_{false};
    std::thread worker_;
};
