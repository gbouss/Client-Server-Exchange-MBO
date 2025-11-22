#include "common/dbn/dbn_container.h"

// Function to write a dbn_container to a FILE* safely
void dbn_container::write_dbn_container(FILE* fp) const {
    // Write field by field to ensure correct order and no padding issues
    fwrite(&ts_recv, sizeof(ts_recv), 1, fp);
    fwrite(&hd.ts_event, sizeof(hd.ts_event), 1, fp);
    fwrite(&hd.rtype, sizeof(hd.rtype), 1, fp);
    fwrite(&hd.publisher_id, sizeof(hd.publisher_id), 1, fp);
    fwrite(&hd.instrument_id, sizeof(hd.instrument_id), 1, fp);
    // Write the order_full payload fields sequentially
    fwrite(&payload.order.id, sizeof(payload.order.id), 1, fp);
    fwrite(&payload.order.price, sizeof(payload.order.price), 1, fp);
    fwrite(&payload.order.size, sizeof(payload.order.size), 1, fp);
    fwrite(&payload.order.side, sizeof(payload.order.side), 1, fp);
    fwrite(&payload.order.action, sizeof(payload.order.action), 1, fp);
    fwrite(&payload.order.channel_id, sizeof(payload.order.channel_id), 1, fp);
    fwrite(&payload.order.flags, sizeof(payload.order.flags), 1, fp);
    fwrite(&payload.order.ts_in_delta, sizeof(payload.order.ts_in_delta), 1, fp);
    fwrite(&payload.order.sequence, sizeof(payload.order.sequence), 1, fp);
}

// Function to read a dbn_container from a FILE* safely
bool dbn_container::read_dbn_container(FILE* fp) {
    // Read field by field, checking success along the way
    if (fread(&ts_recv, sizeof(ts_recv), 1, fp) != 1) return false;
    if (fread(&hd.ts_event, sizeof(hd.ts_event), 1, fp) != 1) return false;
    if (fread(&hd.rtype, sizeof(hd.rtype), 1, fp) != 1) return false;
    if (fread(&hd.publisher_id, sizeof(hd.publisher_id), 1, fp) != 1) return false;
    if (fread(&hd.instrument_id, sizeof(hd.instrument_id), 1, fp) != 1) return false;
    // Read payload fields
    if (fread(&payload.order.id, sizeof(payload.order.id), 1, fp) != 1) return false;
    if (fread(&payload.order.price, sizeof(payload.order.price), 1, fp) != 1) return false;
    if (fread(&payload.order.size, sizeof(payload.order.size), 1, fp) != 1) return false;
    if (fread(&payload.order.side, sizeof(payload.order.side), 1, fp) != 1) return false;
    if (fread(&payload.order.action, sizeof(payload.order.action), 1, fp) != 1) return false;
    if (fread(&payload.order.channel_id, sizeof(payload.order.channel_id), 1, fp) != 1) return false;
    if (fread(&payload.order.flags, sizeof(payload.order.flags), 1, fp) != 1) return false;
    if (fread(&payload.order.ts_in_delta, sizeof(payload.order.ts_in_delta), 1, fp) != 1) return false;
    if (fread(&payload.order.sequence, sizeof(payload.order.sequence), 1, fp) != 1) return false;

    return true;
}

std::vector<dbn_container> dbn_container::read_dbn_containers(const std::string& fname) {
    std::vector<dbn_container> result;
    FILE* fp = fopen(fname.c_str(), "rb");
    if (fp) {
        dbn_container msg;
        while (msg.read_dbn_container(fp)) {
            result.push_back(msg);
        }
        fclose(fp);
    }
    return result;
}

void dbn_container::write_dbn_containers(const std::string& fname, const std::vector<dbn_container>& data) {
    FILE* fp = fopen("server_preload_debug.bin", "wb");
    if (fp) {
        for (const auto& msg : data) {
            msg.write_dbn_container(fp);
        }
        fclose(fp);
    }
}



void dbn_container::serialize(void* buffer, int& size_out) const {
    char* ptr = static_cast<char*>(buffer);
    char* start_ptr = ptr;

    // --- 1. Serialize the fixed-size header ---
    std::memcpy(ptr, &this->ts_recv, sizeof(this->ts_recv));
    ptr += sizeof(this->ts_recv);
    std::memcpy(ptr, &this->hd.ts_event, sizeof(this->hd.ts_event));
    ptr += sizeof(this->hd.ts_event);
    std::memcpy(ptr, &this->hd.rtype, sizeof(this->hd.rtype));
    ptr += sizeof(this->hd.rtype);
    std::memcpy(ptr, &this->hd.publisher_id, sizeof(this->hd.publisher_id));
    ptr += sizeof(this->hd.publisher_id);
    std::memcpy(ptr, &this->hd.instrument_id, sizeof(this->hd.instrument_id));
    ptr += sizeof(this->hd.instrument_id);

    // --- 2. Serialize the payload based on rtype ---
    if (this->hd.rtype == m_rtype::ORDER) {
        const auto& order_data = this->payload.order;
        
        std::memcpy(ptr, &order_data.id, sizeof(order_data.id));
        ptr += sizeof(order_data.id);
        std::memcpy(ptr, &order_data.price, sizeof(order_data.price));
        ptr += sizeof(order_data.price);
        std::memcpy(ptr, &order_data.size, sizeof(order_data.size));
        ptr += sizeof(order_data.size);
        std::memcpy(ptr, &order_data.side, sizeof(order_data.side));
        ptr += sizeof(order_data.side);
        std::memcpy(ptr, &order_data.action, sizeof(order_data.action));
        ptr += sizeof(order_data.action);
        std::memcpy(ptr, &order_data.channel_id, sizeof(order_data.channel_id));
        ptr += sizeof(order_data.channel_id);
        std::memcpy(ptr, &order_data.flags, sizeof(order_data.flags));
        ptr += sizeof(order_data.flags);
        std::memcpy(ptr, &order_data.ts_in_delta, sizeof(order_data.ts_in_delta));
        ptr += sizeof(order_data.ts_in_delta);
        std::memcpy(ptr, &order_data.sequence, sizeof(order_data.sequence));
        ptr += sizeof(order_data.sequence);
    }

    size_out = static_cast<int>(ptr - start_ptr);
}


/**
 * Deserializes a raw byte buffer into this struct, aware of buffer size and r_type.
 * @param buffer The source buffer.
 * @param buffer_size The size of the provided buffer (for safety).
 * @return True if successful, false if there's an I/O error or size mismatch.
 */
bool dbn_container::deserialize(const void* buffer, const int buffer_size) {
    const char* ptr = static_cast<const char*>(buffer);
    const char* end_ptr = ptr + buffer_size;

    // --- 1. Deserialize the fixed-size header ---
    if (buffer_size < HEADER_SIZE) return false;

    std::memcpy(&this->ts_recv, ptr, sizeof(this->ts_recv));
    ptr += sizeof(this->ts_recv);
    std::memcpy(&this->hd.ts_event, ptr, sizeof(this->hd.ts_event));
    ptr += sizeof(this->hd.ts_event);
    std::memcpy(&this->hd.rtype, ptr, sizeof(this->hd.rtype));
    ptr += sizeof(this->hd.rtype);
    std::memcpy(&this->hd.publisher_id, ptr, sizeof(this->hd.publisher_id));
    ptr += sizeof(this->hd.publisher_id);
    std::memcpy(&this->hd.instrument_id, ptr, sizeof(this->hd.instrument_id));
    ptr += sizeof(this->hd.instrument_id);

    // --- 2. Deserialize payload based on rtype ---
    if (this->hd.rtype == m_rtype::ORDER) {
        if (ptr + ORDER_PAYLOAD_SIZE > end_ptr) return false;

        std::memcpy(&this->payload.order.id, ptr, sizeof(this->payload.order.id));
        ptr += sizeof(this->payload.order.id);
        std::memcpy(&this->payload.order.price, ptr, sizeof(this->payload.order.price));
        ptr += sizeof(this->payload.order.price);
        std::memcpy(&this->payload.order.size, ptr, sizeof(this->payload.order.size));
        ptr += sizeof(this->payload.order.size);
        std::memcpy(&this->payload.order.side, ptr, sizeof(this->payload.order.side));
        ptr += sizeof(this->payload.order.side);
        std::memcpy(&this->payload.order.action, ptr, sizeof(this->payload.order.action));
        ptr += sizeof(this->payload.order.action);
        std::memcpy(&this->payload.order.channel_id, ptr, sizeof(this->payload.order.channel_id));
        ptr += sizeof(this->payload.order.channel_id);
        std::memcpy(&this->payload.order.flags, ptr, sizeof(this->payload.order.flags));
        ptr += sizeof(this->payload.order.flags);
        std::memcpy(&this->payload.order.ts_in_delta, ptr, sizeof(this->payload.order.ts_in_delta));
        ptr += sizeof(this->payload.order.ts_in_delta);
        std::memcpy(&this->payload.order.sequence, ptr, sizeof(this->payload.order.sequence));
        ptr += sizeof(this->payload.order.sequence);
    }

    return true;
}      




