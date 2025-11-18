#pragma once

#include <bits/stdc++.h>

#include "listable/listable.h"
#include "fatable/fatable.h"

enum OrderSide {
	NONE = 0,
	BID  = 1,
	ASK  = 2
};

class order_bare {
public:
	//{"ts_recv":"1758742200001385399","hd":{"ts_event":"1758742200000860311","rtype":160,"publisher_id":1,"instrument_id":432669},"action":"A","side":"A","price":"64830000000","size":1,"channel_id":26,"order_id":"8058566314544","flags":128,"ts_in_delta":17528,"sequence":94225061}
	uint64_t id    = 0;  // dbn format
	int64_t  price = 0;  // dbn format 
	uint32_t size  = 0;  // dbn format
	char     side  = 0;  // dbn format
};


class order: public order_bare, public fatable_element, public listable_element {
public:
	order() = default;
	order(const order&) = delete;
	order(order&&) = default;
	order& operator = (const order& ) = delete;
	order& operator = (      order&&) = default;
	order& operator = (const order_bare& o) {
		order_bare::operator = (o);
		return *this;
	}
};

