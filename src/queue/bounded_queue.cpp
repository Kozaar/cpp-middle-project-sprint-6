#include "queue/bounded_queue.hpp"

namespace dispatcher::queue {

BoundedQueue::BoundedQueue(int capacity) : capacity_(capacity) {}

void BoundedQueue::push(DataType task) {
    {
        std::unique_lock lock(mutex_);
        not_full_.wait(lock, [this] { return q_.size() < capacity_; });
        q_.push(std::move(task));
    }

    not_empty_.notify_one();
}

std::optional<DataType> BoundedQueue::try_pop() {
    DataType result;
    {
        std::unique_lock lock(mutex_);

        not_empty_.wait(lock, [this] { return !q_.empty(); });
        if (q_.empty()) {
            return result;
        }

        result = std::move(q_.front());
        q_.pop();
    }

    not_full_.notify_one();
    return result;
}

// BoundedQueue::~BoundedQueue() {
//     // not_full_.notify_all();
//     // not_empty_.notify_all();
// }

}  // namespace dispatcher::queue
