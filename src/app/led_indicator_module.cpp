#include "led_indicator_module.h"

#include "core/event.h"
#include "core/event_bus.h"
#include "utils/log.h"

static void handle_chassis_twist(const ChassisSetTwistEvent& evt) {
    log_info("LED on");
}

static void handle_chassis_stop(const ChassisStopEvent& evt) {
    log_info("LED off");
}

LedIndicatorModule::LedIndicatorModule() : Module("led_indicator") {}

int LedIndicatorModule::init() {
    EventBus::instance().subscribe<ChassisSetTwistEvent>(handle_chassis_twist);
    EventBus::instance().subscribe<ChassisStopEvent>(handle_chassis_stop);
    return 0;
}

void LedIndicatorModule::update() {}

LedIndicatorModule led_indicator_instance;
