#pragma once

#include <bits/stdc++.h>

#include "common/dbn/dbn_container.h"
#include "common/server/server_base.h"
#include "common/msg_queue/msg_queue.h"

class server: public server_base {
public:
	server(int thread_count_);
	server(const server&) = delete;
	server(server&&) = default;
	virtual ~server();

	server& operator = (const server&) = delete;
	server& operator = (server&&) = default;
	
	virtual bool start(const std::string& bind_address = "localhost", uint16_t port = 10000);
	virtual void stop();
	//virtual bool running();

	virtual void on_accept(unique_ptr<Socket> s);
	
	// fails if called while already running
	bool set_thread_count(int thread_count_);


	class client_entry {
	public:
		unique_ptr<Socket>  	sock;
		::msg_queue<dbn_container>  q;  // FIXME(Ghazi) : to be configured
	};

	class observer {
		friend class server;
		server* s = nullptr;
	public:
		virtual ~observer() {
			if (s) {
				s->unsubscribe(this);
			}
			s = nullptr;
		}
		
		server* get_server() const { return s; }
		virtual void on_accept(shared_ptr<client_entry>) = 0;
		virtual void on_disconnect(shared_ptr<client_entry>) = 0;
	};
	
	// observer for connections
	void subscribe(observer* o);
	void unsubscribe(observer* o);

protected:
	void thread_proc(int thread_index);

protected: 
	class sender_thread {
	public:
		std::mutex	 mx;
		thread 		 sender;
		atomic<bool> request_to_exit;
		
		vector<shared_ptr<client_entry>> clients;		
	};
	
	
	int 								thread_count;
	vector<shared_ptr<sender_thread>>	senders;	

	std::mutex mx;
	std::unordered_set<observer*>       observers;
};
