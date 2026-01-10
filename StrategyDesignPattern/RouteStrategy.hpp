#pragma once

#include <string_view>
#include <string>

class RouteStrategy
{
public:
    virtual ~RouteStrategy() = default;
    virtual std::string buildRoute(std::string_view start, std::string_view end) = 0;
    virtual int getETA() const = 0;
};