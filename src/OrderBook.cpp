#include "OrderBook.hpp"
#include <algorithm>
#include <stdexcept>

namespace pm {



Order OrderBook::getBestBid() const {
    if (!Bid.empty()) return Bid.begin()->second.front();
    throw std::runtime_error("Bid map is empty");
}

Order OrderBook::getBestAsk() const {
    if (!Ask.empty()) return Ask.begin()->second.front();
    throw std::runtime_error("Ask map is empty");
}


void OrderBook::addOrder(const Order& order) {

    Order incoming = order;

    if (incoming.side == Side::BUY) {
        // Attempt to match against Asks (Sells)
        while (!Ask.empty()) {
            const Order bestAsk = getBestAsk();

            // Price Check: If lowest Ask is too expensive, no more matches possible.
            if (bestAsk.price > incoming.price) break;

            auto bestAskIt = Ask.begin();
            auto& askQueue = bestAskIt->second;

            // Iterate through time-priority queue at this price level
            while (!askQueue.empty() && incoming.remaining_quantity > 0) {
                Order& restingAsk = askQueue.front();

                // Trade execution: Match smaller of the two quantities
                uint64_t traded = std::min(incoming.remaining_quantity, restingAsk.remaining_quantity);

                incoming.remaining_quantity -= traded;
                restingAsk.remaining_quantity -= traded;

                emitTrade(pm::Trade{
                    .taker_order_id = incoming.id,
                    .maker_order_id = restingAsk.id,
                    .price = restingAsk.price,
                    .quantity = traded,
                    .timestamp = incoming.timestamp
                });

                // Cleanup: If resting order is fully filled, remove from queue
                if (restingAsk.remaining_quantity == 0) askQueue.pop_front();
            }

            // Cleanup: If price level is empty, remove the key from map
            if (askQueue.empty()) Ask.erase(bestAskIt);

            // If incoming order fully filled, stop matching; don't add to book.
            if (incoming.remaining_quantity == 0) return;
            
        }

        // No more matches possible, rest remaining quantity in book.
        Bid[incoming.price].push_back(incoming);
        return;
    }


    if (incoming.side == Side::SELL) {
        // Attempt to match against Bids (Buys)
        while (!Bid.empty()) {
            const Order bestBid = getBestBid();

            // Price Check: If highest Bid is too low, no more matches possible.
            if (bestBid.price < incoming.price) break;

            auto bestBidIt = Bid.begin();
            auto& bidQueue = bestBidIt->second;

            while (!bidQueue.empty() && incoming.remaining_quantity > 0) {
                Order& restingBid = bidQueue.front();

                uint64_t traded = std::min(incoming.remaining_quantity, restingBid.remaining_quantity);

                incoming.remaining_quantity -=traded;
                restingBid.remaining_quantity -=traded;

                emitTrade(pm::Trade{
                    .taker_order_id = incoming.id,
                    .maker_order_id = restingBid.id,
                    .price = restingBid.price,
                    .quantity = traded,
                    .timestamp = incoming.timestamp
                });


                if (restingBid.remaining_quantity == 0) bidQueue.pop_front();
            }

            if (bidQueue.empty()) Bid.erase(bestBidIt);

            if (incoming.remaining_quantity == 0) return;
        }
        Ask[incoming.price].push_back(incoming);
        return;
    }

    throw std::runtime_error("OrderBook::addOrder - unknown side");

}

void OrderBook::print() const {
    std::cout << "\n--- Order Book ---\n";
    std::cout << "Asks:\n";
    // Iterate Asks from highest price down to best (lowest)
    for (auto it = Ask.rbegin(); it != Ask.rend(); ++it) {
        uint64_t total_qty = 0;
        for (const auto& order : it->second) total_qty += order.remaining_quantity;
        std::cout << "  Price: " << it->first << " | Qty: " << total_qty << "\n";
    }
    std::cout << "-----------\n";
    std::cout << "Bids:\n";
    // Iterate Bids from best (highest) price down
    for (const auto& [price, queue] : Bid) {
        uint64_t total_qty = 0;
        for (const auto& order : queue) total_qty += order.remaining_quantity;
        std::cout << "  Price: " << price << " | Qty: " << total_qty << "\n";
    }
    std::cout << "------------------\n";
}


}