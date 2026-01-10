#pragma once

#include "RouteStrategy.hpp"

#include <memory>

class Navigator
{
public:
    explicit Navigator(std::unique_ptr<RouteStrategy>&& strategy = {});
    void setStrategy(std::unique_ptr<RouteStrategy>&& strategy);
    void findRoute(std::string_view, std::string_view) const;

private:
    std::unique_ptr<RouteStrategy> strategy_;
};