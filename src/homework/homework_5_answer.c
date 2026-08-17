#include <stdio.h>
#include <string.h>

#include "utils/log.h"
#include "core/event.h"

#ifdef _WIN32
#include <windows.h>
#define sleep_ms(ms) Sleep((DWORD)(ms))
#else
#include <unistd.h>
#define sleep_ms(ms) usleep((ms) * 1000)
#endif

typedef enum {
    SHOOTER_IDLE = 0,
    SHOOTER_COOLING,
    SHOOTER_JAM_PROTECT,
} shooter_state_t;

static shooter_state_t current_state = SHOOTER_IDLE;
static int cooldown_remaining = 0;
static int jam_remaining = 0;

static void handle_fire(event_t *evt) {
    if (current_state == SHOOTER_IDLE) {
        current_state = SHOOTER_COOLING;
        cooldown_remaining = 10;
        log_info("shooter fire, cooling");
    } else {
        log_info("shooter busy, ignore fire");
    }
}

static void handle_jam(event_t *evt) {
    if (current_state != SHOOTER_JAM_PROTECT) {
        current_state = SHOOTER_JAM_PROTECT;
        cooldown_remaining = 0;
        jam_remaining = 5;
        log_info("shooter jam, protect");
    }
}

static void handle_clear(event_t *evt) {
    if (current_state == SHOOTER_JAM_PROTECT) {
        current_state = SHOOTER_IDLE;
        log_info("shooter clear, idle");
    }
}

static void shooter_update(void) {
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
        jam_remaining--;
        if (jam_remaining <= 0) {
            current_state = SHOOTER_IDLE;
            log_info("shooter jam cleared");
        }
        break;
    default:
        break;
    }
}

int main(void) {
    event_subscribe(EVENT_SHOOTER_FIRE, handle_fire);
    event_subscribe(EVENT_SHOOTER_JAM, handle_jam);
    event_subscribe(EVENT_SHOOTER_CLEAR, handle_clear);

    char line[128];
    while (1) {
        if (fgets(line, sizeof(line), stdin) != NULL) {
            line[strcspn(line, "\n")] = '\0';

            if (strcmp(line, "shooter fire") == 0) {
                event_t evt = {0};
                evt.type = EVENT_SHOOTER_FIRE;
                event_publish(&evt);
            } else if (strcmp(line, "shooter jam") == 0) {
                event_t evt = {0};
                evt.type = EVENT_SHOOTER_JAM;
                event_publish(&evt);
            } else if (strcmp(line, "shooter clear") == 0) {
                event_t evt = {0};
                evt.type = EVENT_SHOOTER_CLEAR;
                event_publish(&evt);
            }
        }

        event_process();
        shooter_update();
        sleep_ms(100);
    }
    return 0;
}
