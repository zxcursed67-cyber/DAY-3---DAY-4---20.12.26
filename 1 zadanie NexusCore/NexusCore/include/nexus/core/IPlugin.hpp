#pragma once

#include "IEventBus.hpp"
#include "ILogger.hpp"

#include <string_view>

namespace nexus::core {

class IPlugin {
public:
    virtual ~IPlugin() = default;
    virtual std::string_view name() const noexcept = 0;
    virtual void initialize(IEventBus& bus, ILogger& logger) = 0;
    virtual void shutdown() = 0;
};

}
