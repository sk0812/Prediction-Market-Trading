#pragma once
#include <cstdint>

namespace pm {

enum class Side { BUY, SELL };

struct Order {
    uint64_t id;
    
    // Using fixed-point arithmetic (e.g., 1000 = $0.10) to avoid floating-point errors.
    uint64_t price;
    uint64_t quantity;
    
    // Mutable state: Tracks partial fills during matching. 
    // This value decreases as the order trades; if 0, the order is removed.
    uint64_t remaining_quantity;
    
    Side side;
    
    // Measured in nanoseconds to ensure granular FIFO priority in high-throughput scenarios.
    uint64_t timestamp; 

    Order(uint64_t id, uint64_t price, uint64_t quantity, Side side, uint64_t timestamp)
        : id(id), price(price), quantity(quantity), remaining_quantity(quantity), side(side), timestamp(timestamp) {}
};

} // namespace pm
