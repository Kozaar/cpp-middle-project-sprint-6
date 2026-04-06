#pragma once
#include <functional>
#include <optional>

namespace dispatcher::queue {

using DataType = std::function<void()>;

struct QueueOptions {
    bool bounded;
    std::optional<int> capacity;
};

class IQueue {
public:
    virtual ~IQueue() = default;
    virtual void push(DataType task) = 0;
    virtual std::optional<DataType> try_pop() = 0;
};

}  // namespace dispatcher::queue