#pragma once

#include <bits/stdc++.h>

// this class is thread safe for 1 producer & 1 consumer
template<class T>
class msg_queue {
public:
	msg_queue(int max_size_ = 4*1024, uint16_t spin_loop_ = 0) {
		config(max_size_, spin_loop_);
	}
	msg_queue(const msg_queue&) = delete;
	msg_queue(msg_queue&&) = default;
	virtual ~msg_queue() {}

	msg_queue& operator = (const msg_queue&) = delete;
	msg_queue& operator = (msg_queue&&) = default;
	
	void config(int max_size_ = 4*1024, uint16_t spin_loop_ = 0) {
		max_size  = std::max(256, max_size_);
		spin_loop = std::min(1024, (int)spin_loop_) + 1;
		data.resize(max_size);
		begin = 0;
		end   = 0;
	}
		
	bool empty() const {
		return begin == end;
	}

	uint64_t size() const {
		return end - begin;
	}

	T& front() {
		return data[begin % max_size];
	}
	
	bool push_non_blocking(T&& e) {
		if (end - begin < max_size) {
			data[end % max_size] = std::move(e);
			end++;
			cv_read.notify_one();
			return true;
		}
		return false;
	}

	void push(T&& e) {
		while (1) {
			for (int i = 0; i < spin_loop; i++) {
				if (end - begin < max_size) {
					data[end % max_size] = std::move(e);
					end++;
					cv_read.notify_one();
					return;
				}
			}
		
			std::unique_lock<std::mutex> lock(mx);
			cv_write.wait_for(lock, std::chrono::microseconds(1000));
		}
	}
	
	void push_wait(bool single_cycle = false) {
		do {
			for (int i = 0; i < spin_loop; i++) {
				if (end - begin < max_size) {
					return;
				}
			}
		
			std::unique_lock<std::mutex> lock(mx);
			cv_write.wait_for(lock, std::chrono::microseconds(1000));
		} while (!single_cycle);
	}

	bool pop_non_blocking(T& result) {
		if (begin < end) {
			result = std::move(data[begin % max_size]);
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
					result = std::move(data[begin % max_size]);
					begin++;
					cv_write.notify_one();
					return;
				}
			}
		
			std::unique_lock<std::mutex> lock(mx);
			cv_read.wait_for(lock, std::chrono::microseconds(1000));
		}
	}

	void pop() {
		while (1) {
			for (int i = 0; i < spin_loop; i++) {
				if (begin < end) {
					begin++;
					cv_write.notify_one();
					return;
				}
			}
		
			std::unique_lock<std::mutex> lock(mx);
			cv_read.wait_for(lock, std::chrono::microseconds(1000));
		}
	}

	void pop_wait(bool single_cycle = false) {
		do {
			for (int i = 0; i < spin_loop; i++) {
				if (begin < end) {
					return;
				}
			}
		
			std::unique_lock<std::mutex> lock(mx);
			cv_read.wait_for(lock, std::chrono::microseconds(1000));
		} while (!single_cycle);
	}

	

protected:
	std::mutex         		mx;
	std::condition_variable cv_read;
	std::condition_variable cv_write;
	int    			        max_size;
	uint16_t 		        spin_loop;
	std::vector<T>		    data;
	std::atomic<uint64_t>   begin;
	std::atomic<uint64_t>    end;
};
