


CC     := g++
CFLAGS := --std=c++14 -Iinclude -Iexternal/Socket.cpp/

common_src  := $(wildcard src/book/*.cpp)
Socket_src  := $(wildcard external/Socket.cpp/*.cpp)
server_src  := $(wildcard src/server/*.cpp)
client_src  := $(wildcard src/client/*.cpp)

common_obj  := $(common_src:src/book/%.cpp=bin/src/book/%.o)
Socket_obj  := $(Socket_src:external/Socket.cpp/%.cpp=bin/external/Socket.cpp/%.o)
server_obj  := $(server_src:src/server/%.cpp=bin/src/server/%.o)
client_obj  := $(client_src:src/client/%.cpp=bin/src/client/%.o)


all: server client test

.PHONY: all

server: bin_folder    common      $(Socket_obj) $(server_obj)
	$(CC) $(CFLAGS) $(common_obj) $(Socket_obj) $(server_obj) -o bin/server

client: bin_folder    common      $(Socket_obj) $(client_obj)
	$(CC) $(CFLAGS) $(common_obj) $(Socket_obj) $(client_obj) -o bin/client

test: bin_folder      common      $(Socket_obj) $(test_obj)
	$(CC) $(CFLAGS) $(common_obj) $(Socket_obj) $(test_obj) -lgtest  -o bin/test

common: bin_folder $(common_obj)
	
	 
bin/%.o: %.cpp
	$(CC) $(CFLAGS) -c $(@:bin/%.o=%.cpp) -o $@

bin_folder:
	mkdir -p bin/src/book/ bin/external/Socket.cpp/ bin/src/server/ bin/src/client/

clean:
	rm -rf bin


