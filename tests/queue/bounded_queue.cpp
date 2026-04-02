#include <gtest/gtest.h>
#include <memory>
#include <optional>
#include <stdexcept>
#include <thread>

#include "queue/bounded_queue.hpp"

namespace dq = dispatcher::queue;

namespace {

void TestTask() {}

}  // namespace

TEST(BoundedQueueCheck, ConstructorSuccessCheck) { EXPECT_NO_THROW(dq::BoundedQueue queue(10)); }

TEST(BoundedQueueCheck, ConstructorFailCheck) { EXPECT_THROW(dq::BoundedQueue queue(0), std::invalid_argument); }

TEST(BoundedQueueCheck, PopEmptyCheck) {
    dq::BoundedQueue queue(1);
    EXPECT_EQ(queue.try_pop(), std::nullopt);
}

TEST(BoundedQueueCheck, PushPopCheck) {
    dq::BoundedQueue queue(1);

    queue.push(TestTask);

    auto func = queue.try_pop();
    ASSERT_TRUE(func.has_value());

    // void (*raw_ptr)() = func.value().target<void (*)()>();
    auto raw_ptr = *func.value().target<void (*)()>();
    ASSERT_EQ(raw_ptr, &TestTask);

    ASSERT_EQ(queue.try_pop(), std::nullopt);
}

TEST(BoundedQueueCheck, PushOverflowCheck) {
    std::atomic_bool added = false;
    std::unique_ptr queue = std::make_unique<dq::BoundedQueue>(1);

    queue->push(TestTask);

    std::jthread thread([&] {
        queue->push(TestTask);
        added = true;
    });

    sleep(1);

    ASSERT_FALSE(added.load());
    queue.reset();
    if (thread.joinable()) {
        thread.join();
    }
}
