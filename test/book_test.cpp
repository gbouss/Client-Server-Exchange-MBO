#include <gtest/gtest.h>

#include "common/book/book.h"
#include "common/dbn/dbn_container.h"

// Helpers to create dbn_container messages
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

TEST(BookBasic, OrderAssignment) {
    order_bare ob{123, 500, 10, order_side::BID};
    order o;
    o = ob;
    EXPECT_EQ(o.id, (uint64_t)123);
    EXPECT_EQ(o.price, (int64_t)500);
    EXPECT_EQ(o.size, (uint32_t)10);
    EXPECT_EQ(o.side, order_side::BID);
}

TEST(BookBasic, AddAndCancel) {
    book b;
    b.set_id(1);
    auto m = make_order_msg(1, 1000, 10, order_side::ASK, order_action::ADD);
    EXPECT_EQ(b.on_msg(m), status::S_OK);

    // verify level present and order present
    const side& ask = b.get_ask_side();
    auto levels = ask.get_levels();
    std::cerr << "DEBUG: levels.size() = " << levels.size() << std::endl;
    ASSERT_EQ(levels.size(), 1u);
    auto it = levels.find(1000);
    ASSERT_NE(it, levels.end());
    level* lvl = it->second;
    // listable stores elements; use tail() to access the last inserted element
    ASSERT_NE(lvl->get_order_list().tail(), nullptr);
    auto ord = static_cast<const order*>(lvl->get_order_list().tail());
    EXPECT_EQ(ord->id, 1u);
    EXPECT_EQ(ord->price, (int64_t)1000);
    EXPECT_EQ(ord->size, (uint32_t)10);

    // cancel
    auto m2 = make_order_msg(1, 1000, 10, order_side::ASK, order_action::CANCEL);
    EXPECT_EQ(b.on_msg(m2), status::S_OK);
    // level should be removed
    EXPECT_TRUE(lvl->empty());
}

TEST(BookBasic, TradePartialAndFull) {
    book b;
    b.set_id(2);
    // add
    EXPECT_EQ(b.on_msg(make_order_msg(10, 2000, 10, order_side::BID, order_action::ADD)), status::S_OK);
    // partial trade
    EXPECT_EQ(b.on_msg(make_order_msg(10, 2000, 4, order_side::BID, order_action::TRADE)), status::S_OK);
    // find the order and check size reduced
    const side& bid = b.get_bid_side();
    auto levels = bid.get_levels();
    ASSERT_EQ(levels.size(), 1u);
    level* lvl = levels.begin()->second;
    auto ord = static_cast<const order*>(lvl->get_order_list().tail());
    EXPECT_EQ(ord->size, (uint32_t)6);
    // full trade remaining 6
    EXPECT_EQ(b.on_msg(make_order_msg(10, 2000, 6, order_side::BID, order_action::TRADE)), status::S_OK);
    // level should be empty
    EXPECT_TRUE(lvl->empty());
}

TEST(BookBasic, AmendChangePrice) {
    book b;
    b.set_id(3);
    EXPECT_EQ(b.on_msg(make_order_msg(20, 3000, 5, order_side::ASK, order_action::ADD)), status::S_OK);
    // amend: change price to 4000
    dbn_container m{};
    m.hd.rtype = m_rtype::ORDER;
    m.payload.order.id = 20;
    m.payload.order.price = 4000;
    m.payload.order.size = 5;
    m.payload.order.side = order_side::ASK;
    m.payload.order.action = order_action::MODIFY;
    EXPECT_EQ(b.on_msg(m), status::S_OK);
    // old level should be empty
    const side& ask = b.get_ask_side();
    auto levels = ask.get_levels();
    // there should be a level at 4000 and not necessarily at 3000
    auto it_new = levels.find(4000);
    ASSERT_NE(it_new, levels.end());
    level* new_lvl = it_new->second;
    auto ord = static_cast<const order*>(new_lvl->get_order_list().tail());
    EXPECT_EQ(ord->price, (int64_t)4000);
}

// Run tests
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
