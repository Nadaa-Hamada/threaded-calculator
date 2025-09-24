// main.cpp
#include <iostream>
#include <fstream>
#include <string>
#include "TaskQueue.h"
#include "Worker.h"

int main() {
    std::ifstream inFile("input.txt");
    std::ofstream outFile("output.txt");

    if (!inFile) {
        std::cerr << "Could not open input.txt\n";
        return 1;
    }

    TaskQueue tasks;
    TaskQueue results;

    Worker worker(tasks, results);
    worker.start();

    // send all tasks
    std::string line;
    int count = 0;
    while (std::getline(inFile, line)) {
        if (!line.empty()) {
            tasks.push(line);
            ++count;
        }
    }

    // Add STOP marker to tell worker to exit
    tasks.push("STOP");

    // *** Pull results BEFORE you join the worker ***
    for (int i = 0; i < count; ++i) {
        std::string res = results.pop();
        outFile << res << "\n";
    }

    // Now wait for the worker to end cleanly
    worker.stop();

    std::cout << "Done. Results written to output.txt\n";
    return 0;
}
