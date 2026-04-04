#include <gtest/gtest.h>
#include <memory>
#include <ranges>

#include "task_dispatcher.hpp"
#include "types.hpp"

namespace d = dispatcher;

TEST(TaskDispatcherCheck, OneTaskCheck) {
    d::TaskDispatcher dispatcher(1);
    std::atomic_bool executed = false;

    dispatcher.schedule(d::TaskPriority::High, [&] { executed = true; });

    sleep(1);

    ASSERT_TRUE(executed);
}

TEST(TaskDispatcherCheck, PriorityTaskCheck) {
    d::TaskDispatcher dispatcher(1);
    std::vector<d::TaskPriority> executed;
    std::vector<d::TaskPriority> expected{d::TaskPriority::High, d::TaskPriority::High, d::TaskPriority::Normal};

    dispatcher.schedule(d::TaskPriority::High, [&] {
        executed.push_back(d::TaskPriority::High);
        // time for scheduling other tasks
        sleep(1);
    });

    dispatcher.schedule(d::TaskPriority::Normal, [&] { executed.push_back(d::TaskPriority::Normal); });

    dispatcher.schedule(d::TaskPriority::High, [&] { executed.push_back(d::TaskPriority::High); });

    sleep(2);

    ASSERT_EQ(executed.size(), expected.size());
    for (size_t i = 0; i < expected.size(); ++i) {
        ASSERT_EQ(executed[i], expected[i]);
    }
}

TEST(TaskDispatcherCheck, OrderExecutionCheck) {
    d::TaskDispatcher dispatcher(1);
    std::vector<int> executed;
    std::vector<int> expected{1, 2, 3};

    dispatcher.schedule(d::TaskPriority::High, [&] {
        executed.push_back(1);
        // time for scheduling other tasks
        sleep(1);
    });

    dispatcher.schedule(d::TaskPriority::High, [&] { executed.push_back(2); });
    dispatcher.schedule(d::TaskPriority::High, [&] { executed.push_back(3); });

    sleep(2);

    ASSERT_EQ(executed.size(), expected.size());
    for (size_t i = 0; i < expected.size(); ++i) {
        ASSERT_EQ(executed[i], expected[i]);
    }
}

TEST(TaskDispatcherCheck, ExecuteAfterDestructorCheck) {
    std::unique_ptr dispatcher = std::make_unique<d::TaskDispatcher>(1);
    std::vector<int> executed;
    std::vector<int> expected{1, 2, 3};

    dispatcher->schedule(d::TaskPriority::High, [&] {
        executed.push_back(1);
        // time for scheduling other tasks
        sleep(1);
    });

    dispatcher->schedule(d::TaskPriority::High, [&] { executed.push_back(2); });
    dispatcher->schedule(d::TaskPriority::High, [&] { executed.push_back(3); });

    dispatcher.reset();
    sleep(2);

    ASSERT_EQ(executed.size(), expected.size());
    for (size_t i = 0; i < expected.size(); ++i) {
        ASSERT_EQ(executed[i], expected[i]);
    }
}
