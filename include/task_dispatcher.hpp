#pragma once

#include <memory>

#include "queue/priority_queue.hpp"
#include "thread_pool/thread_pool.hpp"
#include "types.hpp"

namespace dispatcher {

class TaskDispatcher {
public:
    TaskDispatcher(const size_t thread_count, const std::unordered_map<TaskPriority, queue::QueueOptions> &options = {
                                                  {TaskPriority::High, {.bounded = true, .capacity = 1000}},
                                                  {TaskPriority::Normal, {.bounded = false}}});

    void schedule(TaskPriority priority, queue::DataType task);
    ~TaskDispatcher();

private:
    std::shared_ptr<queue::PriorityQueue> queue_;
    thread_pool::ThreadPool threadPool_;
};

}  // namespace dispatcher