#pragma once

#include <atomic>
#include <memory>
#include <thread>
#include <vector>

#include <queue/priority_queue.hpp>

namespace dispatcher::thread_pool {

class ThreadPool {
public:
    ThreadPool(std::shared_ptr<queue::PriorityQueue> queue, size_t threadCount);
    ~ThreadPool();

private:
    void Worker();

    std::shared_ptr<queue::PriorityQueue> tasks_;
    std::vector<std::jthread> workers_;
};

}  // namespace dispatcher::thread_pool
