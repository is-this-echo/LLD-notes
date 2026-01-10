#include "CycleRoute.hpp"

#include <string_view>


std::string CycleRoute::buildRoute(std::string_view start, std::string_view end)
{
    timeToReach = 300;
    std::string route = std::string(start) + "->" + "7eleven-Gotemba" + "->" + "break-Mishima" + "->" + std::string(end);

    return route;
}

int CycleRoute::getETA() const
{
    return timeToReach;
}

