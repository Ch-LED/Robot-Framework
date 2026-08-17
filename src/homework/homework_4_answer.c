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
    GIMBAL_IDLE = 0,
    GIMBAL_TRACKING,
    GIMBAL_LOST,
    GIMBAL_RETURNING,
} gimbal_state_t;

static gimbal_state_t current_state = GIMBAL_IDLE;

static void handle_target_found(event_t *evt) {
    if (current_state != GIMBAL_TRACKING) {
        current_state = GIMBAL_TRACKING;
        log_info("gimbal -> TRACKING");
    }
}

static void handle_target_lost(event_t *evt) {
    if (current_state == GIMBAL_TRACKING) {
        current_state = GIMBAL_LOST;
        log_info("gimbal -> LOST");
    }
}

static void handle_return_done(event_t *evt) {
    if (current_state == GIMBAL_RETURNING) {
        current_state = GIMBAL_IDLE;
        log_info("gimbal -> IDLE");
    }
}

static void gimbal_update(void) {
    switch (current_state) {
    case GIMBAL_LOST:
        log_info("target lost, returning to center");
        current_state = GIMBAL_RETURNING;
        {
            event_t evt = {0};
            evt.type = EVENT_GIMBAL_RETURN_DONE;
            event_publish(&evt);
        }
        break;
    case GIMBAL_RETURNING:
        log_info("returning to center");
        break;
    default:
        break;
    }
}

int main(void) {
    event_subscribe(EVENT_GIMBAL_TARGET_FOUND, handle_target_found);
    event_subscribe(EVENT_GIMBAL_TARGET_LOST, handle_target_lost);
    event_subscribe(EVENT_GIMBAL_RETURN_DONE, handle_return_done);

    char line[128];
    while (1) {
        if (fgets(line, sizeof(line), stdin) != NULL) {
            line[strcspn(line, "\n")] = '\0';

            if (strcmp(line, "gimbal found") == 0) {
                event_t evt = {0};
                evt.type = EVENT_GIMBAL_TARGET_FOUND;
                event_publish(&evt);
            } else if (strcmp(line, "gimbal lost") == 0) {
                event_t evt = {0};
                evt.type = EVENT_GIMBAL_TARGET_LOST;
                event_publish(&evt);
            }
        }

        event_process();
        gimbal_update();
        sleep_ms(100);
    }
    return 0;
}
