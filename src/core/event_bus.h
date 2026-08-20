#pragma once

#include <functional>
#include <typeindex>
#include <unordered_map>
#include <vector>

#include "event.h"

// Type-safe publish/subscribe bus. Subscribers register a handler for a
// concrete event type and receive a strongly-typed const reference.
class EventBus {
public:
    static EventBus& instance() {
        static EventBus bus;
        return bus;
    }

    template <typename T>
    void subscribe(std::function<void(const T&)> handler) {
        handlers_[std::type_index(typeid(T))].push_back(
            [handler](const Event* base) {
                handler(*static_cast<const T*>(base));
            });
    }

    template <typename T>
    void publish(const T& event) {
        auto it = handlers_.find(std::type_index(typeid(T)));
        if (it != handlers_.end()) {
            for (auto& h : it->second) {
                h(&event);
            }
        }
    }

private:
    EventBus() = default;
    std::unordered_map<std::type_index, std::vector<std::function<void(const Event*)>>> handlers_;
};
