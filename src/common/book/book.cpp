#include "common/book/book.h"

#include <gtest/gtest.h>

book::book() {
	ofat.set_reserving_granularity(5000);
	lfat.set_reserving_granularity(5000);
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
	std::unique_lock<std::mutex> lock(mx);
	ask.set_book(nullptr);
	bid.set_book(nullptr);
}

status book::on_msg(const dbn_container& m) {
	std::unique_lock<std::mutex> lock(mx);
	throw 0;
}





