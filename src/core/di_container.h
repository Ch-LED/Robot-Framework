#pragma once

#include <memory>
#include <typeindex>
#include <unordered_map>

// Minimal dependency injection container. Services are registered under their
// interface type and resolved by modules that depend on the abstraction.
class DIContainer {
public:
    static DIContainer& instance() {
        static DIContainer container;
        return container;
    }

    template <typename T>
    void register_service(std::shared_ptr<T> service) {
        services_[std::type_index(typeid(T))] = std::static_pointer_cast<void>(service);
    }

    template <typename T>
    std::shared_ptr<T> resolve() {
        auto it = services_.find(std::type_index(typeid(T)));
        if (it != services_.end()) {
            return std::static_pointer_cast<T>(it->second);
        }
        return nullptr;
    }

private:
    DIContainer() = default;
    std::unordered_map<std::type_index, std::shared_ptr<void>> services_;
};
