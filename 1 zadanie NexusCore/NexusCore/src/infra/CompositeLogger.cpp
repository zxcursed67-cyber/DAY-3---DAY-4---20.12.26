#include "nexus/infra/CompositeLogger.hpp"

namespace nexus::infra {

void CompositeLogger::addLogger(core::ILogger& logger) {
    std::lock_guard<std::mutex> lock(mtx_);
    loggers_.push_back(&logger);
}

void CompositeLogger::log(core::LogLevel level, std::string_view module, std::string_view message) {

    std::vector<core::ILogger*> snapshot;
    {
        std::lock_guard<std::mutex> lock(mtx_);
        snapshot = loggers_;
    }
    for (core::ILogger* logger : snapshot) {
        logger->log(level, module, message);
    }
}

}
