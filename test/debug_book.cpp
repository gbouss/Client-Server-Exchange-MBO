#include <iostream>
#include "common/book/book.h"
#include "common/dbn/dbn_container.h"

static dbn_container make_order_msg(uint64_t id, int64_t price, uint32_t size, order_side side, order_action action) {
    dbn_container m{};
    m.hd.rtype = m_rtype::ORDER;
    m.payload.order.id = id;
    m.payload.order.price = price;
    m.payload.order.size = size;
    m.payload.order.side = side;
    m.payload.order.action = action;
    return m;
}

int main() {
    book b;
    b.set_id(1);
    auto m = make_order_msg(1, 1000, 10, order_side::ASK, order_action::ADD);
    auto st = b.on_msg(m);
    std::cout << "on_msg status = " << (int)st << std::endl;
    const side& ask = b.get_ask_side();
    auto levels = ask.get_levels();
    std::cout << "levels.size = " << levels.size() << std::endl;
    for (auto &p : levels) {
        std::cout << "price=" << p.first << " level=" << p.second << std::endl;
        level* lvl = p.second;
        auto head = lvl->get_order_list().head();
        std::cout << "head ptr = " << head << std::endl;
        if (head) {
            auto ord = reinterpret_cast<const order*>(head);
            std::cout << "order id=" << ord->id << " price=" << ord->price << " size=" << ord->size << std::endl;
        }
    }
    return 0;
}
