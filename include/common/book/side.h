#pragma once

#include <bits/stdc++.h>

#include "common/book/status.h"
#include "common/book/order.h"
#include "common/book/level.h"

class book;

class side {
	friend class book;
	friend class level;
public:
	side() = default;
	side(const side&) = delete;
	side(side&&)      = default;
	virtual ~side();
	
	side& operator = (const side&) = delete;
	side& operator = (side&&)      = default;

	
	status add(const order_bare& o);
	status amend(const order_bare& o);
	status cancel(const order_bare& o);
	status trade(const order_bare& o);
	
	// A trade execution that uses the Intermarket Sweep exception to bypass typical trade-through rules.
	// only info, the actual total trade comes with message 'T'
	void iso(const order_bare& o);

	// accessors
	book* get_book() const { return b; };
	order_side get_side() const { return s; };

	const std::unordered_map<decltype(order::price), level*>& get_levels() const { 
		return lm; 
	}

protected: 
	void set_book(book* b_);
	void set_side(order_side s_);
	
protected:
	book*     b = nullptr;
	order_side s = order_side::NONE;
	std::unordered_map<decltype(order::price), level*> lm; // levels per price
	std::unordered_map<decltype(order::id)   , level*> lo; // levels per order id

private:
	void return_level(level* l);
};


