#include "task_dispatcher.hpp"
#include "thread_pool/thread_pool.hpp"
#include <memory>

namespace dispatcher {

TaskDispatcher::TaskDispatcher(const size_t thread_count, const queue::PriorityOptions &options)
    : queue_(std::make_shared<queue::PriorityQueue>(options)), threadPool_(queue_, thread_count) {}

void TaskDispatcher::schedule(TaskPriority priority, queue::DataType task) { queue_->push(priority, task); }

TaskDispatcher::~TaskDispatcher() { queue_->shutdown(); }

}  // namespace dispatcher