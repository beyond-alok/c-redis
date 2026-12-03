#include <stddef.h>

const size_t k_max_msg = 4096;
int read_full(int fd,char *buff,size_t n);
int write_all(int fd, const char *buff, size_t n);