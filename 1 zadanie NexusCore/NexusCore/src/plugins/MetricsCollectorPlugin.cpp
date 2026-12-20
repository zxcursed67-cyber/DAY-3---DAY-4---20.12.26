#include "nexus/plugins/MetricsCollectorPlugin.hpp"

#include <exception>
#include <string>

namespace nexus::plugins {

void MetricsCollectorPlugin::initialize(core::IEventBus& bus, core::ILogger& logger) {
    logger_ = &logger;
    logger_->log(core::LogLevel::Info, name(), "Инициализация плагина сбора статистики");

    bus.subscribe("device.registered", [this](const core::DomainEvent&) {
        std::lock_guard<std::mutex> lock(mtx_);
        ++devicesRegistered_;
    });

    bus.subscribe("telemetry.updated", [this](const core::DomainEvent& ev) {
        auto sep = ev.payload.find(':');
        if (sep == std::string::npos) {
            return;
        }
        try {
            const double temp = std::stod(ev.payload.substr(sep + 1));
            std::lock_guard<std::mutex> lock(mtx_);
            ++telemetryPackets_;
            if (!hasTemp_ || temp < minTemp_) {
                minTemp_ = temp;
            }
            if (!hasTemp_ || temp > maxTemp_) {
                maxTemp_ = temp;
            }
            hasTemp_ = true;
        } catch (const std::exception&) {
        }
    });
}

void MetricsCollectorPlugin::shutdown() {
    std::lock_guard<std::mutex> lock(mtx_);
    if (logger_) {
        const double minTemp = hasTemp_ ? minTemp_ : 0.0;
        const double maxTemp = hasTemp_ ? maxTemp_ : 0.0;
        logger_->log(core::LogLevel::Info, name(),
                     "Итоговая сводка: устройств=" + std::to_string(devicesRegistered_) +
                     ", телеметрических пакетов=" + std::to_string(telemetryPackets_) +
                     ", минимальная температура=" + std::to_string(minTemp) +
                     ", максимальная температура=" + std::to_string(maxTemp));
    }
}

}
