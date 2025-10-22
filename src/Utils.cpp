#include "Utils.h"
#include <iostream>
#include <fstream>
#include <chrono>
#include <ctime>
#include <iomanip>

void logToFile(const std::string& filename, const std::string& line) {
    std::ofstream f(filename, std::ios::app);
    if (!f.is_open()) return;
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    f << std::put_time(std::localtime(&t), "%F %T") << " | " << line << std::endl;
}
