#pragma once

#include <chrono>

#include "log.h"

// RAII timer: logs elapsed time on destruction. Business code stays clean —
// the timing/logging concern is handled by the framework, not the module.
class ScopedTimer {
public:
    ScopedTimer(const char* n) : name_(n), start_(std::chrono::steady_clock::now()) {}

    ~ScopedTimer() {
        auto end = std::chrono::steady_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start_).count();
        log_info("%s took %lld ms", name_, ms);
    }

private:
    const char* name_;
    std::chrono::steady_clock::time_point start_;
};
