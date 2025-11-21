#pragma once

#include <bits/stdc++.h>

#include "dbn/dbn_container.h"
#include "listable/listable.h"
#include "fatable/fatable.h"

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

