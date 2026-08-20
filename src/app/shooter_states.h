#pragma once

#include <memory>

#include "core/event.h"

class ShooterContext;

class ShooterState {
public:
    virtual ~ShooterState() = default;
    virtual void handle_event(ShooterContext& ctx, const Event& event) = 0;
    virtual void update(ShooterContext& ctx) = 0;
};

class ShooterIdleState : public ShooterState {
public:
    void handle_event(ShooterContext& ctx, const Event& event) override;
    void update(ShooterContext& ctx) override;
};

class ShooterCoolingState : public ShooterState {
public:
    ShooterCoolingState();
    void handle_event(ShooterContext& ctx, const Event& event) override;
    void update(ShooterContext& ctx) override;

private:
    int cooldown_remaining_;
};

class ShooterJamProtectState : public ShooterState {
public:
    void handle_event(ShooterContext& ctx, const Event& event) override;
    void update(ShooterContext& ctx) override;
};

class ShooterContext {
public:
    ShooterContext();
    void change_state(std::unique_ptr<ShooterState> s);
    void handle_event(const Event& event);
    void update();

private:
    std::unique_ptr<ShooterState> state_;
};
