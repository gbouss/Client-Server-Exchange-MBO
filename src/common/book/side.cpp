#include <bits/stdc++.h>

#include "common/book/side.h"
#include "common/book/book.h"

side::~side() {
	set_book(nullptr);
}

status side::add(const order_bare& o) {
	level* l;
	
	auto it = lm.find(o.price);
	if (it == lm.end()) {
		l = b->get_level();	
		lm[o.id] = l;
	} else {
		l = it->second;
	}
	
	return l->add(o);
}

status side::amend(const order_bare& o) {
	auto it = lm.find(o.price);
	if (it == lm.end()) {
		return S_PRICE_LEVEL_NOT_FOUND;
	}

	return it->second->amend(o);
}

status side::cancel(const order_bare& o) {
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

status side::trade(const order_bare& o) {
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

void side::set_book(book* b_) {
	if (b) {
		for (auto& it: lm) {
			b->return_level(it.second);
		}
	}
	
	lm.clear();
	
	b = b_;
}

void side::set_side(order_side s_) {
	s = s_;
}


