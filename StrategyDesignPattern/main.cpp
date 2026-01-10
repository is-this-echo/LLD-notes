#include "Navigator.hpp"
#include "CarRoute.hpp"
#include "BusRoute.hpp"
#include "CycleRoute.hpp"
#include "WalkingRoute.hpp"

#include <iostream>
#include <memory>

int main()
{
    std::unique_ptr<RouteStrategy> easyWay = std::make_unique<CarRoute>();
    std::unique_ptr<RouteStrategy> mediumWay= std::make_unique<BusRoute>();
    std::unique_ptr<RouteStrategy> harWay = std::make_unique<CycleRoute>();
    std::unique_ptr<RouteStrategy> insaneWay = std::make_unique<WalkingRoute>();

    std::string_view from = "Fujikawaguciko";
    std::string_view to = "Kyoto";

    Navigator nav(std::move(easyWay));
    nav.findRoute(from, to);

    nav.setStrategy(std::move(mediumWay));
    nav.findRoute(from, to);

    return 0;
}
