#pragma once
#include "queue/queue.hpp"
#include <condition_variable>
#include <mutex>
#include <queue>

namespace dispatcher::queue {

class UnboundedQueue : public IQueue {
public:
    UnboundedQueue() = default;

    void push(std::function<void()> task) override;

    [[nodiscard]] std::optional<std::function<void()>> try_pop() override;

    ~UnboundedQueue() override = default;

private:
    std::queue<DataType> queue_;
    std::mutex mutex_;
};

}  // namespace dispatcher::queue