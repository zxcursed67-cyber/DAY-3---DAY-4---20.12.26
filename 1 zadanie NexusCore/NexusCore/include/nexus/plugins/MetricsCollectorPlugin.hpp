#pragma once

#include "nexus/core/IPlugin.hpp"

#include <mutex>

namespace nexus::plugins {

class MetricsCollectorPlugin final : public core::IPlugin {
public:
    std::string_view name() const noexcept override { return "MetricsCollectorPlugin"; }
    void initialize(core::IEventBus& bus, core::ILogger& logger) override;
    void shutdown() override;

private:
    core::ILogger* logger_ = nullptr;

    std::mutex mtx_;
    int devicesRegistered_ = 0;
    int telemetryPackets_ = 0;
    double minTemp_ = 0.0;
    double maxTemp_ = 0.0;
    bool hasTemp_ = false;
};

}
