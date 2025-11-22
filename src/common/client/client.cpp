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

	int buf_size = 1024 * 1024;
    if (setsockopt(s->sock, SOL_SOCKET, SO_RCVBUF, &buf_size, sizeof(int)) == -1) {
        std::cerr << "setsockopt error" << std::endl;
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
			if (obs) {
				cout << "client::disconnect() : Notifying observer of disconnect: " << obs << "\n";
				obs->on_disconnect();
			}
		}
	}
}

bool client::running() {
	return (reader.joinable());
}

void client::thread_proc() {
	auto notify_disconnect = [&]() {
		// Notify observers of disconnect event
		{
			std::lock_guard<std::mutex> lock(mx_observers);
			for (auto* obs : observers) {
				cout << "client::thread_proc() 1 : Notifying observer of disconnect: " << obs << "\n";
				if (obs) obs->on_disconnect();
			}
		}
	};

	bool got_size = false;
	uint8_t size;
	int total_bytes_read = 0;
	char buffer[sizeof(dbn_container)];

	while (!request_to_exit) {
		vector<Socket> reads(1);
		reads[0] = *client_sock;
		int seconds = 1; //Wait 1 seconds for incoming Connections
		if(Socket::select(&reads, NULL, NULL, seconds) < 1){ //Socket::select waits until masterSocket reveives some input (for example a new connection)
			//Something went wrong
		}else{
			//Something happens, let's accept the connection
			if (!got_size) {
				total_bytes_read = 0;  // in buffer
				int n = (int)recv(client_sock->sock, &size, 1, 0);
				if (n < 0) {
					if (errno == EWOULDBLOCK || errno == EAGAIN) {
						continue;
					}
					notify_disconnect();
					return;
				} else if (n == 0) {
					notify_disconnect();
					return;
				}
			}
			got_size = true;	

			int k = (int)recv(client_sock->sock, buffer + total_bytes_read, size - total_bytes_read, 0);
			if (k < 0) {  // on_disconnect
				if (errno == EWOULDBLOCK || errno == EAGAIN) {
					continue;
				}
				notify_disconnect();
				return;
			} else {
				if (k == 0) {
					notify_disconnect();
					return;
				}
				total_bytes_read += k;
				if (total_bytes_read < size) {
					continue;
				}
			}

			// FIXME(Ghazi) : handle partial reads
			// for now we assume that we always read a full dbn_container
			static int nms = 0;
			auto msg_time = std::chrono::high_resolution_clock::now();
			dbn_container msg;
			if (!msg.deserialize(buffer, total_bytes_read)) {
				cout << "Client :: message deserialization failed\n";
				notify_disconnect();
				return;
			}
			std::chrono::nanoseconds ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
				std::chrono::system_clock::now().time_since_epoch()
			);
			msg.ts_recv = ns.count();
			incoming_msgs.push(move(msg));
			got_size = false;
			total_bytes_read = 0;
		}
	};
}

