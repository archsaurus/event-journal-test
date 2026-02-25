#include "producer.hpp"

MessageProducer::MessageProducer(logger::Logger &logger):
    logger_{logger}, worker_{ &MessageProducer::threadFunc, this } {}

MessageProducer::~MessageProducer() {
    finish();

    if (worker_.joinable()) {
        worker_.join();
    }

}

void MessageProducer::push(UiMessage &&msg) {
    {
        std::lock_guard<std::mutex> lk(mtx_);
        queue_.push(std::move(msg));
    }

    cv_.notify_one();

}

void MessageProducer::finish() {
    finished_.store(true);
    cv_.notify_one();

}

void MessageProducer::threadFunc() {
    while (true) {
        std::unique_lock<std::mutex> lk(mtx_);

        cv_.wait(lk, [&]{
            return finished_.load() || !queue_.empty();
        });

        if (finished_.load() && queue_.empty()) {
            break;
        }

        UiMessage msg = std::move(queue_.front());
        queue_.pop();
        lk.unlock();

        logger_.push(logger::Message{msg.lvl, std::move(msg.text)});
    }

}
