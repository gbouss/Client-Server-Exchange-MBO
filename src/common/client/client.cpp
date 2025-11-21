#include <bits/stdc++.h>

#include "common/client/client.h"

#include "common/dbn/dbn_container.h"

client::client() {
}

client::~client() {
	disconnect();
}

bool client::connect(const std::string& server_address /*= "localhost"*/, uint16_t port /*= 10000*/)  {
	if (running()) {
		return false;
	}

	unique_ptr<Socket> s(new Socket(AF_INET,SOCK_STREAM,0));
	char port_s[8];
	sprintf(port_s, "%i", port);
	string ip = Socket::ipFromHostName(server_address);

	if (s->connect(ip, port_s) < 0) {
		s->socket_shutdown(2);
		s->close();
		return false;
	}

	client_sock = move(s);
	request_to_exit = false;
	reader = thread([this]() { this->thread_proc(); });

	// Notify observers of connect event
	{
		std::lock_guard<std::mutex> lock(mx_observers);
		for (auto* obs : observers) {
			if (obs) obs->on_connect();
		}
	}
	return true;
}

void client::disconnect() {
	if (running()) {
		if (client_sock) {
			client_sock->socket_shutdown(2);
			client_sock->close();
		}
		request_to_exit = true;
		reader.join();      
	}
	reader = {};
	client_sock = {};

	// Notify observers of disconnect event
	{
		std::lock_guard<std::mutex> lock(mx_observers);
		for (auto* obs : observers) {
			if (obs) obs->on_disconnect();
		}
	}
}

bool client::running() {
	return (reader.joinable());
}

void client::thread_proc() {
	while (!request_to_exit) {
		while (true) {
			vector<Socket> reads(1);
			reads[0] = *client_sock;
			int seconds = 1; //Wait 1 seconds for incoming Connections
			if(Socket::select(&reads, NULL, NULL, seconds) < 1){ //Socket::select waits until masterSocket reveives some input (for example a new connection)
				//Something went wrong
			}else{
				//Something happens, let's accept the connection
				char buffer[128];
				int n = (int)recv(client_sock->sock, buffer, 1, 0);
				if (n < 0 || n > sizeof(dbn_container)) {
					// on_disconnect
					client_sock->socket_shutdown(2);
					client_sock->close();
					// Notify observers of disconnect event
					{
						std::lock_guard<std::mutex> lock(mx_observers);
						for (auto* obs : observers) {
							if (obs) obs->on_disconnect();
						}
					}
					return;
				}
				int k = (int)recv(client_sock->sock, buffer, k, 0);
				if (k < 0 || k < n) {
					// on_disconnect
					client_sock->socket_shutdown(2);
					client_sock->close();
					// Notify observers of disconnect event
					{
						std::lock_guard<std::mutex> lock(mx_observers);
						for (auto* obs : observers) {
							if (obs) obs->on_disconnect();
						}
					}
					return;
				}

				// FIXME(Ghazi) : handle partial reads
				// for now we assume that we always read a full dbn_container
				incoming_msgs.push(*((dbn_container*)buffer));
			}
		}
	};
}

