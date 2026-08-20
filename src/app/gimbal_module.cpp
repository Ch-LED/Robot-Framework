#include "gimbal_module.h"

#include "core/event_bus.h"

GimbalModule::GimbalModule() : Module("gimbal") {}

int GimbalModule::init() {
    EventBus::instance().subscribe<GimbalTargetFoundEvent>(
        [this](const GimbalTargetFoundEvent& evt) { context_.handle_event(evt); });
    EventBus::instance().subscribe<GimbalTargetLostEvent>(
        [this](const GimbalTargetLostEvent& evt) { context_.handle_event(evt); });
    EventBus::instance().subscribe<GimbalReturnDoneEvent>(
        [this](const GimbalReturnDoneEvent& evt) { context_.handle_event(evt); });
    EventBus::instance().subscribe<EstopEvent>(
        [this](const EstopEvent& evt) { context_.handle_event(evt); });
    return 0;
}

void GimbalModule::update() {
    context_.update();
}

GimbalModule gimbal_instance;
