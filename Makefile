run: server 
	@./server
	@echo

server : server.cpp
	@gcc -o server server.cpp 

client : client.cpp
	@gcc -o client client.cpp
	@./client