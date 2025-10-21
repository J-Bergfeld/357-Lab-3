#include <fcntl.h>     // open()
#include <unistd.h>    // read(), close()
#include <sys/types.h> // standard types
#include <sys/stat.h>  // open() flags

#ifndef BUFSIZE
#define BUFSIZE 4096
#endif

int main(int argc, char *argv[]) {
    if (argc != 2) return 1;                 // silent failure on bad usage (timing clean)

    int fd = open(argv[1], O_RDONLY);        // open file (Week 5 slides: open())
    if (fd < 0) return 1;

    char buffer[BUFSIZE];
    while (1) {
        ssize_t n = read(fd, buffer, BUFSIZE); // system-call read() (Week 5 slides)
        if (n < 0) { close(fd); return 1; }    // read error
        if (n == 0) break;                     // EOF reached
        // do nothing with data (no printing per lab)
        }
        
        close(fd);                                // close() from same slides
        return 0;
  }
