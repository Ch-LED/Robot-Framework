#include "shooter_module.h"

#include "core/event_bus.h"

ShooterModule::ShooterModule() : Module("shooter") {}

int ShooterModule::init() {
    EventBus::instance().subscribe<ShooterFireEvent>(
        [this](const ShooterFireEvent& evt) { context_.handle_event(evt); });
    EventBus::instance().subscribe<ShooterJamEvent>(
        [this](const ShooterJamEvent& evt) { context_.handle_event(evt); });
    EventBus::instance().subscribe<ShooterClearEvent>(
        [this](const ShooterClearEvent& evt) { context_.handle_event(evt); });
    EventBus::instance().subscribe<EstopEvent>(
        [this](const EstopEvent& evt) { context_.handle_event(evt); });
    return 0;
}

void ShooterModule::update() {
    context_.update();
}

ShooterModule shooter_instance;
