#include "BusRoute.hpp"

#include <string_view>


std::string BusRoute::buildRoute(std::string_view start, std::string_view end)
{
    timeToReach = 70;
    std::string route = std::string(start) + "->" + "Gotemba" + "->" "Mishima" + "->" + std::string(end);

    return route;
}

int BusRoute::getETA() const
{
    return timeToReach;
}

