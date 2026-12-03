#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include "utils.h"
#include <errno.h>


int query(int connfd,const char *text) {

	// send a msg to server
	uint32_t len = (uint32_t)strlen(text);
	if (len > k_max_msg) {
		printf("msg too long");
		return -1;
	}

	char wbuff[4+len];
	memcpy(wbuff,&len,4);
	memcpy(&wbuff[4],text,len);
	uint32_t err = write_all(connfd,wbuff,4+len);
	if (err) {
		return err;
	}

	// read server reply

	// read header

	char rbuff[4+k_max_msg+1];

	errno = 0;
	err = read_full(connfd,rbuff,4);
	if (err) {
		if (errno == 0) {
			printf("EOF");
		} else {
			printf("read error()");
		}
		return err;
	}

	memcpy(&len,rbuff,4);
	if (len > k_max_msg) {
		printf("msg too long");
		return -1;
	}

	// read body

	err = read_full(connfd,&rbuff[4],len);
	if (err) {
		return err;
	}

	rbuff[4+len] = '\0';
	printf("server says : %s\n",&rbuff[4]);
	return 0;
}

int main() {
	int fd = socket(AF_INET,SOCK_STREAM,0);
	if (fd < 0) {
		return -1;
	}

	struct sockaddr_in client_addr = {};
	client_addr.sin_family = AF_INET;
	client_addr.sin_port = htons(1234);
	client_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

	int rv = connect(fd,(const struct sockaddr *)&client_addr,sizeof(client_addr));
	if (rv) {
		close(fd);
		exit(1);
	}

	uint32_t err = query(fd,"hello1");
	if (err) {
		goto L_DONE;
	}

	err = query(fd,"hello2");
		if (err) {
			goto L_DONE;
		}
	
	err = query(fd,"hello3");
	if (err) {
		goto L_DONE;
	}

L_DONE:
	close(fd);
	return 0;
}