#include "thread_pool/thread_pool.hpp"
#include <optional>

namespace dispatcher::thread_pool {

ThreadPool::ThreadPool(std::shared_ptr<queue::PriorityQueue> queue, size_t threadCount) : tasks_(queue) {
    workers_.reserve(threadCount);
    for (size_t i = 0; i < threadCount; ++i) {
        workers_.emplace_back(&ThreadPool::Worker, this);
    }
}
ThreadPool::~ThreadPool() {
    tasks_->shutdown();

    for (auto &worker : workers_) {
        if (worker.joinable()) {
            worker.join();
        }
    }
}

void ThreadPool::Worker() {
    while (true) {
        auto task = tasks_->pop();
        if (!task) {
            return;
        }
        (*task)();
    }
}

}  // namespace dispatcher::thread_pool
