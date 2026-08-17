#include "utils/log.h"
#include "core/event.h"
#include "led_indicator_module.h"

static void handle_chassis_twist(event_t *evt) {
    log_info("LED on");
}

static void handle_chassis_stop(event_t *evt) {
    log_info("LED off");
}

int led_indicator_init(void) {
    event_subscribe(EVENT_CHASSIS_SET_TWIST, handle_chassis_twist);
    event_subscribe(EVENT_CHASSIS_STOP, handle_chassis_stop);
    return 0;
}

void led_indicator_update(void) {
    // nothing periodic
}
