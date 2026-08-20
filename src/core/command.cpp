#include <cstdio>
#include <iostream>
#include <optional>
#include <string>
#include <string_view>

#include "command.h"
#include "event.h"
#include "event_bus.h"

// Parse "chassis set vx vy wz". Returns nullopt when the format does not match.
static std::optional<ChassisSetTwistEvent> parse_chassis_set(std::string_view line) {
    float vx, vy, wz;
    if (sscanf(line.data(), "chassis set %f %f %f", &vx, &vy, &wz) == 3) {
        return ChassisSetTwistEvent(vx, vy, wz);
    }
    return std::nullopt;
}

void command_poll() {
    std::string line;
    if (!std::getline(std::cin, line)) {
        return;
    }

    if (line.starts_with("log ")) {
        EventBus::instance().publish(LogMessageEvent(line.substr(4)));
    } else if (line == "system ping") {
        EventBus::instance().publish(SystemPingEvent());
    } else if (auto evt = parse_chassis_set(line)) {
        EventBus::instance().publish(*evt);
    } else if (line == "gimbal found") {
        EventBus::instance().publish(GimbalTargetFoundEvent());
    } else if (line == "gimbal lost") {
        EventBus::instance().publish(GimbalTargetLostEvent());
    } else if (line == "shooter fire") {
        EventBus::instance().publish(ShooterFireEvent());
    } else if (line == "shooter jam") {
        EventBus::instance().publish(ShooterJamEvent());
    } else if (line == "shooter clear") {
        EventBus::instance().publish(ShooterClearEvent());
    } else if (line == "estop") {
        EventBus::instance().publish(EstopEvent());
    }
}
