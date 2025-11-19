


CC     := g++
CFLAGS := --std=c++14 -Iinclude -Iexternal

headers     := $(wildcard src/*/*.h)

common_src  := $(wildcard src/book/*.cpp)
Socket_src  := $(wildcard external/Socket.cpp/*.cpp)
server_src  := $(wildcard src/server/*.cpp)
client_src  := $(wildcard src/client/*.cpp)

common_obj  := $(common_src:src/%.cpp=bin/src/%.o)
Socket_obj  := $(Socket_src:external/Socket.cpp/%.cpp=bin/external/Socket.cpp/%.o)
server_obj  := $(server_src:src/server/%.cpp=bin/src/server/%.o)
client_obj  := $(client_src:src/client/%.cpp=bin/src/client/%.o)


all: server client test

.PHONY: all

server:               common      $(Socket_obj) $(server_obj)
	$(CC) $(CFLAGS) $(common_obj) $(Socket_obj) $(server_obj) -o bin/server

client:               common      $(Socket_obj) $(client_obj)
	$(CC) $(CFLAGS) $(common_obj) $(Socket_obj) $(client_obj) -o bin/client

test:                 common      $(Socket_obj) $(test_obj)
	$(CC) $(CFLAGS) $(common_obj) $(Socket_obj) $(test_obj) -lgtest  -o bin/test

common: $(common_obj)
	
	 
%.o: $(@:bin/%.o=%.cpp) $(headers)
	mkdir -p `dirname $@`
	$(CC) $(CFLAGS) -c $(@:bin/%.o=%.cpp) -o $@

clean:
	rm -rf bin


