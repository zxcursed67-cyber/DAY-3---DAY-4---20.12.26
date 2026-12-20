#include "nexus/services/ControlService.hpp"

namespace nexus::services {

ControlService::ControlService(core::IDeviceRepository& repo,
                               core::ICommandDispatcher& dispatcher,
                               core::IEventBus& bus,
                               core::ILogger& logger)
    : repo_(repo), dispatcher_(dispatcher), bus_(bus), logger_(logger) {}

core::Result<void> ControlService::sendCommand(const core::DeviceCommand& command) {
    auto devRes = repo_.findById(command.deviceId);
    if (!devRes.isOk()) {
        logger_.log(core::LogLevel::Error, "ControlService",
                    "Устройство не найдено: " + command.deviceId);
        return core::Result<void>::Fail(devRes.error());
    }

    if (devRes.value().status == core::DeviceStatus::Offline) {
        logger_.log(core::LogLevel::Warn, "ControlService",
                    "Команда отклонена — устройство в статусе Offline: " + command.deviceId);
        return core::Result<void>::Fail("Устройство находится в статусе Offline");
    }

    auto res = dispatcher_.dispatch(command);
    if (!res.isOk()) {
        logger_.log(core::LogLevel::Error, "ControlService",
                    "Команда отклонена диспетчером: " + res.error());
        return res;
    }

    logger_.log(core::LogLevel::Info, "ControlService",
                "Команда " + command.commandName + " отправлена на " + command.deviceId);
    bus_.publish({"command.dispatched", command.deviceId + ":" + command.commandName});
    return core::Result<void>::Ok();
}

}
