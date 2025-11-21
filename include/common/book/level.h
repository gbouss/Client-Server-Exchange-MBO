#pragma once

#include <bits/stdc++.h>

#include "common/book/status.h"
#include "common/book/order.h"
#include "common/listable/listable.h"

class book;
class side;
class order;

class level: public fatable_element, public listable_element {
	friend class book;
	friend class side;
public:
	level() = default;
	level(const level&) = delete;
	level(level&&)      = default;
	virtual ~level();

	level& operator = (const level&) = delete;
	level& operator = (level&&)      = default;
	
	bool empty() const;

	status add(const order_bare& o);
	status amend(const order_bare& o);
	status cancel(const order_bare& o);
	status trade(const order_bare& o);
	
	// A trade execution that uses the Intermarket Sweep exception to bypass typical trade-through rules.
	// only info, the actual total trade comes with message 'T'
	void iso(const order_bare& o);

	// accessors
	book* get_book() const { return b; };
	decltype(order::price) get_price() const { return price; };	

	const listable& get_order_list() const { return ol; };

protected: 
	void set_book(book* b_);
	void set_price(decltype(order::price) price_);
	
protected:
	book* b = nullptr;
	decltype(order::price) price = 0;
	std::unordered_map<decltype(order::id), order*> om; // orders
	listable ol;
};


