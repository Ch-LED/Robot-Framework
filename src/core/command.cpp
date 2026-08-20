#include <stdio.h>
#include <string.h>

#include "command.h"
#include "event.h"

void command_poll(void) {
    char line[128];
    float vx, vy, wz;
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return;
    }
    line[strcspn(line, "\n")] = '\0';

    if (strncmp(line, "log ", 4) == 0) {
        event_t evt = {0};
        evt.type = EVENT_LOG_MESSAGE;
        strncpy(evt.data, line + 4, sizeof(evt.data) - 1);
        event_publish(&evt);
    } else if (strcmp(line, "system ping") == 0) {
        event_t evt = {0};
        evt.type = EVENT_SYSTEM_PING;
        event_publish(&evt);
    } else if (sscanf(line, "chassis set %f %f %f", &vx, &vy, &wz) == 3) {
        event_t evt = {0};
        evt.type = EVENT_CHASSIS_SET_TWIST;
        evt.vx = vx;
        evt.vy = vy;
        evt.wz = wz;
        event_publish(&evt);
    } else if (strcmp(line, "gimbal found") == 0) {
        event_t evt = {0};
        evt.type = EVENT_GIMBAL_TARGET_FOUND;
        event_publish(&evt);
    } else if (strcmp(line, "gimbal lost") == 0) {
        event_t evt = {0};
        evt.type = EVENT_GIMBAL_TARGET_LOST;
        event_publish(&evt);
    } else if (strcmp(line, "shooter fire") == 0) {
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
    } else if (strcmp(line, "estop") == 0) {
        event_t evt = {0};
        evt.type = EVENT_ESTOP;
        event_publish(&evt);
    }
}
