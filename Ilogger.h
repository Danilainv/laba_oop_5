#pragma once
#include <string>
#include <memory>
#include "LogEvent.h"
#include "ILogFormatter.h"

class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void log(const LogEvent& event) = 0;
    virtual void setFormatter(std::shared_ptr<ILogFormatter> fmt) = 0;
};