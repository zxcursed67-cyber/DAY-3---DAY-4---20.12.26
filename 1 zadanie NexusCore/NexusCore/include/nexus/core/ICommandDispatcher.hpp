#pragma once

#include "Result.hpp"
#include "Types.hpp"

namespace nexus::core {

class ICommandDispatcher {
public:
    virtual ~ICommandDispatcher() = default;
    virtual Result<void> dispatch(const DeviceCommand& command) = 0;
};

}
