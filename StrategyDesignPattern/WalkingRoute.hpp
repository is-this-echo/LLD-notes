#pragma once

#include "RouteStrategy.hpp"

#include <string_view>

class WalkingRoute : public RouteStrategy
{
public:
    std::string buildRoute(std::string_view start, std::string_view end) override;
    int getETA() const override;

private:
    int timeToReach{-1};
};
