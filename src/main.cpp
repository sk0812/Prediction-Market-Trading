#include "OrderBook.hpp"
#include <iostream>

int main() {
    pm::OrderBook book;

    // Register the callback BEFORE trading starts to capture all execution events.
    // If we registered this later, we would miss the trades triggered by Order #4.
    book.setTradeCallback([](const pm::Trade& t) {
        std::cout
            << "TRADE MATCHED:"
            << " Taker=" << t.taker_order_id
            << " Maker=" << t.maker_order_id
            << " Px=" << t.price
            << " Qty=" << t.quantity
            << " Ts=" << t.timestamp
            << "\n";
    });

    // Phase 1: Resting Liquidity
    // Invariant: Bids must be sorted by Price (Desc) then Time (Asc).
    book.addOrder(pm::Order(1, 50, 10, pm::Side::BUY, 100)); 
    book.addOrder(pm::Order(2, 50, 5, pm::Side::BUY, 200));  // Same price, later time -> should match second
    book.addOrder(pm::Order(3, 45, 20, pm::Side::BUY, 300)); // Lower price -> deeper in book
    book.print();

    // Phase 2: Crossing the Spread
    // Incoming Sell @ 48 should match against Buy @ 50.
    // Logic Check: 12 qty should clear Order #1 (10) and partially fill Order #2 (2).
    book.addOrder(pm::Order(4, 48, 12, pm::Side::SELL, 400));
    book.print();

    return 0;
}