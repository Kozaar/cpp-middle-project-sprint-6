#include <gtest/gtest.h>
#include <memory>
#include <optional>
#include <ranges>

#include "queue/unbounded_queue.hpp"

namespace dq = dispatcher::queue;

namespace {

void TestTask() {}

}  // namespace

TEST(UnboundedQueueCheck, ConstructorSuccessCheck) { EXPECT_NO_THROW(dq::UnboundedQueue queue); }

TEST(UnboundedQueueCheck, PopEmptyCheck) {
    dq::UnboundedQueue queue;
    EXPECT_EQ(queue.try_pop(), std::nullopt);
}

TEST(UnboundedQueueCheck, PushPopCheck) {
    dq::UnboundedQueue queue;

    queue.push(TestTask);

    auto func = queue.try_pop();
    ASSERT_TRUE(func.has_value());

    // void (*raw_ptr)() = func.value().target<void (*)()>();
    auto raw_ptr = *func.value().target<void (*)()>();
    ASSERT_EQ(raw_ptr, &TestTask);

    ASSERT_EQ(queue.try_pop(), std::nullopt);
}

TEST(UnboundedQueueCheck, PushManyTasksCheck) {
    const int countTasks = 1000;
    std::unique_ptr queue = std::make_unique<dq::UnboundedQueue>();

    for (int i = 0; i < countTasks; ++i) {
        queue->push(TestTask);
    }

    int addedTask = 0;
    while (true) {
        auto func = queue->try_pop();
        if (!func.has_value()) {
            break;
        }
        auto raw_ptr = *func.value().target<void (*)()>();
        ASSERT_EQ(raw_ptr, &TestTask);
        ++addedTask;
    }
    ASSERT_EQ(addedTask, countTasks);
}
