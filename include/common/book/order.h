#pragma once

#include <bits/stdc++.h>

#include "common/dbn/dbn_container.h"
#include "common/listable/listable.h"
#include "common/fatable/fatable.h"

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

