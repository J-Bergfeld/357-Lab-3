#include <stdio.h>
#include <stdlib.h>

#ifndef BUFSIZE
#define BUFSIZE 4096
#endif

int main(int argc, char *argv[]) {
    if (argc != 2) return 1;
    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) return 1;

    unsigned char buf[BUFSIZE];
    while (1) {
        size_t n = fread(buf, 1, BUFSIZE, fp);
        if (n < BUFSIZE) {
            if (feof(fp)) break;
            if (ferror(fp)) { fclose(fp); return 1; }
        }
    }
    fclose(fp);
    return 0;
}

