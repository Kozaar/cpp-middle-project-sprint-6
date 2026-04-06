#include <atomic>
#include <gtest/gtest.h>
#include <memory>
#include <optional>
#include <stdexcept>
#include <thread>
#include <unordered_map>

#include "queue/priority_queue.hpp"

namespace d = dispatcher;
namespace dq = dispatcher::queue;

namespace {

const dq::PriorityOptions defaultOptions = {{d::TaskPriority::High, {.bounded = true, .capacity = 1}},
                                            {d::TaskPriority::Normal, {.bounded = false}}};

void TestTask() {}
void PriorityTestTask() {}

}  // namespace

TEST(PriorityQueueCheck, ConstructorSuccessCheck) { EXPECT_NO_THROW(dq::PriorityQueue queue(defaultOptions)); }

TEST(PriorityQueueCheck, ConstructorFailCheck) {
    const dq::PriorityOptions badOptions = {{d::TaskPriority::High, {.bounded = true, .capacity = 0}},
                                            {d::TaskPriority::Normal, {.bounded = false}}};

    EXPECT_THROW(dq::PriorityQueue queue({}), std::invalid_argument);
    EXPECT_THROW(dq::PriorityQueue queue(badOptions), std::invalid_argument);
}

TEST(PriorityQueueCheck, NotExistPriorityCheck) {
    dq::PriorityQueue queue({{d::TaskPriority::Normal, {.bounded = false}}});

    EXPECT_THROW(queue.push(d::TaskPriority::High, TestTask), std::runtime_error);
}

TEST(PriorityQueueCheck, PopEmptyCheck) {
    dq::PriorityQueue queue(defaultOptions);
    std::optional<dq::DataType> task;
    std::jthread thread([&] { task = queue.pop(); });

    sleep(1);
    EXPECT_EQ(task, std::nullopt);

    queue.shutdown();
    if (thread.joinable()) {
        thread.join();
    }
    EXPECT_EQ(task, std::nullopt);
}

TEST(PriorityQueueCheck, PushPopCheck) {
    dq::PriorityQueue queue(defaultOptions);

    queue.push(d::TaskPriority::Normal, TestTask);
    queue.shutdown();
    queue.push(d::TaskPriority::Normal, TestTask);

    auto func = queue.pop();
    ASSERT_TRUE(func.has_value());

    auto raw_ptr = *func.value().target<void (*)()>();
    ASSERT_EQ(raw_ptr, &TestTask);

    ASSERT_EQ(queue.pop(), std::nullopt);
}

TEST(PriorityQueueCheck, PriorityPushPopCheck) {
    dq::PriorityQueue queue(defaultOptions);

    queue.push(d::TaskPriority::Normal, TestTask);
    queue.push(d::TaskPriority::High, PriorityTestTask);
    queue.shutdown();

    auto func = queue.pop();
    ASSERT_TRUE(func.has_value());

    auto raw_ptr = *func.value().target<void (*)()>();
    ASSERT_EQ(raw_ptr, &PriorityTestTask);

    func = queue.pop();
    ASSERT_TRUE(func.has_value());

    raw_ptr = *func.value().target<void (*)()>();
    ASSERT_EQ(raw_ptr, &TestTask);

    ASSERT_EQ(queue.pop(), std::nullopt);
}
