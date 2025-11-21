#pragma once

#include <bits/stdc++.h>

// Enum for Order subtypes
enum order_action : char {
    UNKNOWN     = 0,
    ADD         = 'A',
    MODIFY      = 'M',
    CANCEL      = 'C',
    TRADE       = 'T',
    CROSS_E     = 'F'  // cross exchange
};

enum order_side : char {
    NONE = 0,
    BID  = 'B',
    ASK  = 'A'
};

// Example POD struct for Order message payload
struct order_bare {
	//{"ts_recv":"1758742200001385399","hd":{"ts_event":"1758742200000860311","rtype":160,"publisher_id":1,"instrument_id":432669},
    // "action":"A","side":"A","price":"64830000000","size":1,"channel_id":26,"order_id":"8058566314544","flags":128,"ts_in_delta":17528,"sequence":94225061}
    uint64_t   id;          // Unique order identifier
    int64_t    price;       // Order price
    uint32_t   size;        // Order quantity/size
    order_side side;        // 'BID' for Buy, 'ASK' for Sell
};

struct order_full : public order_bare {
    order_action action;     // Order action type
    uint8_t      channel_id; // Channel identifier
    uint8_t      flags;      // Additional flags
    uint32_t     ts_in_delta;// Timestamp delta
    uint64_t     sequence;   // Sequence number
};

// Enum for general message types
enum m_rtype : uint8_t {
    ORDER = 160,
    // Add more message types as needed
};

// General message struct
struct dbn_container {
    dbn_container() = default;

    uint64_t ts_recv;
    struct
    {
        uint64_t    ts_event;
        m_rtype     rtype;
        uint32_t    publisher_id;
        uint32_t    instrument_id;
    } hd;

    union {
        order_full order;
    
        // Add more payload types as needed
    } payload;

};

static_assert(sizeof(dbn_container) <= 256, "dbn_container size exceeds 256 bytes");
