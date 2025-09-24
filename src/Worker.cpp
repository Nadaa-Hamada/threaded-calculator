#include "Worker.h"
#include <sstream>
#include <stdexcept>

Worker::Worker(TaskQueue& taskQueue, TaskQueue& resultQueue)
    : tasks_(taskQueue), results_(resultQueue), running_(false) {}

void Worker::start() {
    running_ = true;
    workerThread_ = std::thread(&Worker::processTasks, this);
}

void Worker::stop() {
    running_ = false;
    // push dummy task to unblock pop
    tasks_.push("STOP");
    if (workerThread_.joinable()) workerThread_.join();
}

void Worker::processTasks() {
    while (running_) {
        std::string expr = tasks_.pop();
        if (expr == "STOP") break;

        double res = evaluateExpression(expr);
        results_.push(expr + " = " + std::to_string(res));
    }
}

// Very simple expression evaluator: a op b (like "3 + 5")
double Worker::evaluateExpression(const std::string& expr) {
    std::istringstream iss(expr);
    double a,b; char op;
    if (!(iss >> a >> op >> b)) throw std::runtime_error("Invalid expression");
    switch(op) {
        case '+': return a+b;
        case '-': return a-b;
        case '*': return a*b;
        case '/': return b!=0 ? a/b : 0;
        default: throw std::runtime_error("Unknown operator");
    }
}
