#include "WalkingRoute.hpp"

#include <string_view>


std::string WalkingRoute::buildRoute(std::string_view start, std::string_view end)
{
    timeToReach = 1200;
    std::string route = std::string(start) + "->" + "7eleven-Gotemba" + "->" + "multiple-breaks" + std::string(end);

    return route;
}

int WalkingRoute::getETA() const
{
    return timeToReach;
}

