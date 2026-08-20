#pragma once

#include <string>

// Event base class: each concrete event is a subclass. No enum, no union, no
// switch dispatch. New event = new subclass.
class Event {
public:
    virtual ~Event() = default;
    virtual const char* type_name() const = 0;  // for debugging/logging
};

class LogMessageEvent : public Event {
public:
    std::string message;
    LogMessageEvent(const std::string& m) : message(m) {}
    const char* type_name() const override { return "log_message"; }
};

class SystemPingEvent : public Event {
public:
    const char* type_name() const override { return "system_ping"; }
};

class ChassisSetTwistEvent : public Event {
public:
    float vx, vy, wz;
    ChassisSetTwistEvent(float vx_, float vy_, float wz_) : vx(vx_), vy(vy_), wz(wz_) {}
    const char* type_name() const override { return "chassis_set_twist"; }
};

class ChassisStopEvent : public Event {
public:
    const char* type_name() const override { return "chassis_stop"; }
};

class GimbalTargetFoundEvent : public Event {
public:
    const char* type_name() const override { return "gimbal_target_found"; }
};

class GimbalTargetLostEvent : public Event {
public:
    const char* type_name() const override { return "gimbal_target_lost"; }
};

class GimbalReturnDoneEvent : public Event {
public:
    const char* type_name() const override { return "gimbal_return_done"; }
};

class ShooterFireEvent : public Event {
public:
    const char* type_name() const override { return "shooter_fire"; }
};

class ShooterJamEvent : public Event {
public:
    const char* type_name() const override { return "shooter_jam"; }
};

class ShooterClearEvent : public Event {
public:
    const char* type_name() const override { return "shooter_clear"; }
};

class EstopEvent : public Event {
public:
    const char* type_name() const override { return "estop"; }
};
