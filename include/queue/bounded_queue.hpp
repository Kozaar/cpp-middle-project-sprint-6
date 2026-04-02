#pragma once
#include "queue/queue.hpp"
#include <atomic>
#include <condition_variable>
#include <mutex>
#include <queue>

namespace dispatcher::queue {

class BoundedQueue : public IQueue {
public:
    explicit BoundedQueue(int capacity);

    void push(DataType task) override;

    [[nodiscard]] std::optional<DataType> try_pop() override;

    ~BoundedQueue() override;

private:
    std::queue<DataType> queue_;
    std::mutex mutex_;
    // std::condition_variable not_empty_;
    // std::condition_variable not_full_;
    std::condition_variable not_full_;

    size_t capacity_;
    std::atomic_bool active_;
};

}  // namespace dispatcher::queue