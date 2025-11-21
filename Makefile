



CC     := g++
CFLAGS := --std=c++14 -Iinclude -Iexternal

headers     := $(wildcard include/*/*.h) $(wildcard external/Socket.cpp/*.h)

common_src  := $(wildcard src/book/*.cpp)
Socket_src  := $(wildcard external/Socket.cpp/*.cpp)
server_src  := $(wildcard src/server/*.cpp)
client_src  := $(wildcard src/client/*.cpp)
app_src     := $(wildcard src/app/*.cpp)

common_obj  := $(common_src:%.cpp=%.o)
Socket_obj  := $(Socket_src:%.cpp=%.o)
server_obj  := $(server_src:%.cpp=%.o)
client_obj  := $(client_src:%.cpp=%.o)
app_obj     := $(app_src:%.cpp=%.o)

all: client server test

.PHONY: all client server test



client: $(common_obj) $(Socket_obj) $(client_obj) src/app/client_app.cpp
	mkdir -p bin
	$(CC) $(CFLAGS) $(common_obj) $(Socket_obj) $(client_obj) src/app/client_app.cpp -o bin/client_app

server: $(common_obj) $(Socket_obj) $(server_obj) src/app/server_app.cpp
	mkdir -p bin
	$(CC) $(CFLAGS) $(common_obj) $(Socket_obj) $(server_obj) src/app/server_app.cpp -o bin/server_app

test:
	@echo "Test target not yet implemented."

%.o: %.cpp $(headers)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf bin
	rm -f $(common_obj) $(Socket_obj) $(server_obj) $(client_obj) $(test_obj)


