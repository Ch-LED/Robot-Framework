#pragma once

#include <memory>

#include "core/event.h"

class GimbalContext;

// Each gimbal state is a subclass that owns its own data and behavior,
// replacing the C enum + switch approach.
class GimbalState {
public:
    virtual ~GimbalState() = default;
    virtual void handle_event(GimbalContext& ctx, const Event& event) = 0;
    virtual void update(GimbalContext& ctx) = 0;
};

class GimbalIdleState : public GimbalState {
public:
    void handle_event(GimbalContext& ctx, const Event& event) override;
    void update(GimbalContext& ctx) override;
};

class GimbalTrackingState : public GimbalState {
public:
    void handle_event(GimbalContext& ctx, const Event& event) override;
    void update(GimbalContext& ctx) override;
};

class GimbalLostState : public GimbalState {
public:
    void handle_event(GimbalContext& ctx, const Event& event) override;
    void update(GimbalContext& ctx) override;
};

class GimbalReturningState : public GimbalState {
public:
    void handle_event(GimbalContext& ctx, const Event& event) override;
    void update(GimbalContext& ctx) override;
};

// Holds the current state and delegates events/updates to it.
class GimbalContext {
public:
    GimbalContext();
    void change_state(std::unique_ptr<GimbalState> s);
    void handle_event(const Event& event);
    void update();

private:
    std::unique_ptr<GimbalState> state_;
};
