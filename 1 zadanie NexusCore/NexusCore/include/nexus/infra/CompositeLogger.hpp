#pragma once

#include "nexus/core/ILogger.hpp"

#include <mutex>
#include <vector>

namespace nexus::infra {

class CompositeLogger final : public core::ILogger {
public:
    void addLogger(core::ILogger& logger);

    void log(core::LogLevel level, std::string_view module, std::string_view message) override;

private:
    std::mutex mtx_;
    std::vector<core::ILogger*> loggers_;
};

}
