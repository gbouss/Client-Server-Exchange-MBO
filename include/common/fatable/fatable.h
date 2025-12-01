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
            int os = fats.size() * reserving_granularity;  // old size
            fats.resize(fats.size() + 1);
            fats.back().resize(reserving_granularity);
            for (int i = 0; i < fats.back().size(); i++) {
                fats.back()[i].fatable_index = os + i;
                fats.back()[i].fatable_index_next = free_list;
                free_list = os + i;
            }
        }
        
        T* result = &fats[free_list / reserving_granularity][free_list % reserving_granularity];
        free_list =  fats[free_list / reserving_granularity][free_list % reserving_granularity].fatable_index_next;
        
        result->fatable_index_next = -1;
        return result;
    }
    
    void return_element(T* e) {
        e->fatable_index_next = free_list;
        free_list = e->fatable_index;
    }
    
    // MUST ONLY BE CALLED in INIT PHASE
    void set_reserving_granularity(int reserving_granularity_) {
        if (fats.size() > 0) {
            throw "ERROR: fatable::set_reserving_granularity() can only be called before getting elements";
        }
		reserving_granularity = std::max(1000, reserving_granularity_);
        fats.clear();
	}
    
private:
    int free_list = -1;
    std::vector<std::vector<T>> fats;
    int reserving_granularity = 1000;
};
