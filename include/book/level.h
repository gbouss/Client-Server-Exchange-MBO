#pragma once

#include <bits/stdc++.h>

#include "book/status.h"
#include "book/order.h"
#include "listable/listable.h"

class book;

class level {
	friend class book;
public:
	level(book* b_);
	virtual ~level();
	
	bool empty() const;

	status add(const order_bare& o);
	status amend(const order_bare& o);
	status cancel(const order_bare& o);
	status trade(const order_bare& o);
	
	// A trade execution that uses the Intermarket Sweep exception to bypass typical trade-through rules.
	// only info, the actual total trade comes with message 'T'
	void iso(const order_bare& o);
	
protected:
	book* b;
	std::unordered_map<decltype(order::id), order*> om; // orders
	listable ol;
};


