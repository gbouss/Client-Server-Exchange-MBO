#pragma once

#include <bits/stdc++.h>

#include "book/side.h"
#include "book/book.h"

side::side(book* b_) {
	if (!b_) {
		throw std::runtime_error("side::side() : the book cannot be null");
	}
	b = b_;
}
	
side::~side() {
	for (auto& it: lm) {
		ll.detach(it.second)
		b->return_level(it.second);
	}
}

errors side::add(const order_bare& o) {
	level* l;
	
	auto it = lm.find(o.price);
	if (it == lm.end()) {
		l = book->get_level();		
		lm[o.id] = l;
	} else {
		l = it->second;
	}
	
	return l->add(o);
}

errors side::amend(const order_bare& o) {
	auto it = lm.find(o.price);
	if (it == lm.end()) {
		return S_PRICE_LEVEL_NOT_FOUND;
	}

	return it->second->amend(o);
}

errors side::cancel(const order_bare& o) {
	auto it = lm.find(o.price);
	if (it == lm.end()) {
		return S_PRICE_LEVEL_NOT_FOUND;
	}

	auto st = it->second->amend(o);
	
	if (it->second->empty()) {
		lm.erase(o.price);
		b->return_level(it->second);
	}
	
	return st;
}

errors side::trade(const order_bare& o) {
	auto it = lm.find(o.price);
	if (it == lm.end()) {
		return S_PRICE_LEVEL_NOT_FOUND;
	}

	auto st = it->second->trade(o);
	
	if (it->second->empty()) {
		lm.erase(o.price);
		b->return_level(it->second);
	}
	
	return st;
}

// A trade execution that uses the Intermarket Sweep exception to bypass typical trade-through rules.
// only info, the actual total trade comes with message 'T'
void side::iso(const order_bare& o) {
	// not used for now	
}

