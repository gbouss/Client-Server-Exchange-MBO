
CC     := g++
CFLAGS := --std=c++14 -Iinclude -Iexternal -O3

headers     := $(wildcard include/common/*/*.h) $(wildcard external/Socket.cpp/*.h)

common_src  := $(wildcard src/common/*/*.cpp)
Socket_src  := $(wildcard external/Socket.cpp/*.cpp)
app_src     := $(wildcard src/app/*.cpp)

common_obj  := $(common_src:%.cpp=%.o)
Socket_obj  := $(Socket_src:%.cpp=%.o)
app_obj     := $(app_src:%.cpp=%.o)

all: client server test

.PHONY: all client server test run_tests demo demo10 demo100


demo_with_log: run_server run_client

demo: run_server run_client_no_replay


run_client: client
	@sleep 2
	@killall client_app || true
	@echo "Starting client application..."
	@./bin/client_app localhost 11000

run_client_no_replay: client
	@sleep 2
	@killall client_app || true
	@echo "Starting client application..."
	@./bin/client_app localhost 11000 no-replay

run_server: server
	@killall server_app || true
	@unzip -o ./data/o.json.zip -d /tmp/
	@echo "Starting server application..."
	@./bin/server_app localhost 11000 /tmp/o.json ${DEMO_INST}


client: $(common_obj) $(Socket_obj) src/app/client_app.cpp | bin
	$(CC) $(CFLAGS) $(common_obj) $(Socket_obj) src/app/client_app.cpp -o bin/client_app

server: $(common_obj) $(Socket_obj) src/app/server_app.cpp | bin
	$(CC) $(CFLAGS) $(common_obj) $(Socket_obj) src/app/server_app.cpp -o bin/server_app

TEST_SRCS := $(wildcard test/*.cpp)

TEST_BINS := $(patsubst test/%.cpp,bin/%, $(TEST_SRCS))

test: $(common_obj) $(Socket_obj) $(TEST_BINS) | bin
	@true


run_tests: test
	@echo "Running all test binaries in bin/"
	@set -e; \
	for t in bin/*_test; do \
		if [ -x "$$t" ]; then \
			echo "----- Running $$t -----"; \
			"$$t" || exit $$?; \
		fi; \
	done; \
	echo "All tests passed.";

bin/%: test/%.cpp | bin
	$(CC) $(CFLAGS) $(common_obj) $(Socket_obj) $< -lgtest -lpthread -o $@

bin:
	mkdir -p bin

%.o: %.cpp $(headers)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf bin/
	rm -f $(common_obj) $(Socket_obj) $(test_obj)

