# include "OrderBook.hpp"


/*
Matching Engine:
----------------

Types of Matching Engines-------------------
1. Centralized matching engine
Centralized matching engines offer real-time matching with remarkable speed and efficiency. Operating on a single central server, they swiftly process orders, making them ideal for high-traffic exchanges where quick matching is crucial.

2. Decentralized matching engine
Decentralized matching engines operate on a peer-to-peer network, providing resilience against attacks. While they contribute to a more secure trading environment, they might sacrifice some speed and efficiency compared to their centralized counterparts. The absence of a central server minimizes the risk of breaches, making them a safer alternative.


Order Matching Algorithms---------------------
1) First-in, first-out (FIFO)
Also known as “first-come, first-serve” (FCFS), FIFO represents the classic algorithm that prioritizes orders based on their price and creation time. When multiple orders are created at the same price, the order that arrived first gets matched first, ensuring fairness in execution.

2) Pro-Rata
The Pro-Rata algorithm adds a twist by favoring larger orders. This means that if two orders are pending at the same time and price, the one with a larger traded quantity will be executed first.

3) Time-Weighted Average Price (TWAP)
TWAP-based algorithms calculate the average price of all orders within a certain period and execute multiple trades gradually to achieve that average price. TWAP algorithms can reduce the impact of large orders by splitting them into smaller orders that will eventually reach the same average price as the initial order.
*/

class OrderBook
{
public:
    std::optional<Trade> addBuyOrder(double price, int qty)
    {
        // Trying to match with best ask
        if (!asks.empty())
        {
            auto it = asks.begin();
            if (it->first <= price) // partial or fully-filled order
            {
                Order& sellOrder = it->second.front();

                int tradeQty = std::min(qty, sellOrder.qty);
                Trade trade{nextOrderId, sellOrder.orderId, sellOrder.price, tradeQty};

                sellOrder.qty -= tradeQty;

                if (sellOrder.qty == 0) // ask qty <= buy side qty. Ask side order is filled.
                {
                    orderIndex.erase(sellOrder.orderId);
                    it->second.pop_front();

                    if (it->second.empty())
                        asks.erase(it);
                }

                return trade;
            }
        }

        // No match found, add to order book
        Order order{nextOrderId++, true, price, qty};
        bids[price].emplace_back(order);
        auto it = bids[price].end()--;
        orderIndex[order.orderId] = {true, price, it};

        return std::nullopt;
    }

    std::optional<Trade> addSellOrder(double price, int qty)
    {
        // Trying to match with best bid
        if (!bids.empty())
        {
            auto it = bids.begin();
            if (it->first >= price) // partial or fully-filled order
            {
                Order& buyOrder = it->second.front();

                int tradeQty = std::min(qty, buyOrder.qty);
                Trade trade{buyOrder.orderId, nextOrderId, buyOrder.price, tradeQty};

                buyOrder.qty -= tradeQty;

                if (buyOrder.qty == 0) // ask qty < buy side qty. Buy order is filled.
                {
                    orderIndex.erase(buyOrder.orderId);
                    it->second.pop_front();

                    if (it->second.empty())
                        asks.erase(it);
                }

                return trade;
            }
        }

        // No match found, add to order book
        Order order{nextOrderId++, false, price, qty};
        asks[price].emplace_back(order);
        auto it =  asks[price].end()--;
        orderIndex[order.orderId] = {false, price, it};

        return std::nullopt;
    }

    bool cancelOrder(int orderId)
    {
        if (!orderIndex.contains(orderId))
            return false;

        auto& side = orderIndex[orderId].

        if (orderIndex[order])
    }
    
    void printMarketDepth() const 
    {

    }

private:
    int nextOrderId = 1;

    // Buy side: highest price first
    std::map<double, std::list<Order>, std::greater<>> bids;

    // Sell side: lowest price first
    std::map<double, std::list<Order>> asks;

    // Fast cancel: orderId -> {side, price, iterator}
    std::unordered_map<int, std::tuple<bool, double, std::list<Order>::iterator>> orderIndex
};

