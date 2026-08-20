#pragma once

class Module {
public:
    const char* name;

    Module(const char* n);
    virtual ~Module() = default;
    virtual int init() = 0;
    virtual void update() = 0;
};
