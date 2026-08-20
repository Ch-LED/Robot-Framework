#pragma once

struct RobotConfig {
    const char* robot_name;
    int tick_interval_ms;
};

extern RobotConfig g_config;

constexpr float CHASSIS_MAX_SPEED = 3.0f;
constexpr float GIMBAL_MAX_ANGLE = 90.0f;
constexpr float GIMBAL_RETURN_SPEED = 1.0f;
