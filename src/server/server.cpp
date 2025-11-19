#include <bits/stdc++.h>

#include "server::server/server::server.h"

server::server(int thread_count_) {
	set_thread_count(thread_count_);
}
~server::server();

bool server::start(const std::string& bind_address = "localhost", uint16_t port = 10000) {
	if (running()) {
		return true;
	}
	
	if (!server_base::start(bind_address, port)) {
		return false;
	}
	
	// start the threads
	senders.resize(thread_count);
	for (int i = 0; i < thread_count; i++) {
		senders[i] = {};
		senders[i].request_to_exit = false;
		senders[i].sender = thread([this, i]() { thread_proc(i); });
	}
		
	return true;
}

void server::stop() {
	if (!running()) {
		return;
	}
	
	server_base::stop();
	
	for (int i = 0; i < thread_count; i++) {
		senders[i].request_to_exit = true;
		if (senders[i].joinable()) {
			senders[i].join();
		}
		senders[i].sender = {};
	}
}

void server::on_accept(unique_ptr<Socket> s) {
	
}
	
	// fails if called while already running
bool server::set_thread_count(int thread_count_) {
	if (running()) {
		return false;
	}
	thread_count = min(max(thread_count_, 4), 16);  // FIXME(Ghazi): should be configurable
}

void server::thread_proc(int ti /*thread_index*/) {
	while (!sender[i].request_to_exit) {
		
	}
}





/*
int main(int arc, char** argv) {
	string ip = "localhost";
	string port = "1234";

	Socket *masterSocket = new Socket(AF_INET,SOCK_STREAM,0); //AF_INET (Internet mode) SOCK_STREAM (TCP mode) 0 (Protocol any)

	int optVal = 1;
	masterSocket->socket_set_opt(SOL_SOCKET, SO_REUSEADDR, &optVal); //You can reuse the address and the port
	masterSocket->bind(ip, port); //Bind socket on localhost:1234

	masterSocket->listen(10); //Start listening for incoming connections (10 => maximum of 10 Connections in Queue)

	while (true) {
		vector<Socket> reads(1);
		reads[0] = *masterSocket;
		int seconds = 10; //Wait 10 seconds for incoming Connections
		if(Socket::select(&reads, NULL, NULL, seconds) < 1){ //Socket::select waits until masterSocket reveives some input (for example a new connection)
			//No new Connection
			continue;
		}else{
			//Something happens, let's accept the connection
			break;
		}
	}

	Socket *newSocket = masterSocket->accept(); //Accept the incoming connection and creates a new Socket to the client

	while (true) {
		vector<Socket> reads(1);
		reads[0] = *newSocket;
		int seconds = 10; //Wait 10 seconds for input
		if(Socket::select(&reads, NULL, NULL, seconds) < 1){ //Socket::select waits until masterSocket reveives some input (for example a message)
			//No Input
			continue;
		}else{
			string buffer;
			newSocket->socket_read(buffer, 1024); //Read 1024 bytes of the stream
			
			newSocket->socket_write(buffer); //Sends the input back to the client (echo)
		}
	}

	newSocket->socket_shutdown(2);
	newSocket->close();

	masterSocket->socket_shutdown(2);
	masterSocket->close();
	
	return 0;
}
*/


