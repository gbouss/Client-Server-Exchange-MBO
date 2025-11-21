#include <bits/stdc++.h>    

#include "common/client/client.h"
#include "common/book/book.h"
#include "common/thread_pool/thread_pool.h"

const int THREAD_COUNT = 4;

int main(int argc, char* argv[]) {
    // create client
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " <server_address> <port>\n";
        return -1;
    }

    std::string server_address = argv[1];
    uint16_t port = static_cast<uint16_t>(std::stoi(argv[2]));

    client c;

    // simulate processing incoming messages
    // this is the core of the client application
    vector<unordered_map<uint32_t, book>> books(THREAD_COUNT); // instrument_id to book mapping
    unordered_map<uint32_t, int> instrument_id_to_thread;
    instrument_id_to_thread[432669] = 0;
    books[0][432669].set_id(432669);
    vector<::msg_queue<dbn_container>> processing_queues(THREAD_COUNT);

    std::atomic<bool> request_to_exit(false);

    thread_pool distributor(1);
    thread_pool middle(4); // thread pool with 4 threads

    std::chrono::time_point<std::chrono::high_resolution_clock> connect_time;
    std::chrono::time_point<std::chrono::high_resolution_clock> last_dist_time;
    std::chrono::time_point<std::chrono::high_resolution_clock> disconnect_time;

    distributor.enqueue([&]{
        while (!request_to_exit) {
            dbn_container msg;
            if (c.incoming_msgs.empty()) {
                c.incoming_msgs.pop_wait(true);
                continue;
            }
            c.incoming_msgs.pop(msg);
            // cout << "Distributor received message for instrument_id: " << msg.hd.instrument_id << "\n";
            uint32_t instrument_id = msg.hd.instrument_id;
            int thread_index;
            {
                auto it = instrument_id_to_thread.find(instrument_id);
                if (it == instrument_id_to_thread.end()) {
                    std::cerr << "Unknown instrument_id: " << instrument_id << "\n";
                } else {
                    thread_index = it->second;
                }
            }
            
            // FIXME(Ghazi): blocking push, consider non-blocking with backpressure handling
            processing_queues[thread_index].push(move(msg));
            last_dist_time = std::chrono::high_resolution_clock::now();
        }
    });

    for (int i = 0; i < THREAD_COUNT; i++) {
        middle.enqueue([&, i]() {
            auto& book_map = books[i];
            auto& queue = processing_queues[i];
            while (!request_to_exit) {
                dbn_container msg;
                if (queue.empty()) {
                    queue.pop_wait(true);
                    continue;
                }
                queue.pop(msg);
                uint32_t instrument_id = msg.hd.instrument_id;
                auto it = book_map.find(instrument_id);
                if (it != book_map.end()) {
                    book& b = it->second;
                    b.on_msg(msg);
                } else {
                    std::cerr << "Book not found for instrument_id: " << instrument_id << "\n";
                }
            }
        });
    }
    
    class client_observer : public client::observer {
    public:
        std::function<void()> on_connect_callback;
        std::function<void()> on_disconnect_callback;
        void on_connect() override {
            if (on_connect_callback) {
                on_connect_callback();
            };
            std::cout << "Connected to server.\n";
        }
        void on_disconnect() override {
            if (on_disconnect_callback) {
                on_disconnect_callback();
            }
            std::cout << "Disconnected from server.\n";
        }
    };
    
    client_observer obs;
    obs.on_connect_callback = [&](){
        connect_time = std::chrono::high_resolution_clock::now();
        std::cout << "Observer: Connected! ";
        std::chrono::nanoseconds ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
            std::chrono::system_clock::now().time_since_epoch()
        );
        std::cout << ns.count() << " ns\n";
    };
    obs.on_disconnect_callback = [&](){
        request_to_exit = true;
        disconnect_time = std::chrono::high_resolution_clock::now();
        std::cout << "Observer: Disconnected!\n";
    };
    c.subscribe(&obs);



    // connect to server
    if (!c.connect(server_address, port)) {
        std::cerr << "Failed to connect to server at " << server_address << ":" << port << "\n";
        return -1;
    }

    // wait for the client to receive all messages
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    // disconnect from server
    cout << "Disconnecting from server...\n";
    c.disconnect();
    c.unsubscribe(&obs);
    request_to_exit = true;
    
    cout << "Shutting down processing threads...\n";
    distributor.shutdown();
    middle.shutdown();
    
    // print connection duration
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(disconnect_time - connect_time).count();
    std::cout << "Connection duration: " << duration << " microseconds\n";
    duration = std::chrono::duration_cast<std::chrono::microseconds>(last_dist_time - connect_time).count();
    std::cout << "Connection ==> Last distributed : duration: " << duration << " microseconds\n";

    cout << "Client application exiting.\n";

    return 0;
}
