#pragma once

#include <bits/stdc++.h>

#include "Socket.cpp/Socket.h"
#include "common/dbn/dbn_container.h"
#include "common/msg_queue/msg_queue.h"

class client {
public:
	client();
	client(const client&) = delete;
	client(client&&) = default;
	virtual ~client();

	client& operator = (const client&) = delete;
	client& operator = (client&&) = default;

	
	virtual bool connect(const std::string& server_address = "localhost", uint16_t port = 10000);
	virtual void disconnect();
	virtual bool running();


	class observer {
		public: 
			virtual ~observer() {}
			virtual void on_connect() = 0;
			virtual void on_disconnect() = 0;
	};

	void subscribe(observer* o) {
		std::lock_guard<std::mutex> lock(mx_observers);
		observers.push_back(o);
	}

	void unsubscribe(observer* o) {
		std::lock_guard<std::mutex> lock(mx_observers);
		observers.erase(std::remove(observers.begin(), observers.end(), o), observers.end());
	}

	msg_queue<dbn_container> incoming_msgs;

	
protected:
	void thread_proc();

protected:
	atomic<bool>		request_to_exit;
	thread 				reader;
	unique_ptr<Socket>  client_sock;

	mutex mx_observers;
	vector<observer*>	observers;
};
