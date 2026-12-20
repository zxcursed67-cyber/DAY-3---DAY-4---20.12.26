#include "nexus/infra/MockCommandDispatcher.hpp"

namespace nexus::infra {

core::Result<void> MockCommandDispatcher::dispatch(const core::DeviceCommand& command) {
    (void)command;
    return core::Result<void>::Ok();
}

}
