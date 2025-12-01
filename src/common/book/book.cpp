#include "common/book/book.h"

#include <gtest/gtest.h>

book::book() {
	ofat.set_reserving_granularity(16 * 1024);
	lfat.set_reserving_granularity(1024);
	ask.set_book(this);
	ask.set_side(order_side::ASK);
	bid.set_book(this);
	bid.set_side(order_side::BID);
}

book::~book() {
	ask.set_book(nullptr);
	bid.set_book(nullptr);
}

void book::set_id(decltype(order::id) instrument_id) {
	id = instrument_id;
}

order* book::get_order() {
	auto o = ofat.get_element();
	return o;
}

void book::return_order(order* o) {
	ofat.return_element(o);
}

level* book::get_level() {
	auto l = lfat.get_element();
	l->set_book(this);
	return l;
}

void book::return_level(level* l) {
	l->set_book(nullptr);
	lfat.return_element(l);
}

void book::reset() {
	// FIXME(Ghazi): potential performance gain using an atomic flag instead of mutex
	std::unique_lock<std::mutex> lock(mx);
	ask.set_book(nullptr);
	bid.set_book(nullptr);
}

status book::on_msg(const dbn_container& m) {
	// FIXME(Ghazi): potential performance gain using an atomic flag instead of mutex
	std::unique_lock<std::mutex> lock(mx);
    auto msg_time = std::chrono::high_resolution_clock::now();
	//std::cout << "book::on_msg() : Received message at "
	//     << std::chrono::duration_cast<std::chrono::nanoseconds>(msg_time.time_since_epoch()).count()
	//     << " ns\n";

	if (m.hd.rtype == m_rtype::ORDER) {
		const order_full& o = m.payload.order;
		if (o.action == order_action::ADD) {
			if (o.side == order_side::ASK) {
				return ask.add(o);
			} else if (o.side == order_side::BID) {
				return bid.add(o);
			} else {
				return status::S_ERROR_INVALID_SIDE;
			}
		} else if (o.action == order_action::CANCEL) {
			if (o.side == order_side::ASK) {
				return ask.cancel(o);
			} else if (o.side == order_side::BID) {
				return bid.cancel(o);
			} else {
				return status::S_ERROR_INVALID_SIDE;
			}
		} else if (o.action == order_action::MODIFY) {
			if (o.side == order_side::ASK) {
				return ask.amend(o);
			} else if (o.side == order_side::BID) {
				return bid.amend(o);
			} else {
				return status::S_ERROR_INVALID_SIDE;
			}
		} else if (o.action == order_action::TRADE) {
			if (o.side == order_side::ASK) {
				return ask.trade(o);
			} else if (o.side == order_side::BID) {
				return bid.trade(o);
			} else {
				return status::S_ERROR_INVALID_SIDE;
			}
		} else if (o.action == order_action::CROSS_E) {
			if (o.side == order_side::ASK) {
				ask.iso(o);
				return status::S_OK;
			} else if (o.side == order_side::BID) {
				bid.iso(o);
				return status::S_OK;
			} else {
				return status::S_ERROR_INVALID_SIDE;
			}
		} else {
			return status::S_ERROR_UNSUPPORTED_ACTION;
		}
	} else {
		return status::S_ERROR_UNSUPPORTED_RTYPE;
	}
	throw 0;
}





