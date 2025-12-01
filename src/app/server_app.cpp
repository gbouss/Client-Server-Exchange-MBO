#include "common/server/server.h"
#include "common/thread_pool/thread_pool.h"

const int THREAD_COUNT = 4;


int main(int argc, char* argv[]) {
    // TODO: Implement server logic

    if (argc < 4) {
        cout << "Server : " << "Usage: " << argv[0] << " <server_address> <port> <json-stream> [<instruments-count>]\n";
        return -1;
    }

    int INSTRUMENTS_COUNT = 1;
    if (argc >= 5) {
        INSTRUMENTS_COUNT = atoi(argv[4]);
    }


    std::string server_address = argv[1];
    uint16_t port = static_cast<uint16_t>(std::stoi(argv[2]));;



    server srv(4);

    class server_observer : public server::observer {
    public:
        std::function<void(server::client_entry* client,
                           std::shared_ptr<server::sender_entry> sender)> on_accept_callback;
        std::function<void(server::client_entry* client)> on_disconnect_callback;
        void on_accept(server::client_entry* client,
                       std::shared_ptr<server::sender_entry> sender) override {
            if (on_accept_callback) {
                on_accept_callback(client, sender);
            };
            cout << "Server : " << "New client connected.\n";
        }
        void on_disconnect(server::client_entry* client) override {
            if (on_disconnect_callback) {
                on_disconnect_callback(client);
            }
            cout << "Server : " << "Client disconnected.\n";
        }
    };


    vector<dbn_container> preloaded_messages_seed;
    preloaded_messages_seed.reserve(40000);  
    {
        // FIXME(Ghazi): Load JSON stream 
        // no time for proper reading/parsing
        std::ifstream infile(argv[3]);
        std::string line;
        dbn_container msg;
        char side, action;
        while (std::getline(infile, line)) {
            // parse line into dbn_container
            // very naive parsing for illustration
            // {"ts_recv":"1758742200001385399","hd":{"ts_event":"1758742200000860311","rtype":160,"publisher_id":1,"instrument_id":432669},"action":"A","side":"A","price":"64830000000","size":1,"channel_id":26,"order_id":"8058566314544","flags":128,"ts_in_delta":17528,"sequence":94225061}
            if (sscanf(line.c_str(),
                "{\"ts_recv\":\"%" PRIu64 "\",\"hd\":{\"ts_event\":\"%" PRIu64 "\",\"rtype\":%hhu,\"publisher_id\":%u,\"instrument_id\":%u},\"action\":\"%c\",\"side\":\"%c\",\"price\":\"%" PRId64 "\",\"size\":%u,\"channel_id\":%hhu,\"order_id\":\"%" PRIu64 "\",\"flags\":%hhu,\"ts_in_delta\":%u,\"sequence\":%" PRIu64 "}",
                &msg.ts_recv,
                &msg.hd.ts_event,
                (uint8_t*)&msg.hd.rtype,
                &msg.hd.publisher_id,
                &msg.hd.instrument_id,
                &action,
                &side,
                &msg.payload.order.price,
                &msg.payload.order.size,
                &msg.payload.order.channel_id,
                &msg.payload.order.id,
                &msg.payload.order.flags,
                &msg.payload.order.ts_in_delta,
                &msg.payload.order.sequence) != 14) {
                cerr << "Server : "  << "Failed to parse line: " << line << "\n";
                return -1;
            }
            msg.payload.order.action = static_cast<order_action>(action);
            msg.payload.order.side   = static_cast<order_side>(side);
            preloaded_messages_seed.push_back(msg);
        }
    }
    cout << "Server : " << "Preloaded " << preloaded_messages_seed.size() << " messages from " << argv[3] << "\n";

    // let us contruct a market with N instruments

    vector<dbn_container> preloaded_messages;
    preloaded_messages.reserve(INSTRUMENTS_COUNT * preloaded_messages_seed.size() + 10);
    vector<int> next_msg(INSTRUMENTS_COUNT);
    fill(next_msg.begin(), next_msg.end(), 0);

    if (INSTRUMENTS_COUNT <= 1) {
        preloaded_messages = preloaded_messages_seed;
    } else {
        cout << "Server : " << "Constructing a realistic market with " << INSTRUMENTS_COUNT << " instruments, " 
            << INSTRUMENTS_COUNT*preloaded_messages_seed.size() << " messages.\n";
        while (true) {
            bool more = false;
            for (int instrument_id = 0; instrument_id < INSTRUMENTS_COUNT; instrument_id++) {
                if (next_msg[instrument_id] < preloaded_messages_seed.size()) {
                    more = true;
                    int now = std::min((int)preloaded_messages_seed.size() - next_msg[instrument_id], + 1 + (rand() % 15));
                    for (int i = 0; i < now; i++) {
                        auto msg = preloaded_messages_seed[next_msg[instrument_id]++];
                        msg.payload.order.id = instrument_id;
                        preloaded_messages.push_back(msg);
                    }
                }
            }
            if (!more) {
                break;
            }
        }
        cout << "Server: Done.";
    }
    

    thread_pool preloader(2);

    server_observer obs;
    obs.on_accept_callback = [&](server::client_entry* client,
                                 std::shared_ptr<server::sender_entry> sender) {
        std::chrono::nanoseconds ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
            std::chrono::system_clock::now().time_since_epoch()
        );
        cout << "Server : " << "Observer: Client accepted at " << ns.count() << " ns\n";
        // start preloading messages to client queue
        preloader.enqueue([client, sender, &preloaded_messages]() {
            int i = 0;
            for (const auto& msg : preloaded_messages) {
                sender->outgoing_msgs.push(server::sender_entry::queue_item{client, msg});
            }
        });
        cout << "Server : " << "Observer: sent " << preloaded_messages.size() << " messages\n";
    };

    atomic<bool> request_to_exit(false);
    obs.on_disconnect_callback = [&](server::client_entry* client){
        cout << "Server : " << "Observer: Client disconnected! Server about to shut down\n";
        request_to_exit = true;
    };
    srv.subscribe(&obs);




    if (!srv.start(server_address, port)) {
        cerr << "Server : "  << "Failed to start server at " << server_address << ":" << port << "\n";
        return -1;
    }

    while (srv.running() && !request_to_exit) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    srv.unsubscribe(&obs);
    srv.stop();
    preloader.shutdown();

    cout << "Server : " << "Server shut down gracefully.\n";

    return 0;
}
