#include <bits/stdc++.h>

#include "common/book/level.h"
#include "common/book/book.h"

level::~level() {
	set_book(nullptr);
}

bool level::empty() const {
	return om.empty();
}

status level::add(const order_bare& o) {
	if (om.find(o.id) != om.end()) {
		return S_ERROR_ORDER_EXISTS_ALREADY;
	}

	order* op = b->get_order();
	*op = o;
	
	om[o.id] = op;
	ol.insert_last(op);
		
	return S_OK;
}

status level::amend(const order_bare& o) {
	auto it = om.find(o.id);
	if (it == om.end()) {
		return S_ERROR_ORDER_NOT_FOUND;
	}

	order* op = it->second;
	*op = o;
	
	ol.detach(op);
	ol.insert_last(op);
		
	return S_OK;
}

status level::cancel(const order_bare& o) {
	auto it = om.find(o.id);
	if (it == om.end()) {
		return S_ERROR_ORDER_NOT_FOUND;
	}

	order* op = it->second;

	om.erase(o.id);
	ol.detach(op);
	b->return_order(op);
		
	return S_OK;
}

status level::trade(const order_bare& o) {
	auto it = om.find(o.id);
	if (it == om.end()) {
		return S_ERROR_ORDER_NOT_FOUND;
	}

	order* op = it->second;

	if (op->size <= o.size) {	
		om.erase(o.id);
		ol.detach(op);
		b->return_order(op);
	} else {
		op->size -= o.size;
	}
		
	return S_OK;
}

// A trade execution that uses the Intermarket Sweep exception to bypass typical trade-through rules.
// only info, the actual total trade comes with message 'T'
void level::iso(const order_bare& o) {
	// not used for now	
}

void level::set_book(book* b_) {
	if (b) {
		for (auto& it: om) {
			ol.detach(it.second);
			b->return_order(it.second);
		}
	}
	
	om.clear();
	
	b = b_;
}

void level::set_price(decltype(order::price) price_) {
	price = price_;
}


