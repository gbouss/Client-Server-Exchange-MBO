#pragma once

#include <bits/stdc++.h>

#include "book/status.h"
#include "book/order.h"
#include "book/level.h"

class book;

class side {
	friend class book;
public:
	side(book* b_);
	virtual ~side();
	
	status add(const order_bare& o);
	status amend(const order_bare& o);
	status cancel(const order_bare& o);
	status trade(const order_bare& o);
	
	// A trade execution that uses the Intermarket Sweep exception to bypass typical trade-through rules.
	// only info, the actual total trade comes with message 'T'
	void iso(const order_bare& o);
	
protected:
	book* b;
	std::unordered_map<decltype(order::price), level*> lm; // levels
	// listable<level> ll;
};


