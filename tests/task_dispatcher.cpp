#include <atomic>
#include <chrono>
#include <gtest/gtest.h>
#include <memory>
#include <mutex>
#include <shared_mutex>
#include <thread>

#include "task_dispatcher.hpp"
#include "types.hpp"

namespace d = dispatcher;

TEST(TaskDispatcherCheck, OneTaskCheck) {
    d::TaskDispatcher dispatcher(1);
    std::atomic_bool executed = false;
    const int maxWait = 10;  // 1s

    dispatcher.schedule(d::TaskPriority::High, [&] { executed = true; });

    for (int i = 0; i < maxWait; ++i) {
        if (executed) {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    ASSERT_TRUE(executed);
}

TEST(TaskDispatcherCheck, PriorityTaskCheck) {
    d::TaskDispatcher dispatcher(1);
    std::vector<d::TaskPriority> executed;
    std::vector<d::TaskPriority> expected{d::TaskPriority::High, d::TaskPriority::High, d::TaskPriority::Normal};
    std::atomic_bool allTasksAdded = false;
    std::atomic_bool allTasksFinished = false;

    dispatcher.schedule(d::TaskPriority::High, [&] {
        allTasksAdded.wait(false);
        executed.push_back(d::TaskPriority::High);
    });

    dispatcher.schedule(d::TaskPriority::Normal, [&] {
        executed.push_back(d::TaskPriority::Normal);
        // task with normal priority must be called after all high priority tasks, so allTasksFinished flag is set here
        allTasksFinished = true;
        allTasksFinished.notify_one();
    });
    dispatcher.schedule(d::TaskPriority::High, [&] { executed.push_back(d::TaskPriority::High); });

    allTasksAdded.store(true);
    allTasksAdded.notify_one();
    allTasksFinished.wait(false);

    ASSERT_EQ(executed.size(), expected.size());
    for (size_t i = 0; i < expected.size(); ++i) {
        ASSERT_EQ(executed[i], expected[i]);
    }
}

TEST(TaskDispatcherCheck, OrderExecutionCheck) {
    d::TaskDispatcher dispatcher(1);
    std::vector<int> executed;
    std::vector<int> expected{1, 2, 3};
    std::atomic_bool allTasksAdded = false;
    std::atomic_bool allTasksFinished = false;

    dispatcher.schedule(d::TaskPriority::High, [&] {
        allTasksAdded.wait(false);
        executed.push_back(1);
    });

    dispatcher.schedule(d::TaskPriority::High, [&] { executed.push_back(2); });
    dispatcher.schedule(d::TaskPriority::High, [&] {
        executed.push_back(3);
        allTasksFinished = true;
        allTasksFinished.notify_one();
    });

    allTasksAdded = true;
    allTasksAdded.notify_one();
    allTasksFinished.wait(false);

    ASSERT_EQ(executed.size(), expected.size());
    for (size_t i = 0; i < expected.size(); ++i) {
        ASSERT_EQ(executed[i], expected[i]);
    }
}

TEST(TaskDispatcherCheck, ExecuteAfterDestructorCheck) {
    std::unique_ptr dispatcher = std::make_unique<d::TaskDispatcher>(1);
    std::vector<int> executed;
    std::vector<int> expected{1, 2, 3};
    std::atomic_bool allTasksAdded = false;
    std::atomic_bool allTasksFinished = false;

    dispatcher->schedule(d::TaskPriority::High, [&] {
        allTasksAdded.wait(false);
        executed.push_back(1);

        // time for call reset
        sleep(1);
    });

    dispatcher->schedule(d::TaskPriority::High, [&] { executed.push_back(2); });
    dispatcher->schedule(d::TaskPriority::High, [&] {
        executed.push_back(3);
        allTasksFinished = true;
        allTasksFinished.notify_one();
    });

    allTasksAdded = true;
    allTasksAdded.notify_one();
    dispatcher.reset();
    allTasksFinished.wait(false);

    ASSERT_EQ(executed.size(), expected.size());
    for (size_t i = 0; i < expected.size(); ++i) {
        ASSERT_EQ(executed[i], expected[i]);
    }
}

TEST(TaskDispatcherCheck, MultiThreadCheck) {
    const size_t maxThreads = std::max(std::thread::hardware_concurrency(), 2u);
    std::unique_ptr dispatcher = std::make_unique<d::TaskDispatcher>(maxThreads);
    std::map<std::thread::id, std::atomic_int> executed;
    std::atomic_int threadCount = 0;
    std::atomic_bool failed = false;
    std::shared_mutex mutex;
    const int countTasks = 5000;

    auto task = [&] {
        if (failed) {
            return;
        }
        {
            std::shared_lock<std::shared_mutex> readLock(mutex);
            auto it = executed.find(std::this_thread::get_id());

            if (it != executed.end()) {
                it->second.fetch_add(1);
                return;
            }
        }
        std::unique_lock<std::shared_mutex> lock(mutex);

        auto it = executed.find(std::this_thread::get_id());
        if (it != executed.end()) {
            it->second.fetch_add(1);
        } else {
            executed[std::this_thread::get_id()] = 1;
            ++threadCount;
            if (threadCount > maxThreads) {
                failed = true;
            }
        }
    };

    for (int i = 0; i < countTasks; ++i) {
        dispatcher->schedule(i % 5 ? d::TaskPriority::Normal : d::TaskPriority::High, task);
    }

    dispatcher.reset();

    ASSERT_FALSE(failed);
    ASSERT_EQ(threadCount, maxThreads);

    int sum = 0;
    for (const auto &elem : executed) {
        sum += elem.second;
        ASSERT_GT(elem.second, 0);
        ASSERT_LT(elem.second, countTasks);
    }

    ASSERT_EQ(sum, countTasks);
}
