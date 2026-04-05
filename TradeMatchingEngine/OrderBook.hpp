#pragma once

#include <map>
#include <list>
#include <unordered_map>
#include <optional>
#include <tuple>
#include <iostream>


struct Order
{
    int orderId;
    bool isBuy;
    double price;
    int qty;
};

struct Trade
{
    int buyOrderId;
    int sellOrderId;
    double price;
    int qty;
};
