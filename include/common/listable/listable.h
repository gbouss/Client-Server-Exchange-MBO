#pragma once

#include <bits/stdc++.h>

class listable;

class listable_element {
public: 
    listable_element() = default;
    virtual ~listable_element() {}

    listable_element* get_next() const {
        return next;
    }

    listable_element* get_prev() const {
        return prev;
    }
    
private:
    friend class listable;
    
	void insert_before(listable_element* e) {
        if (e) {
            prev = e->prev;
            next = e;
            e->prev = this;
            if (prev) {
                prev->next = this;
            }
        } else {
            prev = next = nullptr;
        }
	}

	void insert_after(listable_element* e) {
        if (e) {
            prev = e;
            next = e->next;
            e->next = this;
            if (next) {
                next->prev = this;
            }
        } else {
            prev = next = nullptr;
        }
	}
    
    void detach() {
        if (next) {
            next->prev = prev;
        }
        if (prev) {
            prev->next = next;
        }
        prev = next = nullptr;
    }

private:
	listable_element* prev = nullptr;
	listable_element* next = nullptr;
};


// this class is not thread safe
class listable {
public:
    listable() {
        h.next = &t;
        t.prev = &h;
    }
    listable(const listable&) = delete;
    listable(listable&&) = default;

    listable& operator = (const listable&) = delete;
    listable& operator = (listable&&) = default;
    
    listable_element* begin() {
        return h.next;
    }

    listable_element* end() {
        return &t;
    }

    const listable_element* begin() const {
        return h.next;
    }

    const listable_element* end() const {
        return &t;
    }

    listable_element* head() {
        return h.next;
    }

    const listable_element* head() const {
        return h.next;
    }

    listable_element* tail() {
        return t.prev;
    }

    const listable_element* tail() const {
        return t.prev;
    }

    void insert_before(listable_element* e, listable_element* before) {
        e->insert_before(before);
	}

	void insert_after(listable_element* e, listable_element* after) {
        e->insert_after(after);
	}

    void insert_first(listable_element* e) {
        e->insert_after(&h);
	}

	void insert_last(listable_element* e) {
        e->insert_before(&t);
	}
    
    void detach(listable_element* e) {
        e->detach();
    }        

    // NOTE
    size_t size() const {
        size_t count = 0;
        const listable_element* curr = h.next;
        while (curr != nullptr && curr != &t) {
            count++;
            curr = curr->next;
        }
        return count;
    }
    
    
private:    
    listable_element h;
    listable_element t;
};
