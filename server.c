#include <sys/socket.h>
#include <netinet/in.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>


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
		do_something(connfd);
		close(fd);
	}


	return 0;

}