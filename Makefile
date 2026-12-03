run: server 
	@./bin/server
	@echo

server : server.cpp utils.cpp
	@gcc -o bin/server server.cpp utils.cpp 

client : client.cpp utils.cpp
	@gcc -o bin/client client.cpp utils.cpp
	@./bin/client