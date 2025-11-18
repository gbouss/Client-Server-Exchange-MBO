#pragma once

#include <bits/stdc++.h>

#include "book/status.h"
#include "book/order.h"
#include "book/level.h"
#include "book/side.h"

struct dbn_container;

class book {
	friend class side;
	friend class level;
	
public:
	book(decltype(order::id) instrument_id = 0);
	book(book&&) = default;
	virtual ~book();
	
	book& operator = (const book&) = delete;
	book& operator = (book&&) = default;
	
	status on_msg(const dbn_container& m);
	
	void set_id(decltype(order::id) instrument_id);
	decltype(order::id) get_id() const { return id; }

protected:
	order* get_order();
	void return_order(order* o);
	level* get_level();
	void return_level(level* o);
	
protected:
	decltype(order::id) id;
	side ask;
	side bid;
	
	fatable<order> ofat;
	fatable<level> lfat;
};


