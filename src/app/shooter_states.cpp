#include "shooter_states.h"

#include <typeinfo>

#include "utils/log.h"

void ShooterIdleState::handle_event(ShooterContext& ctx, const Event& event) {
    if (typeid(event) == typeid(ShooterFireEvent)) {
        log_info("shooter fire, cooling");
        ctx.change_state(std::make_unique<ShooterCoolingState>());
    } else if (typeid(event) == typeid(EstopEvent)) {
        log_info("shooter estop, idle");
    }
}

void ShooterIdleState::update(ShooterContext& ctx) {}

ShooterCoolingState::ShooterCoolingState()
    : cooldown_end_(std::chrono::steady_clock::now() + std::chrono::milliseconds(3000)) {}

void ShooterCoolingState::handle_event(ShooterContext& ctx, const Event& event) {
    if (typeid(event) == typeid(ShooterJamEvent)) {
        log_info("shooter jam, protect");
        ctx.change_state(std::make_unique<ShooterJamProtectState>());
    } else if (typeid(event) == typeid(EstopEvent)) {
        log_info("shooter estop, idle");
        ctx.change_state(std::make_unique<ShooterIdleState>());
    }
}

void ShooterCoolingState::update(ShooterContext& ctx) {
    auto now = std::chrono::steady_clock::now();
    if (now >= cooldown_end_) {
        log_info("shooter cooldown done");
        ctx.change_state(std::make_unique<ShooterIdleState>());
    } else {
        auto remaining = std::chrono::duration_cast<std::chrono::milliseconds>(cooldown_end_ - now).count();
        log_info("shooter cooldown remaining: %lld ms", remaining);
    }
}

void ShooterJamProtectState::handle_event(ShooterContext& ctx, const Event& event) {
    if (typeid(event) == typeid(ShooterClearEvent)) {
        log_info("shooter clear, idle");
        ctx.change_state(std::make_unique<ShooterIdleState>());
    } else if (typeid(event) == typeid(EstopEvent)) {
        log_info("shooter estop, idle");
        ctx.change_state(std::make_unique<ShooterIdleState>());
    }
}

void ShooterJamProtectState::update(ShooterContext& ctx) {}

ShooterContext::ShooterContext() : state_(std::make_unique<ShooterIdleState>()) {}

void ShooterContext::change_state(std::unique_ptr<ShooterState> s) {
    state_ = std::move(s);
}

void ShooterContext::handle_event(const Event& event) {
    state_->handle_event(*this, event);
}

void ShooterContext::update() {
    state_->update(*this);
}
