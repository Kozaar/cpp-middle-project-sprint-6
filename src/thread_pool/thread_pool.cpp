#include "thread_pool/thread_pool.hpp"
#include <exception>
#include <logger.hpp>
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
        try {
            (*task)();
        } catch (std::exception &e) {
            Logger::Get().Log(std::string("Exception occurred while executing task: ") + e.what());
        } catch (...) {
            Logger::Get().Log("An unknown exception occurred while executing task");
        }
    }
}

}  // namespace dispatcher::thread_pool
