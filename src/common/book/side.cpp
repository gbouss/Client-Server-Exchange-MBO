#include <bits/stdc++.h>

#include "common/book/side.h"
#include "common/book/book.h"

side::~side() {
	set_book(nullptr);
}

status side::add(const order_bare& o) {
	level* l;
	
	auto it = lm.find(o.price);
	bool is_new_level = false;
	if (it == lm.end()) {
		l = b->get_level();	
		l->set_price(o.price);				
		lm[o.price] = l;
		is_new_level = true;
	} else {
		l = it->second;
	}
	
	auto s = l->add(o);
	if (s != S_OK) {
		if (is_new_level) {
			return_level(l);
		}
	} else {
		lo[o.id] = l;
	}

	return s;
}

status side::amend(const order_bare& o) {
	auto it = lo.find(o.id);
	if (it == lo.end()) {
		return S_ERROR_PRICE_LEVEL_NOT_FOUND;
	}

	auto old_level = it->second;
	if (it->second->get_price() != o.price) {
		
		// price level change
		auto st = old_level->cancel(o);
		if (old_level->empty()) {
			return_level(old_level);
		}
		lo.erase(o.id);
		if (st != S_OK) {
			return st;
		}
		
		// add to new price level
		level* new_level;
		auto it2 = lm.find(o.price);
		auto is_new_level = false;
		if (it2 == lm.end()) {
			new_level = b->get_level();	
			new_level->set_price(o.price);				
			lm[o.price] = new_level;
			is_new_level = true;
		} else {
			new_level = it2->second;
		}
		
		std::cout << std::flush;

		st = new_level->add(o);
		if (st != S_OK) {
			if (is_new_level) {
				return_level(new_level);
			}
			return st;
		} else {
			lo[o.id] = new_level;
		}
		
		return S_OK;
	}

	return it->second->amend(o);
}

status side::cancel(const order_bare& o) {
	auto it = lo.find(o.id);
	if (it == lo.end()) {
		return S_ERROR_PRICE_LEVEL_NOT_FOUND;
	}

	auto st = it->second->cancel(o);
	
	if (it->second->empty()) {
		return_level(it->second);		
	}

	lo.erase(o.id);	
	return st;
}

status side::trade(const order_bare& o) {
	auto it = lo.find(o.id);
	if (it == lo.end()) {
		return S_ERROR_PRICE_LEVEL_NOT_FOUND;
	}

	auto st = it->second->trade(o);
	
	if (it->second->empty()) {
		return_level(it->second);
		lo.erase(o.id);
	} else if (st == S_OK) {
		// if order fully filled, remove from lo map
		auto it2 = it->second->om.find(o.id);
		if (it2 == it->second->om.end()) {
			lo.erase(o.id);
		}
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
	lo.clear();
	
	b = b_;
}

void side::set_side(order_side s_) {
	s = s_;
}

void side::return_level(level* l) {
	lm.erase(l->get_price());
	b->return_level(l);
}


