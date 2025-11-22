
** Note: this was written with the text editor "genay" under Ubuntu, with very limited autocompletion and context aware help.
** (at first at least)

The repo "https://github.com/KMakowsky/Socket.cpp" must be cloned at "external/Socket.cpp/"

The translated MBO is in the subfolder ./data/

A demo screenshot is in "./demo_resul/". 
Streaming & full book processing speed is 660k to 750k message/s.
Hopefully the book is correct.


Instructions on running the demo:
> make demo -j2
> # it prints the time it took to stream & process in the book the 38k message 
> # it writes a json containing the dump of the book after each processed message
> #    in /tmp/client_book_replay.json


Instructions on running tests:
> make run_tests

Instructions on installing GTest:
> sudo apt-get install libgtest-dev
> sudo apt-get install cmake
> sudo mkdir -p 
> cd /usr/src/gtest
> cd /usr/src/gtest
> sudo cmake CMakeLists.txt
> sudo make
> sudo cp *.a /usr/lib
> sudo mkdir /usr/local/lib/gtest
> sudo ln -s /usr/lib/libgtest.a /usr/local/lib/gtest/libgtest.a
> sudo ln -s /usr/lib/libgtest_main.a /usr/local/lib/gtest/libgtest_main.a





Efforts:


****
1 hour : setting up git, getting client/server code, reading it
The client server code was taken from "https://github.com/KMakowsky/Socket.cpp"
It has plenty of loopholes and error handling issues. 
For my pupose, it is used as an tool.

****
2 hours: reading about DBN, the format, and the different values of the order fields, and refreshing my memory about the rules of order book maintenance

**** 
1 hour: thinking about how to go about it, and what to focus on: focusing on the streaming performance, and performance and correctness of the order book handling

****
30 min: listable &  fatable classes

****
30 min: book level

****
30 min: Makefile & compile fixes

****
1 hour:  Makefile & compile fixes, order book

****
1 hour:  server_base

****
1 hour:  parial implementation of "server"

****
1 hour:  parial implementation of "server", build fixes

****
1 hour:  parial implementation of "server" & msg_queue

****
1 hour:  parial implementation of "client"


:::: start using VS-Code
:::: it helps tremendously
:::: started to cut the structure: no time to make a full & nice class structure: 
::::     ==> direct code in main()

****
1 hour: parial implementation of "client", dbn_container

****
30 min: rework the makefile, client subscription, client_app

****
30 min: rework the makefile, partial server server_app

****
    just realized a missing logic in the book processing for amending orders:
    if an order price is amended, it will change price level.
10 min: add logic of price change for orders

****
1 hour: testing client & server apps

****
1 hour: testing client & server apps

****
1.5 hours: testing client & server apps

****
4 hours: - debugging
         - directing copilot to create unit tests

****
2 hours: debugging, printing json

****
2 hour: writing instructions, make targets





