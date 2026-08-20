#include "led_indicator_module.h"

#include "core/event.h"
#include "utils/log.h"

static void handle_chassis_twist(event_t* evt) {
    log_info("LED on");
}

static void handle_chassis_stop(event_t* evt) {
    log_info("LED off");
}

LedIndicatorModule::LedIndicatorModule() : Module("led_indicator") {}

int LedIndicatorModule::init() {
    event_subscribe(EVENT_CHASSIS_SET_TWIST, handle_chassis_twist);
    event_subscribe(EVENT_CHASSIS_STOP, handle_chassis_stop);
    return 0;
}

void LedIndicatorModule::update() {}

LedIndicatorModule led_indicator_instance;
