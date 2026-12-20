#pragma once

#include "nexus/core/ILogger.hpp"

#include <fstream>
#include <mutex>
#include <string>

namespace nexus::infra {

class FileLogger final : public core::ILogger {
public:
    explicit FileLogger(std::string path);

    void log(core::LogLevel level, std::string_view module, std::string_view message) override;

private:
    std::ofstream out_;
    std::mutex mtx_;
};

}