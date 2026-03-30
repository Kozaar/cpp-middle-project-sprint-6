#include "queue/unbounded_queue.hpp"

#include <functional>
#include <mutex>
#include <queue>
#include <semaphore>

namespace dispatcher::queue {

void UnboundedQueue::push(DataType task) {
    std::unique_lock lock(mutex_);
    q_.push(std::move(task));
}

std::optional<DataType> UnboundedQueue::try_pop() {
    DataType result;
    {
        std::unique_lock lock(mutex_);

        if (q_.empty()) {
            return result;
        }

        result = std::move(q_.front());
        q_.pop();
    }

    return result;
}

}  // namespace dispatcher::queue
