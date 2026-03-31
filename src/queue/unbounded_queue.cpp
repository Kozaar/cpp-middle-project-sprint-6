#include "queue/unbounded_queue.hpp"

#include <functional>
#include <mutex>
#include <optional>
#include <queue>
#include <semaphore>

namespace dispatcher::queue {

void UnboundedQueue::push(DataType task) {
    std::unique_lock lock(mutex_);
    queue_.push(std::move(task));
}

std::optional<DataType> UnboundedQueue::try_pop() {
    std::unique_lock lock(mutex_);

    if (queue_.empty()) {
        return std::nullopt;
    }

    DataType result = std::move(queue_.front());
    queue_.pop();

    return result;
}

}  // namespace dispatcher::queue
