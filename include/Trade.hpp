#pragma once
#include <cstdint>

namespace pm {

struct Trade {
    uint64_t taker_order_id;
    uint64_t maker_order_id;
    uint64_t price;
    uint64_t quantity;
    uint64_t timestamp;
};


}