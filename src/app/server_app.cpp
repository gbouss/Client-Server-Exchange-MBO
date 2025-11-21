#include "common/server/server.h"

int main(int argc, char* argv[]) {
    // TODO: Implement server logic

    if (argc < 4) {
        std::cout << "Usage: " << argv[0] << " <server_address> <port> <json-stream>\n";
    }

    std::string server_address = argv[1];
    uint16_t port = static_cast<uint16_t>(std::stoi(argv[2]));;



    server srv;

    class server_observer : public server::observer {
    public:
        std::function<void(std::shared_ptr<server::client_entry> client)> on_accept_callback;
        std::function<void(std::shared_ptr<server::client_entry> client)> on_disconnect_callback;
        void on_accept(std::shared_ptr<server::client_entry> client) override {
            std::cout << "New client connected.\n";
        }
        void on_disconnect(std::shared_ptr<server::client_entry> client) override {
            std::cout << "Client disconnected.\n";
        }
    };


    {
        // FIXME(Ghazi): Load JSON stream 
    }


    server_observer obs;
    obs.on_accept_callback = [&](std::shared_ptr<server::client_entry> client){
        std::cout << "Observer: Client accepted!\n";
    };
    obs.on_disconnect_callback = [&](std::shared_ptr<server::client_entry> client){
        std::cout << "Observer: Client disconnected!\n";
    };
    srv.subscribe(&obs);










    if (!srv.start(server_address, port)) {
        std::cerr << "Failed to start server at " << server_address << ":" << port << "\n";
        return -1;
    }

    while (srv.running()) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    return 0;
}
