#pragma once

#include <bits/stdc++.h>

// this class is thread safe for 1 producer & 1 consumer
template<class T>
class msg_queue {
public:
	msg_queue(int max_size_ = 4*1024, uint16_t spin_loop_ = 0) {
		max_size  = max(256, max_size_);
		spin_loop = min(1024, (int)spin_loop_) + 1;
		data.resize(max_size);
		begin = 0;
		end   = 0;
	}
	msg_queue(const msg_queue&) = delete;
	msg_queue(msg_queue&&) = delete;
	virtual ~msg_queue() {}
	
	bool empty() const {
		return begin == end;
	}
	
	bool push_non_blocking(const T& e) {
		if (end - begin < max_size) {
			data[end % max_size] = e;
			end++;
			cv_read.notify_one();
			return true;
		}
		return false;
	}

	void push(const T& e) {
		while (1) {
			for (int i = 0; i < spin_loop; i++) {
				if (end - begin < max_size) {
					data[end % max_size] = e;
					end++;
					cv_read.notify_one();
					return;
				}
			}
		
			std::unique_lock<std::mutex> lock(mx);
			cv_write.wait_for(lock, std::chrono::microseconds(1000));
		}
	}
	
	bool pop_non_blocking(T& result) {
		if (begin < end) {
			result = data[begin % max_size];
			begin++;
			cv_write.notify_one();
			return true;
		}
		return false;
	}

	void pop(T& result) {
		while (1) {
			for (int i = 0; i < spin_loop; i++) {
				if (begin < end) {
					result = data[begin % max_size];
					begin++;
					cv_write.notify_one();
					return;
				}
			}
		
			std::unique_lock<std::mutex> lock(mx);
			cv_read.wait_for(lock, std::chrono::microseconds(1000));
		}
	}
	

protected:
	std::mutex         mx;
	condition_variable cv_read;
	condition_variable cv_write;
	int    			 max_size;
	uint16_t 		 spin_loop;
	vector<T>		 data;
	atomic<uint64_t> begin;
	atomic<uint64_t> end;
};
