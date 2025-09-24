#ifndef TASKQUEUE_H
#define TASKQUEUE_H

#include <queue>
#include <string>
#include <mutex>
#include <condition_variable>

// Thread-safe queue to pass tasks (math expressions)
class TaskQueue {
public:
    void push(const std::string& task);   // add task
    std::string pop();                    // get task (blocking)
    bool empty() const;

private:
    std::queue<std::string> queue_;
    mutable std::mutex mtx_;
    std::condition_variable cv_;
};

#endif
