#pragma once

#include <bits/stdc++.h>

template<class T>
class fatable;

class fatable_element {
public: 
    fatable_element() = default;
    virtual ~fatable_element() {}
    
private:
    template<class T>
    friend class fatable;
    
private:
	int fatable_index = 0;
	int fatable_index_next = -1;
};

// this class is not thread safe
template<class T>
class fatable {
public:
    fatable(int reserving_granularity_ = 1000) : reserving_granularity(std::max(1000, reserving_granularity_)) {};
    fatable(const fatable&) = delete;
    fatable(fatable&&) = default;

    fatable& operator = (const fatable&) = delete;
    fatable& operator = (fatable&&) = default;

    T* get_element() {
        if (free_list < 0) {
            int os = fat.size();
            fat.resize( ((fat.size() / reserving_granularity) + 2) * reserving_granularity );
            for (int i = os; i < fat.size(); i++) {
                fat[i].fatable_index = i;
                fat[i].fatable_index_next = free_list;
                free_list = i;
            }
        }
        
        T* result = &fat[free_list];
        free_list = fat[free_list].fatable_index_next;
        
        result->fatable_index_next = -1;
        return result;
    }
    
    void return_element(T* e) {
        e->fatable_index_next = free_list;
        free_list = e->fatable_index;
    }
    
    void set_reserving_granularity(int reserving_granularity_) {
		reserving_granularity = std::max(1000, reserving_granularity_);
	}
    
private:
    int free_list = -1;
    std::vector<T> fat;
    int reserving_granularity = 1000;
};
