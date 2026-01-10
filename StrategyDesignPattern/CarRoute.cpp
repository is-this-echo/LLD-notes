#include "CarRoute.hpp"

#include <string_view>


std::string CarRoute::buildRoute(std::string_view start, std::string_view end)
{
    timeToReach = 30;
    std::string route = std::string(start) + "->" + std::string(end);

    return route;
}

int CarRoute::getETA() const
{
    return timeToReach;
}

