run: server 
	@./server
	@echo

server : server.c
	@gcc -o server server.c 

client : client.c
	@gcc -o client client.c
	@./client