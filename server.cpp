#include <sys/socket.h>
#include <netinet/in.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"


int do_something(int connfd) {
	char rbuff[60] = {};
	size_t n = read(connfd,&rbuff,sizeof(rbuff));
	if (n<0) {
		printf("read error");
		return -1;
	}
	printf("client says : %s\n",rbuff);

	char wbuff[] = "world";
	write(connfd,&wbuff,strlen(wbuff));

	return 0;
}

int one_request(int connfd){

	//read 4 byte header
	char rbuff[4+k_max_msg+1] = {};

	int32_t err = read_full(connfd,rbuff,4);
	if (err) {
		if (err ==0) {
			printf("EOF");
		}else {
			printf("read error()");
		}
		return err;
	}

	uint32_t len = 0;
	memcpy(&len,rbuff,4);
	if (len > k_max_msg) {
		printf("msg too long");
		return -1;
	}

	// read msg body
	err = read_full(connfd,&rbuff[4],len);
	if (err) {
		printf("read error()");
		return err;
	}

	rbuff[4 + len] = '\0';
	printf("client says : %s\n",&rbuff[4]);


	// reply
	const char reply[] = "world";
	char wbuff[4 + sizeof(reply)];
	len = (uint32_t)strlen(reply);
	memcpy(wbuff,&len,4);
	memcpy(&wbuff[4],reply,len);
	return write_all(connfd,wbuff,4+len);
}

int main() {
	// create socket
	int fd = socket(AF_INET,SOCK_STREAM, 0);

	// configure socket
	int val = 1;
	setsockopt(fd,SOL_SOCKET,SO_REUSEADDR,&val,sizeof(val));

	// configure socket addr
	struct sockaddr_in addr = {};
	addr.sin_family = AF_INET;
	addr.sin_port = htons(1234);
	addr.sin_addr.s_addr = htonl(0);

	// bind
	int rv = bind(fd,(const struct sockaddr *)&addr,sizeof(addr));
	if (rv) {
		close(fd);
		exit(1);
	}

	// listen
	rv = listen(fd,SOMAXCONN);
	if (rv) {
		close(fd);
		exit(1);
	}


	while(true) {
		// accept
		struct sockaddr_in client_addr = {};
		socklen_t sock_len = sizeof(client_addr);
		int connfd = accept(fd,(struct sockaddr *)&client_addr,&sock_len);
		if (connfd < 0) {
			continue;
		}
		while(true){
			uint32_t err = one_request(connfd);
			if (err){
				break;
			}
		}
		close(fd);
	}


	return 0;

}