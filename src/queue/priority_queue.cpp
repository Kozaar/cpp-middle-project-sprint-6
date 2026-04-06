#include "queue/priority_queue.hpp"
#include "queue/bounded_queue.hpp"
#include "queue/queue.hpp"
#include <memory>
#include <mutex>
#include <optional>
#include <stdexcept>
#include <string>

namespace dispatcher::queue {

PriorityQueue::PriorityQueue(const PriorityOptions &options) : active_(true) {
    if (options.empty()) {
        throw std::invalid_argument("At least 1 queue priority must be passed for priority queue");
    }
    for (const auto &[priority, opt] : options) {
        if (opt.bounded) {
            if (!opt.capacity.has_value() || opt.capacity.value() <= 0) {
                throw std::invalid_argument("Bounded queue requires capacity");
            }
            queues_[priority] = std::make_unique<BoundedQueue>(opt.capacity.value());
        } else {
            queues_[priority] = std::make_unique<UnboundedQueue>();
        }
    }
}

void PriorityQueue::push(TaskPriority priority, DataType task) {
    std::unique_lock lock(mutex_);
    if (!active_) {
        return;
    }
    auto it = queues_.find(priority);
    if (it == queues_.end()) {
        std::string msg = "Not found queue for priority " + std::to_string(static_cast<int>(priority));
        throw std::runtime_error(msg.c_str());
    }

    it->second->push(std::move(task));

    lock.unlock();
    cv_.notify_one();
}

std::optional<DataType> PriorityQueue::pop() {
    std::unique_lock lock(mutex_);
    std::optional<DataType> task;

    auto getTask = [&] {
        for (auto &queue : queues_) {
            if ((task = queue.second->try_pop()) != std::nullopt) {
                return true;
            }
        }
        return false;
    };

    cv_.wait(lock, [&] { return getTask() || !active_; });

    return task;
}

void PriorityQueue::shutdown() {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        active_ = false;
    }
    cv_.notify_all();
}

PriorityQueue::~PriorityQueue() { shutdown(); }

}  // namespace dispatcher::queue