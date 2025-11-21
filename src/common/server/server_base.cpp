#include <bits/stdc++.h>

#include "common/server/server_base.h"

server_base::server_base() {
}

server_base::~server_base() {
	stop();
}

bool server_base::start(const std::string& bind_address /*= "localhost"*/, uint16_t port /*= 10000*/)  {
	if (running()) {
		return true;
	}
	
	unique_ptr<Socket> s(new Socket(AF_INET,SOCK_STREAM,0));
	int optVal = 1;
	char port_s[8];
	sprintf(port_s, "%i", port);
	if (   s->socket_set_opt(SOL_SOCKET, SO_REUSEADDR, &optVal) < 0  //You can reuse the address and the port
		|| s->bind(bind_address, port_s) < 0  //Bind socket
		|| s->listen(1000) < 0) {  //Start listening for incoming connections (10 => maximum of 10 Connections in Queue)
		s->socket_shutdown(2);
		s->close();
		return false;
	}
	
	server_sock = move(s);
	request_to_exit = false;
	listener = thread([this]() { this->thread_proc(); });
	return true;
}

void server_base::stop() {
	if (running()) {
		if (server_sock) {
			server_sock->socket_shutdown(2);
			server_sock->close();
		}
		
		request_to_exit = true;
		listener.join();		
	}
	
	listener = {};
	server_sock = {};
}

bool server_base::running() {
	return (listener.joinable());
}

void server_base::on_accept(unique_ptr<Socket> s) {
	// default is to just close the socket
	s->socket_shutdown(2);
	s->close();
}

void server_base::thread_proc() {
	while (!request_to_exit) {
		while (true) {
			vector<Socket> reads(1);
			reads[0] = *server_sock;
			int seconds = 1; //Wait 1 seconds for incoming Connections
			if(Socket::select(&reads, NULL, NULL, seconds) < 1){ //Socket::select waits until masterSocket reveives some input (for example a new connection)
				//No new Connection
				continue;
			}else{
				//Something happens, let's accept the connection
				break;
			}
		}

		unique_ptr<Socket> s(server_sock->accept());  //Accept the incoming connection and creates a new Socket to the client
		s->set_blocking();

		on_accept(move(s));
	};
}
