#include "Navigator.hpp"

#include <iostream>
#include <memory>


Navigator::Navigator(std::unique_ptr<RouteStrategy>&& strategy) : strategy_(std::move(strategy)) {}

void Navigator::setStrategy(std::unique_ptr<RouteStrategy>&& strategy)
{
    strategy_ = std::move(strategy);
}

void Navigator::findRoute(std::string_view start, std::string_view dest) const
{
    if (strategy_)
    {
        std::cout << strategy_->buildRoute(start, dest) << std::endl;
        std::cout << "Approx. time to reach destination: " << strategy_->getETA() << std::endl;
    }
    else
    {
        std::cout << "Please select a algorithm to continue! \n";
    }
}
