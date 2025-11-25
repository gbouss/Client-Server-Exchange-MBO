#include <bits/stdc++.h>    

#include "common/client/client.h"
#include "common/book/book.h"
#include "common/thread_pool/thread_pool.h"

const int THREAD_COUNT = 8;

// Assume all your class definitions (book, side, level, order, order_bare, order_side enum)
// are available in scope.

// Helper function to escape strings for JSON (not strictly needed here as we have no strings in data)
std::string json_escape(const std::string& s) {
    std::stringstream ss;
    for (char c : s) {
        if (c == '"' || c == '\\' || c == '/' || c == '\b' || c == '\f' || c == '\n' || c == '\r' || c == '\t') {
            ss << '\\';
            if (c == '"') ss << '"';
            else if (c == '\\') ss << '\\';
            else if (c == '/') ss << '/';
            else if (c == '\b') ss << 'b';
            else if (c == '\f') ss << 'f';
            else if (c == '\n') ss << 'n';
            else if (c == '\r') ss << 'r';
            else if (c == '\t') ss << 't';
        } else {
            ss << c;
        }
    }
    return ss.str();
}

// Function to generate JSON for a single Order
std::string order_to_json(const order* o) {
    std::stringstream ss;
    ss << "{"
       << "\"id\":" << o->id << ","
       << "\"price\":" << o->price << ","
       << "\"size\":" << o->size //<< ","
       //<< "\"side\":\"" << (o->side == order_side::BID ? "BID" : "ASK") << "\""
       << "}";
    return ss.str();
}

// Function to generate JSON for a single Level
std::string level_to_json(const level* lvl) {
    std::stringstream ss;
    ss << "{"
       << "\"price\":" << lvl->get_price() << ","
       << "\"order_count\":" << lvl->get_order_list().size() << ","
       << "\"orders\":[";
    
    bool first_order = true;
    for (auto curr = lvl->get_order_list().begin(); curr != lvl->get_order_list().end(); curr = curr->get_next()) {
        if (!first_order) ss << ",";
        ss << order_to_json(static_cast<const order*>(curr));
        first_order = false;
    }
    
    ss << "]}";
    return ss.str();
}

// Function to generate JSON for a single Side (Ask or Bid)
std::string side_to_json(const side& s, order_side side_type) {
    std::stringstream ss;
    ss << "{"
       << "\"level_count\":" << s.get_levels().size() << ","
       << "\"levels\":[";

    // Need to sort levels for a meaningful, consistent book view
    std::vector<level*> sorted_levels;
    for (const auto& pair : s.get_levels()) {
        sorted_levels.push_back(pair.second);
    }
    
    // Sort Bids descending, Asks ascending
    if (side_type == order_side::BID) {
        std::sort(sorted_levels.begin(), sorted_levels.end(), [](const level* a, const level* b) {
            return a->get_price() > b->get_price();
        });
    } else {
        std::sort(sorted_levels.begin(), sorted_levels.end(), [](const level* a, const level* b) {
            return a->get_price() < b->get_price();
        });
    }

    bool first_level = true;
    for (const level* lvl : sorted_levels) {
        if (!first_level) ss << ",";
        ss << level_to_json(lvl);
        first_level = false;
    }

    ss << "]}";
    return ss.str();
}

// The main function to dump the entire Book to a JSON string
std::string dump_book_to_json(const book& b, uint64_t ts_recv, uint64_t ts_processed) {
    // Acquire the book's lock before accessing internal state
    std::stringstream ss;
    ss << "{"
       << "\"ts_recv\":" << ts_recv << ","
       << "\"ts_processed\":" << ts_processed << ","
       << "\"book_id\":" << b.get_id() << ","
       << "\"ask_side\":" << side_to_json(b.get_ask_side(), order_side::ASK) << ","
       << "\"bid_side\":" << side_to_json(b.get_bid_side(), order_side::BID)
       << "}";
    
    // Note: This produces a single-line, compact JSON string.
    // Pretty printing (indentation, newlines) requires much more complex manual string building.
    return ss.str();
}


int main(int argc, char* argv[]) {
    // create client
    if (argc < 3) {
        std::cerr << "Client : " << "Usage: " << argv[0] << " <server_address> <port>\n";
        return -1;
    }

    std::string server_address = argv[1];
    uint16_t port = static_cast<uint16_t>(std::stoi(argv[2]));

    bool do_replay_the_market = true;
    if (argc >= 4 && string("no-replay") == argv[3]) {
        do_replay_the_market = false;
    }

    std::cout << "Client : sleeping for 2 seconds, before start\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    



    client c;




    // simulate processing incoming messages
    // this is the core of the client application
    vector<unordered_map<uint32_t, book>> books(THREAD_COUNT); // instrument_id to book mapping
    unordered_map<uint32_t, int> instrument_id_to_thread;
    instrument_id_to_thread[432669] = 0;
    books[0][432669].set_id(432669);
    for (int instrument_id = 0; instrument_id < 1000; instrument_id++) {
        int thread_id = instrument_id % THREAD_COUNT;
        instrument_id_to_thread[instrument_id] = thread_id;
        books[thread_id][instrument_id].set_id(instrument_id);
    }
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
            // cout << "Client : " << "Distributor received message for instrument_id: " << msg.hd.instrument_id << "\n";
            uint32_t instrument_id = msg.hd.instrument_id;
            int thread_index;
            {
                auto it = instrument_id_to_thread.find(instrument_id);
                if (it == instrument_id_to_thread.end()) {
                    std::cerr << "Server : " << "Unknown instrument_id: " << instrument_id << "\n";
                } else {
                    thread_index = it->second;
                }
            }
            
            // FIXME(Ghazi): blocking push, consider non-blocking with backpressure handling
            processing_queues[thread_index].push(move(msg));
            last_dist_time = std::chrono::high_resolution_clock::now();
        }
    });

    vector<vector<dbn_container>> backup_vec(THREAD_COUNT);

    for (int thread_id = 0; thread_id < THREAD_COUNT; thread_id++) {
        middle.enqueue([&, thread_id]() {
            auto& book_map = books[thread_id];
            auto& queue = processing_queues[thread_id];
            auto& backup = backup_vec[thread_id];
            backup.reserve(40000);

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
                    std::chrono::nanoseconds ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
                        std::chrono::system_clock::now().time_since_epoch()
                    );
                    msg.hd.ts_event = ns.count();
                    if (backup.size() >= backup.capacity() - 100) {
                        backup.reserve(backup.capacity() + 40000);
                    }
                    backup.push_back(msg);
                } else {
                    std::cerr << "Server : " << "Book not found for instrument_id: " << instrument_id << "\n";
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
            cout << "Client : " << "Connected to server.\n";
        }
        void on_disconnect() override {
            if (on_disconnect_callback) {
                on_disconnect_callback();
            }
            cout << "Client : " << "Disconnected from server.\n";
        }
    };
    
    client_observer obs;
    obs.on_connect_callback = [&](){
        connect_time = std::chrono::high_resolution_clock::now();
        cout << "Client : " << "Observer: Connected! ";
        std::chrono::nanoseconds ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
            std::chrono::system_clock::now().time_since_epoch()
        );
        cout << "Client : " << ns.count() << " ns\n";
    };
    obs.on_disconnect_callback = [&](){
        request_to_exit = true;
        disconnect_time = std::chrono::high_resolution_clock::now();
        cout << "Client : " << "Observer: Disconnected!\n";
    };
    c.subscribe(&obs);



    // connect to server
    if (!c.connect(server_address, port)) {
        std::cerr << "Server : " << "Failed to connect to server at " << server_address << ":" << port << "\n";
        return -1;
    }

    // wait for the client to receive all messages
    /*
    while (true) {
        auto now = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(now - last_dist_time).count();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        if (duration > 250000) {
            break;
        }
    }
    */

    std::this_thread::sleep_for(std::chrono::milliseconds(15000));

    // disconnect from server
    cout << "Client : " << "Disconnecting from server...\n";
    c.disconnect();
    c.unsubscribe(&obs);
    request_to_exit = true;
    
    cout << "Client : " << "Shutting down processing threads...\n";
    distributor.shutdown();
    middle.shutdown();
    
    // print connection duration
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(disconnect_time - connect_time).count();
    cout << "Client : " << "Connection duration: " << duration << " microseconds\n";
    duration = std::chrono::duration_cast<std::chrono::microseconds>(last_dist_time - connect_time).count();

    cout << "*************************************************************\n";
    cout << "*************************************************************\n";
    cout << "\n";
    cout << "Client : " << "Connection ==> Last processed message : duration: " << duration << " microseconds\n";
    cout << "\n";
    cout << "*************************************************************\n";
    cout << "*************************************************************\n";
    int processed = 0;
    for (auto& b : backup_vec) {
        processed += b.size();
    }
    cout << "Client : " << "Processed " << processed << " messages in total.\n";

    cout << "Client : " << "Replaying the book, for correctness check\n";



    
    if (do_replay_the_market) {
        cout << "*************************************************************\n";
        cout << "*************************************************************\n";
        cout << "\n";
        cout << "Client : " << "Writing compact JSON Output to /tmp/client_book_replay.json" << std::endl;
        cout << "\n";
        cout << "*************************************************************\n";
        cout << "*************************************************************\n";

        book b;
        ofstream logfile("/tmp/client_book_replay.json");
        logfile << "[\n";
        auto& backup = backup_vec[0];
        for (int msg_i = 0; msg_i < backup.size(); msg_i++) {
            if (msg_i > 0) {
                logfile << ",\n";
            }
            b.set_id(msg_i);
            b.on_msg(backup[msg_i]);
            logfile << dump_book_to_json(b, backup[msg_i].ts_recv, backup[msg_i].hd.ts_event) << "\n";
        }
        logfile << "\n]";
        logfile.close();
    }


    double latency = 0.0;
    long N = 0;
    for (auto& backup : backup_vec) {
        for (int msg_i = 0; msg_i < backup.size(); msg_i++) {
            latency += (backup[msg_i].hd.ts_event - backup[msg_i].ts_recv) / 1000.0;
            N ++;
        }
    }
    printf("Average client-side latency %1.6lf us\n", latency / N);

    cout << "Client : " << "All done.\n";
    cout << "Client : " << "Client application exiting.\n";

    return 0;
}
