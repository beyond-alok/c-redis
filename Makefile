run: server 
	@./bin/server
	@echo

server : server.cpp
	@gcc -o bin/server server.cpp 

client : client.cpp
	@gcc -o bin/client client.cpp
	@./bin/client