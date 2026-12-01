#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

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

	char msg[] = "hello";
	write(fd,&msg,strlen(msg));

	char rbuff[64] = {};
	size_t n = read(fd,&rbuff,sizeof(rbuff));
	if (n<0) {
		printf("read error()");
	}

	printf("server says : %s\n",rbuff);
	close(fd);

	return 0;
}