#pragma once

#include <bits/stdc++.h>

#include "common/dbn/dbn_container.h"

#include "common/book/status.h"
#include "common/book/order.h"
#include "common/book/level.h"
#include "common/book/side.h"

class book {
	friend class side;
	friend class level;
	
public:
	book();
	book(const book&) = delete;
	book(book&&)      = delete;
	virtual ~book();
	
	book& operator = (const book&) = delete;
	book& operator = (book&&)      = delete;

	void set_id(decltype(order::id) instrument_id);
	decltype(order::id) get_id() const { return id; }

	const side& get_ask_side() const { return ask; };
	const side& get_bid_side() const { return bid; };

public:
	// this API is overlapping between updates and querying/observation
	void reset();
	status on_msg(const dbn_container& m);

protected:
	order* get_order();
	void return_order(order* o);
	level* get_level();
	void return_level(level* o);
	
protected:
	std::mutex mx;
	decltype(order::id) id = 0;
	side ask;
	side bid;
	
	fatable<order> ofat;
	fatable<level> lfat;
};


