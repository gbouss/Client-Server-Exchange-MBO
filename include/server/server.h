#pragma once

#include <bits/stdc++.h>

#include "server/server_base.h"

struct dbn_container {};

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

protected:
	void thread_proc(int thread_index);

protected: 
	struct client_entry {
		unique_ptr<Socket>  	sock;
		vector<dbn_container>	sub;			 // market data to be sent to the client upon subscription to an instrument
		int 					sub_sent = 0;    // how many have been sent already, from the "sub"
		int			            next_msg = -1;	 // next message index to be sent (within the circular buffer of this thread)
	};
	
	struct sender_thread {
		std::mutex	 mx;
		thread 		 sender;
		atomic<bool> request_to_exit;
		
		vector<shared_ptr<client_entry>> clients;		
	};
	
	int 								thread_count;
	vector<shared_ptr<sender_thread>>	senders;
};
