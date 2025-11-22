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



    bool operator==(const dbn_container& other) const {
        // Compare top-level fields
        if (this->ts_recv != other.ts_recv) return false;
        
        // Compare header fields
        if (this->hd.ts_event != other.hd.ts_event) return false;
        if (this->hd.rtype != other.hd.rtype) return false;
        if (this->hd.publisher_id != other.hd.publisher_id) return false;
        if (this->hd.instrument_id != other.hd.instrument_id) return false;

        // Compare the payload (order_full fields)
        // 'this->payload.order' and 'other.payload.order' are assumed to be valid
        if (this->hd.rtype == m_rtype::ORDER) {
            const auto& l_order = this->payload.order;
            const auto& r_order = other.payload.order;

            if (l_order.id != r_order.id) return false;
            if (l_order.price != r_order.price) return false;
            if (l_order.size != r_order.size) return false;
            if (l_order.side != r_order.side) return false;
            if (l_order.action != r_order.action) return false;
            if (l_order.channel_id != r_order.channel_id) return false;
            if (l_order.flags != r_order.flags) return false;
            if (l_order.ts_in_delta != r_order.ts_in_delta) return false;
            if (l_order.sequence != r_order.sequence) return false;
        }
        
        // If all meaningful fields match, the structs are logically equal.
        return true;
    }

    // Optional: member operator !=
    bool operator!=(const dbn_container& other) const {
        return !(*this == other);
    }    


    void write_dbn_container(FILE* fp) const;

    bool read_dbn_container(FILE* fp);

    static std::vector<dbn_container> read_dbn_containers(const std::string& fname);

    static void write_dbn_containers(const std::string& fname, const std::vector<dbn_container>& data);


    // Define static constants using sizeof() within the class scope
    static constexpr size_t HEADER_SIZE = 
        sizeof(ts_recv) + 
        sizeof(hd.ts_event) + 
        sizeof(hd.rtype) + 
        sizeof(hd.publisher_id) + 
        sizeof(hd.instrument_id);

    // Note: To use sizeof on the member fields of order_full, 
    // we must qualify them or use the struct name explicitly.
    static constexpr size_t ORDER_PAYLOAD_SIZE = 
        sizeof(order_full::id) + 
        sizeof(order_full::price) + 
        sizeof(order_full::size) + 
        sizeof(order_full::side) + 
        sizeof(order_full::action) + 
        sizeof(order_full::channel_id) + 
        sizeof(order_full::flags) + 
        sizeof(order_full::ts_in_delta) + 
        sizeof(order_full::sequence);

    static constexpr size_t MAX_WIRE_SIZE = HEADER_SIZE + ORDER_PAYLOAD_SIZE;



    /**
     * Serializes this struct's meaningful data into a raw byte buffer, adjusting size based on r_type.
     * @param buffer The destination buffer (must be pre-allocated).
     * @param size_out Output parameter for the total size written.
     */
    void serialize(void* buffer, int& size_out) const;


    /**
     * Deserializes a raw byte buffer into this struct, aware of buffer size and r_type.
     * @param buffer The source buffer.
     * @param buffer_size The size of the provided buffer (for safety).
     * @return True if successful, false if there's an I/O error or size mismatch.
     */
    bool deserialize(const void* buffer, const int buffer_size);
};

static_assert(sizeof(dbn_container) <= 256, "dbn_container size exceeds 256 bytes");




