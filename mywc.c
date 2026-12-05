#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main (int argc, char *argv[]) {
	char buf[4096];
	ssize_t n;
	long bytes = 0;
	long lines = 0;
	long words = 0;
	int in_word = 0;
	int fd = 0;
	if (argc >= 2) {
    	fd = open(argv[1], O_RDONLY);
    	if (fd < 0) {
        	perror("open");
        	return 1;
    	}
	}
	while ( (n = read(fd, buf, sizeof(buf))) > 0) {
		bytes = bytes + n;
		for (ssize_t i = 0; i < n; i++) {
			if (buf[i] == '\n')
				lines = lines + 1;
			if ( buf[i] == ' ' || buf[i] == '\n' || buf[i] == '\t') {
				in_word = 0;
			} else if (in_word == 0 ) {
				in_word = 1;
				words = words + 1;
			}
		}
	}
	if (argc >= 2) 
		printf("%ld %ld %ld %s\n", lines, words, bytes, argv[1]);
	else
		printf("%ld %ld %ld\n", lines, words, bytes);
	close(fd);
	return 0;
}