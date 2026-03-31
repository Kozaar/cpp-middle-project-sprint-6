#include "queue/bounded_queue.hpp"
#include <optional>

namespace dispatcher::queue {

BoundedQueue::BoundedQueue(int capacity) : capacity_(capacity) {}

void BoundedQueue::push(DataType task) {
    std::unique_lock lock(mutex_);
    queue_.push(std::move(task));
}

std::optional<DataType> BoundedQueue::try_pop() {
    std::unique_lock lock(mutex_);

    if (queue_.empty()) {
        return std::nullopt;
    }

    DataType result = std::move(queue_.front());
    queue_.pop();

    return result;
}

}  // namespace dispatcher::queue
