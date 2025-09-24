#ifndef WORKER_H
#define WORKER_H

#include "TaskQueue.h"
#include <queue>
#include <string>
#include <thread>
#include <atomic>

// Worker thread: takes tasks from queue, calculates them, pushes results to result queue
class Worker {
public:
    Worker(TaskQueue& taskQueue, TaskQueue& resultQueue);
    void start();
    void stop();

private:
    void processTasks(); // internal function run by thread
    double evaluateExpression(const std::string& expr); // simple math eval

    TaskQueue& tasks_;
    TaskQueue& results_;
    std::thread workerThread_;
    std::atomic<bool> running_;
};

#endif
