#pragma once
#include "queue/bounded_queue.hpp"
#include "queue/unbounded_queue.hpp"
#include "types.hpp"

#include <atomic>
#include <limits>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <stdexcept>
#include <unordered_map>

namespace dispatcher::queue {

class PriorityQueue {
public:
    explicit PriorityQueue(const std::unordered_map<TaskPriority, QueueOptions> &options);

    void push(TaskPriority priority, DataType task);
    // block on pop until shutdown is called
    // after that return std::nullopt on empty queue
    [[nodiscard]] std::optional<DataType> pop();

    void shutdown();

    ~PriorityQueue();

private:
    std::unordered_map<TaskPriority, std::unique_ptr<IQueue>> queues_;
    std::condition_variable cv_;
    std::mutex mutex_;
    bool active_;
};

}  // namespace dispatcher::queue