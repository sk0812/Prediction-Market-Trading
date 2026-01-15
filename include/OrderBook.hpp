#pragma once
#include "Order.hpp"
#include "Trade.hpp"
#include <map>
#include <deque>
#include <iostream>
#include <functional>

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

    std::function<void(const Trade&)> on_trade_;

    void emitTrade(const Trade& t) {
        if (on_trade_) on_trade_(t);
    }



public:
    void addOrder(const Order& order);
    Order getBestBid() const;
    Order getBestAsk() const;
    void print() const;
    
    void setTradeCallback(std::function<void(const Trade&)> cb) {
        on_trade_ = std::move(cb);
    }
};


}