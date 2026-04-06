#include "queue/bounded_queue.hpp"
#include <mutex>
#include <optional>
#include <stdexcept>

namespace dispatcher::queue {

BoundedQueue::BoundedQueue(int capacity) : capacity_(capacity), active_(true) {
    if (capacity_ <= 0) {
        throw std::invalid_argument("Capacity must be > 0");
    }
}

void BoundedQueue::push(DataType task) {
    std::unique_lock lock(mutex_);

    not_full_.wait(lock, [this] { return queue_.size() < capacity_ || !active_; });

    if (!active_) {
        return;
    }

    queue_.push(std::move(task));
}

std::optional<DataType> BoundedQueue::try_pop() {
    std::unique_lock lock(mutex_);

    if (queue_.empty()) {
        return std::nullopt;
    }

    DataType result = std::move(queue_.front());
    queue_.pop();
    lock.unlock();
    not_full_.notify_one();

    return result;
}

BoundedQueue::~BoundedQueue() {
    {
        std::unique_lock<std::mutex> lock(mutex_);
        active_ = false;
    }
    not_full_.notify_all();
}

}  // namespace dispatcher::queue
