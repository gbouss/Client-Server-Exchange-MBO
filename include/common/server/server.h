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
		friend class server;
		unique_ptr<Socket>  	sock;
	public:
	};

	class sender_entry {
		friend class server;

		unordered_map<client_entry*, shared_ptr<client_entry>> clients;		

		std::mutex	 mx;
		thread 		 sender;
		atomic<bool> request_to_exit;

	public:
		struct queue_item {
			friend class server;
		public:
			queue_item() = default;
			queue_item(client_entry* 	client_, const dbn_container& msg) 
				: client(client_), sent_size(false), sent_bytes(0) {
					msg.serialize(buffer, buffer_size);
				}
			queue_item(const queue_item&) = delete;
			queue_item(queue_item&&) = default;
			queue_item& operator = (const queue_item&) = delete;
			queue_item& operator = (queue_item&&) = default;
		private:
			client_entry* 	client;
			uint8_t sent_size   = 0;  // bool
			int     sent_bytes  = 0;
			int     buffer_size = 0;
			char    buffer[sizeof(dbn_container)];  // the maximum size
		};

		msg_queue<queue_item> outgoing_msgs;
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
		virtual void on_accept(client_entry*, shared_ptr<sender_entry>) = 0;
		virtual void on_disconnect(client_entry*) = 0;
	};
	
	// observer for connections
	void subscribe(observer* o);
	void unsubscribe(observer* o);

protected:
	void thread_proc(int thread_index);

protected: 
	int 								thread_count;
	vector<shared_ptr<sender_entry>>	senders;	

	std::mutex mx;
	std::unordered_set<observer*>       observers;
};
