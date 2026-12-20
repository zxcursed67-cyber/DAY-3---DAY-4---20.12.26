#include "nexus/app/ServiceContainer.hpp"
#include "nexus/infra/ConsoleLogger.hpp"
#include "nexus/infra/FileLogger.hpp"
#include "nexus/infra/CompositeLogger.hpp"
#include "nexus/infra/SyncEventBus.hpp"
#include "nexus/infra/InMemoryDeviceRepo.hpp"
#include "nexus/infra/MockCommandDispatcher.hpp"
#include "nexus/services/TelemetryService.hpp"
#include "nexus/services/ControlService.hpp"
#include "nexus/plugins/ThresholdAlertPlugin.hpp"
#include "nexus/plugins/MetricsCollectorPlugin.hpp"

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    using namespace nexus;

    app::ServiceContainer container;

    auto& console = container.registerSingleton<infra::ConsoleLogger, infra::ConsoleLogger>();
    auto& file    = container.registerSingleton<infra::FileLogger, infra::FileLogger>("nexus.log");

    auto& composite = container.registerSingleton<core::ILogger, infra::CompositeLogger>();
    composite.addLogger(console);
    composite.addLogger(file);

    auto& bus        = container.registerSingleton<core::IEventBus, infra::SyncEventBus>();
    auto& repo       = container.registerSingleton<core::IDeviceRepository, infra::InMemoryDeviceRepo>();
    auto& dispatcher = container.registerSingleton<core::ICommandDispatcher, infra::MockCommandDispatcher>();

    auto& telemetry = container.registerSingleton<services::TelemetryService, services::TelemetryService>(
        repo, bus, composite);
    auto& control = container.registerSingleton<services::ControlService, services::ControlService>(
        repo, dispatcher, bus, composite);

    container.addPlugin(std::make_unique<plugins::ThresholdAlertPlugin>(80.0));
    container.addPlugin(std::make_unique<plugins::MetricsCollectorPlugin>());
    container.startPlugins();

    telemetry.registerDevice("SRV-01", "Главный вычислительный узел");
    telemetry.processPacket({"SRV-01", 45.2, 12.1, 1700000100});
    telemetry.processPacket({"SRV-01", 84.7, 12.0, 1700000200});

    control.sendCommand({"SRV-01", "REBOOT", "operator"});

    repo.save(core::Device{"OFF-01", "Резервный узел", core::DeviceStatus::Offline, 0.0});
    control.sendCommand({"OFF-01", "COOLING_ON", "operator"});

    container.stopPlugins();
    return 0;
}
