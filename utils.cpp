#include "utils.h"
#include <assert.h>
#include <unistd.h>


int read_full(int fd,char *buff,size_t n) {
	if (n > 0) {
		size_t rv = read(fd,buff,n);
		if (rv <= 0) {
			return -1;
		} 
		assert((size_t)rv <= n);
		n -= (size_t)rv;
		buff += rv;
	}
	return 0;
}

int write_all(int fd, const char *buff,size_t n) {
	while (n >0) {
		size_t rv = write(fd,buff,n);
		if (rv<= 0) {
			return -1;
		}
		assert((size_t)rv <= n);
		n -= (size_t)rv;
		buff += rv;
	}
	return 0;
}
