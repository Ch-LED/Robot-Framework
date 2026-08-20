#include "gimbal_module.h"

#include "core/event.h"
#include "core/event_bus.h"
#include "hw/gimbal_hw.h"
#include "utils/log.h"

typedef enum {
    GIMBAL_IDLE = 0,
    GIMBAL_TRACKING,
    GIMBAL_LOST,
    GIMBAL_RETURNING,
} gimbal_state_t;

static gimbal_state_t current_state = GIMBAL_IDLE;

static void handle_target_found(const GimbalTargetFoundEvent& evt) {
    if (current_state != GIMBAL_TRACKING) {
        current_state = GIMBAL_TRACKING;
        log_info("gimbal -> TRACKING");
    }
}

static void handle_target_lost(const GimbalTargetLostEvent& evt) {
    if (current_state == GIMBAL_TRACKING) {
        current_state = GIMBAL_LOST;
        log_info("gimbal -> LOST");
    }
}

static void handle_return_done(const GimbalReturnDoneEvent& evt) {
    if (current_state == GIMBAL_RETURNING) {
        current_state = GIMBAL_IDLE;
        log_info("gimbal -> IDLE");
    }
}

static void handle_estop(const EstopEvent& evt) {
    if (current_state != GIMBAL_IDLE && current_state != GIMBAL_RETURNING) {
        current_state = GIMBAL_RETURNING;
        log_info("gimbal estop, returning");
        EventBus::instance().publish(GimbalReturnDoneEvent());
    }
}

static void gimbal_update_impl() {
    switch (current_state) {
    case GIMBAL_LOST:
        log_info("target lost, returning to center");
        current_state = GIMBAL_RETURNING;
        gimbal_hw_set_angle(0.0f, 0.0f);
        EventBus::instance().publish(GimbalReturnDoneEvent());
        break;
    case GIMBAL_RETURNING:
        log_info("returning to center");
        break;
    default:
        break;
    }
}

GimbalModule::GimbalModule() : Module("gimbal") {}

int GimbalModule::init() {
    EventBus::instance().subscribe<GimbalTargetFoundEvent>(handle_target_found);
    EventBus::instance().subscribe<GimbalTargetLostEvent>(handle_target_lost);
    EventBus::instance().subscribe<GimbalReturnDoneEvent>(handle_return_done);
    EventBus::instance().subscribe<EstopEvent>(handle_estop);
    return 0;
}

void GimbalModule::update() {
    gimbal_update_impl();
}

GimbalModule gimbal_instance;
