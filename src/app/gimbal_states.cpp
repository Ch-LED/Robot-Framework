#include "gimbal_states.h"

#include <typeinfo>

#include "core/event_bus.h"
#include "hw/gimbal_hw.h"
#include "utils/log.h"

void GimbalIdleState::handle_event(GimbalContext& ctx, const Event& event) {
    if (typeid(event) == typeid(GimbalTargetFoundEvent)) {
        log_info("gimbal -> TRACKING");
        ctx.change_state(std::make_unique<GimbalTrackingState>());
    }
}

void GimbalIdleState::update(GimbalContext& ctx) {}

void GimbalTrackingState::handle_event(GimbalContext& ctx, const Event& event) {
    if (typeid(event) == typeid(GimbalTargetLostEvent)) {
        log_info("gimbal -> LOST");
        ctx.change_state(std::make_unique<GimbalLostState>());
    } else if (typeid(event) == typeid(EstopEvent)) {
        log_info("gimbal estop, returning");
        ctx.change_state(std::make_unique<GimbalReturningState>());
        EventBus::instance().publish(GimbalReturnDoneEvent());
    }
}

void GimbalTrackingState::update(GimbalContext& ctx) {}

void GimbalLostState::handle_event(GimbalContext& ctx, const Event& event) {
    if (typeid(event) == typeid(EstopEvent)) {
        log_info("gimbal estop, returning");
        ctx.change_state(std::make_unique<GimbalReturningState>());
        EventBus::instance().publish(GimbalReturnDoneEvent());
    }
}

void GimbalLostState::update(GimbalContext& ctx) {
    log_info("target lost, returning to center");
    gimbal_hw_set_angle(0.0f, 0.0f);
    ctx.change_state(std::make_unique<GimbalReturningState>());
    EventBus::instance().publish(GimbalReturnDoneEvent());
}

void GimbalReturningState::handle_event(GimbalContext& ctx, const Event& event) {
    if (typeid(event) == typeid(GimbalReturnDoneEvent)) {
        log_info("gimbal -> IDLE");
        ctx.change_state(std::make_unique<GimbalIdleState>());
    }
}

void GimbalReturningState::update(GimbalContext& ctx) {
    log_info("returning to center");
}

GimbalContext::GimbalContext() : state_(std::make_unique<GimbalIdleState>()) {}

void GimbalContext::change_state(std::unique_ptr<GimbalState> s) {
    state_ = std::move(s);
}

void GimbalContext::handle_event(const Event& event) {
    state_->handle_event(*this, event);
}

void GimbalContext::update() {
    state_->update(*this);
}
