#include <gtest/gtest.h>
#include "OrderBook.hpp"
#include "Trade.hpp"

#include <vector>

TEST(OrderBookTests, PartialFills) {
    pm::OrderBook book;
    std::vector<pm::Trade> trades;

    book.setTradeCallback([&](const pm::Trade& t) { trades.push_back(t); });

    // Add a BUY for 10
    book.addOrder(pm::Order(1, 50, 10, pm::Side::BUY, 100));

    // Add a SELL for 15 that crosses
    book.addOrder(pm::Order(2, 50, 15, pm::Side::SELL, 200));

    // Expect: 1 trade for 10
    ASSERT_EQ(trades.size(), 1);
    EXPECT_EQ(trades[0].maker_order_id, 1);
    EXPECT_EQ(trades[0].taker_order_id, 2);
    EXPECT_EQ(trades[0].price, 50);
    EXPECT_EQ(trades[0].quantity, 10);

    // Book should still have 5 units of SELL left at 50
    EXPECT_NO_THROW({
        pm::Order bestAsk = book.getBestAsk();
        EXPECT_EQ(bestAsk.price, 50);
        EXPECT_EQ(bestAsk.remaining_quantity, 5);
        EXPECT_EQ(bestAsk.side, pm::Side::SELL);
    });
}

TEST(OrderBookTests, PriceTimePriorityFIFO) {
    pm::OrderBook book;
    std::vector<pm::Trade> trades;

    book.setTradeCallback([&](const pm::Trade& t) { trades.push_back(t); });

    // Buy Order A (Price 50, Time 100)
    book.addOrder(pm::Order(1, 50, 10, pm::Side::BUY, 100));
    // Buy Order B (Price 50, Time 200)
    book.addOrder(pm::Order(2, 50, 10, pm::Side::BUY, 200));

    // Sell for 5 @ 50 crosses
    book.addOrder(pm::Order(3, 50, 5, pm::Side::SELL, 300));

    // Expect: matches with Order A first
    ASSERT_EQ(trades.size(), 1);
    EXPECT_EQ(trades[0].maker_order_id, 1);   // resting earlier order
    EXPECT_EQ(trades[0].taker_order_id, 3);
    EXPECT_EQ(trades[0].price, 50);
    EXPECT_EQ(trades[0].quantity, 5);

    // And the remaining at best bid should still be price 50, with Order A reduced
    EXPECT_NO_THROW({
        pm::Order bestBid = book.getBestBid();
        EXPECT_EQ(bestBid.price, 50);
        EXPECT_EQ(bestBid.id, 1);
        EXPECT_EQ(bestBid.remaining_quantity, 5);
    });
}

TEST(OrderBookTests, ExecutesAtRestingPrice) {
    pm::OrderBook book;
    std::vector<pm::Trade> trades;

    book.setTradeCallback([&](const pm::Trade& t) { trades.push_back(t); });

    // Resting BUY at 55
    book.addOrder(pm::Order(1, 55, 10, pm::Side::BUY, 100));

    // Incoming SELL willing at 50 (crosses)
    book.addOrder(pm::Order(2, 50, 5, pm::Side::SELL, 200));

    ASSERT_EQ(trades.size(), 1);
    EXPECT_EQ(trades[0].maker_order_id, 1);
    EXPECT_EQ(trades[0].taker_order_id, 2);

    // Matching engines typically execute at the RESTING (maker) price.
    EXPECT_EQ(trades[0].price, 55);
    EXPECT_EQ(trades[0].quantity, 5);

    // Remaining on bid should be 5
    EXPECT_NO_THROW({
        pm::Order bestBid = book.getBestBid();
        EXPECT_EQ(bestBid.price, 55);
        EXPECT_EQ(bestBid.remaining_quantity, 5);
    });
}
