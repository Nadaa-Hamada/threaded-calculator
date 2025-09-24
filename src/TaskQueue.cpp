#include "TaskQueue.h"

void TaskQueue::push(const std::string& task) {
    std::lock_guard<std::mutex> lock(mtx_);
    queue_.push(task);
    cv_.notify_one();
}

std::string TaskQueue::pop() {
    std::unique_lock<std::mutex> lock(mtx_);
    // wait until queue is not empty
    cv_.wait(lock, [this]{ return !queue_.empty(); });
    std::string task = queue_.front();
    queue_.pop();
    return task;
}

bool TaskQueue::empty() const {
    std::lock_guard<std::mutex> lock(mtx_);
    return queue_.empty();
}
