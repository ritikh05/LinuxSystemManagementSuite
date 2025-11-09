#include "SystemMonitor.h"
#include <iostream>
#include <fstream>
#include <thread>
#include <chrono>
#include <string>
#include <sstream>

namespace SystemMonitor {

static float getCPUUsage() {
    std::ifstream file("/proc/stat");
    std::string cpu;
    long user, nice, system, idle;
    file >> cpu >> user >> nice >> system >> idle;
    static long prevIdle = 0, prevTotal = 0;
    long total = user + nice + system + idle;
    long totalDiff = total - prevTotal;
    long idleDiff = idle - prevIdle;
    prevTotal = total;
    prevIdle = idle;
    if (totalDiff == 0) return 0.0f;
    return (100.0f * (totalDiff - idleDiff)) / totalDiff;
}

static float getMemoryUsage() {
    std::ifstream meminfo("/proc/meminfo");
    std::string key;
    long memTotal = 0, memAvailable = 0;
    while (meminfo >> key) {
        if (key == "MemTotal:") meminfo >> memTotal;
        else if (key == "MemAvailable:") { meminfo >> memAvailable; break; }
    }
    if (memTotal == 0) return 0.0f;
    return ((float)(memTotal - memAvailable) / memTotal) * 100.0f;
}

void showStats() {
    std::cout << "---- System Monitor ----\n";
    std::cout << "Press Ctrl+C to stop.\n";

    while (true) {
        float cpu = getCPUUsage();
        float mem = getMemoryUsage();
        std::cout << "\rCPU Usage: " << cpu << "%   Memory Usage: " << mem << "%" << std::flush;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

} // namespace SystemMonitor
