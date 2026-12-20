#include "nexus/infra/FileLogger.hpp"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace nexus::infra {

FileLogger::FileLogger(std::string path)
    : out_(path, std::ios::app) {
    if (!out_.is_open()) {
        throw std::runtime_error("FileLogger: не удалось открыть файл журнала: " + path);
    }
}

void FileLogger::log(core::LogLevel level, std::string_view module, std::string_view message) {
    std::lock_guard<std::mutex> lock(mtx_);

    const auto now = std::chrono::system_clock::now();
    const std::time_t time = std::chrono::system_clock::to_time_t(now);
    std::tm localTime{};
#ifdef _WIN32
    localtime_s(&localTime, &time);
#else
    localtime_r(&time, &localTime);
#endif

    std::ostringstream timestamp;
    timestamp << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S");

    const char* tag = "[INFO]";
    if (level == core::LogLevel::Warn) {
        tag = "[WARN]";
    } else if (level == core::LogLevel::Error) {
        tag = "[ERR ]";
    }

    out_ << '[' << timestamp.str() << "] " << tag << " [" << module << "] "
         << message << '\n';
    out_.flush();
}

}
