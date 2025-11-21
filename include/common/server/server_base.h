#pragma once

#include <bits/stdc++.h>

#include "Socket.cpp/Socket.h"

class server_base {
public:
	server_base();
	server_base(const server_base&) = delete;
	server_base(server_base&&) = default;
	virtual ~server_base();

	server_base& operator = (const server_base&) = delete;
	server_base& operator = (server_base&&) = default;

	
	virtual bool start(const std::string& bind_address = "localhost", uint16_t port = 10000);
	virtual void stop();
	virtual bool running();
	
	virtual void on_accept(unique_ptr<Socket> s);

protected:
	void thread_proc();

protected:
	atomic<bool>		request_to_exit;
	thread 				listener;
	unique_ptr<Socket>  server_sock;
};
