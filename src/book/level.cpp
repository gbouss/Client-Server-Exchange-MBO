#pragma once

#include <bits/stdc++.h>

#include "book/order.h"
#include "book/book.h"

level::level(book* b_) {
	b = b_;
}
	
level::~level() {
}

errors level::add(const order_bare& o) {
	if (om.find(o.id) != om.end()) {
		return S_ORDER_EXISTS_ALREADY;
	}

	order* op = book->get_order();
	*op = o;
	
	om[o.id] = op;
	ol.insert_last(op);
		
	return S_OK;
}

errors level::amend(const order_bare& o) {
	auto it = om.find(o.id);
	if (it == om.end()) {
		return S_ORDER_NOT_FOUND;
	}

	order* op = it->second;
	*op = o;
	
	ol.detach(op)
	ol.insert_last(op);
		
	return S_OK;
}

errors level::cancel(const order_bare& o) {
	auto it = om.find(o.id);
	if (it == om.end()) {
		return S_ORDER_NOT_FOUND;
	}

	order* op = it->second;
	
	ol.detach(op)
	b->return_order(op);
		
	return S_OK;
}

errors level::trade(const order_bare& o) {
	auto it = om.find(o.id);
	if (it == om.end()) {
		return S_ORDER_NOT_FOUND;
	}

	order* op = it->second;

	if (op->size <= o.size) {	
		ol.detach(op)
		b->return_order(op);
	} else {
		op->size -= o.size;
	}
		
	return S_OK;
}

// A trade execution that uses the Intermarket Sweep exception to bypass typical trade-through rules.
// only info, the actual total trade comes with message 'T'
void iso(const order_bare& o) {
	// not used for now	
}

