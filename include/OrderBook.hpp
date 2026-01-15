#pragma once
#include "Order.hpp"
#include <map>
#include <deque>
#include <iostream>

namespace pm {

class OrderBook {
private:
    // Asks (Sells): Sorted Low-to-High (Default). 
    // Best Ask is the *lowest* price.
    // std::deque allows O(1) pop_front() when orders are fully filled.
    std::map<uint64_t, std::deque<Order>> Ask;

    // Bids (Buys): Sorted High-to-Low (via std::greater).
    // Best Bid is the *highest* price.
    std::map<uint64_t, std::deque<Order>, std::greater<uint64_t>> Bid;

public:
    void addOrder(const Order& order);
    Order getBestBid() const;
    Order getBestAsk() const;
    void print() const;
};


}