#include "shooter_module.h"

#include "core/event.h"
#include "utils/log.h"

typedef enum {
    SHOOTER_IDLE = 0,
    SHOOTER_COOLING,
    SHOOTER_JAM_PROTECT,
} shooter_state_t;

static shooter_state_t current_state = SHOOTER_IDLE;
static int cooldown_remaining = 0;

static void handle_fire(event_t* evt) {
    if (current_state == SHOOTER_IDLE) {
        current_state = SHOOTER_COOLING;
        cooldown_remaining = 10;
        log_info("shooter fire, cooling");
    } else {
        log_info("shooter busy, ignore fire");
    }
}

static void handle_jam(event_t* evt) {
    if (current_state != SHOOTER_JAM_PROTECT) {
        current_state = SHOOTER_JAM_PROTECT;
        cooldown_remaining = 0;
        log_info("shooter jam, protect");
    }
}

static void handle_clear(event_t* evt) {
    if (current_state == SHOOTER_JAM_PROTECT) {
        current_state = SHOOTER_IDLE;
        log_info("shooter clear, idle");
    }
}

static void handle_estop(event_t* evt) {
    current_state = SHOOTER_IDLE;
    cooldown_remaining = 0;
    log_info("shooter estop, idle");
}

static void shooter_update_impl() {
    switch (current_state) {
    case SHOOTER_COOLING:
        cooldown_remaining--;
        if (cooldown_remaining <= 0) {
            current_state = SHOOTER_IDLE;
            log_info("shooter cooldown done");
        } else {
            log_info("shooter cooldown remaining: %d", cooldown_remaining);
        }
        break;
    case SHOOTER_JAM_PROTECT:
        break;
    default:
        break;
    }
}

ShooterModule::ShooterModule() : Module("shooter") {}

int ShooterModule::init() {
    event_subscribe(EVENT_SHOOTER_FIRE, handle_fire);
    event_subscribe(EVENT_SHOOTER_JAM, handle_jam);
    event_subscribe(EVENT_SHOOTER_CLEAR, handle_clear);
    event_subscribe(EVENT_ESTOP, handle_estop);
    return 0;
}

void ShooterModule::update() {
    shooter_update_impl();
}

ShooterModule shooter_instance;
