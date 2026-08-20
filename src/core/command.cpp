#include <stdio.h>
#include <string.h>

#include "command.h"
#include "event.h"
#include "event_bus.h"

void command_poll() {
    char line[128];
    float vx, vy, wz;
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return;
    }
    line[strcspn(line, "\n")] = '\0';

    if (strncmp(line, "log ", 4) == 0) {
        EventBus::instance().publish(LogMessageEvent(line + 4));
    } else if (strcmp(line, "system ping") == 0) {
        EventBus::instance().publish(SystemPingEvent());
    } else if (sscanf(line, "chassis set %f %f %f", &vx, &vy, &wz) == 3) {
        EventBus::instance().publish(ChassisSetTwistEvent(vx, vy, wz));
    } else if (strcmp(line, "gimbal found") == 0) {
        EventBus::instance().publish(GimbalTargetFoundEvent());
    } else if (strcmp(line, "gimbal lost") == 0) {
        EventBus::instance().publish(GimbalTargetLostEvent());
    } else if (strcmp(line, "shooter fire") == 0) {
        EventBus::instance().publish(ShooterFireEvent());
    } else if (strcmp(line, "shooter jam") == 0) {
        EventBus::instance().publish(ShooterJamEvent());
    } else if (strcmp(line, "shooter clear") == 0) {
        EventBus::instance().publish(ShooterClearEvent());
    } else if (strcmp(line, "estop") == 0) {
        EventBus::instance().publish(EstopEvent());
    }
}
