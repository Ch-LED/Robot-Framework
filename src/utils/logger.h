#pragma once

// Logging abstraction: modules depend on ILogger, not on the concrete
// LogService, so the implementation can be swapped without touching modules.
class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void info(const char* fmt, ...) = 0;
    virtual void error(const char* fmt, ...) = 0;
};

class LogService : public ILogger {
public:
    void info(const char* fmt, ...) override;
    void error(const char* fmt, ...) override;
};
