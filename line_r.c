#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Prints the last two lines of a file using getline.
int main(int argc, char *argv[]) {
	if (argc != 2) {
		printf("usage: %s <file>\n", argv[0]);
                return 1;
        }

        FILE *fp = fopen(argv[1], "r");
        if (fp == NULL) {
           printf("Could not open file for reading\n");
           return 1;
        }
        char *line1 = NULL;   // second-to-last line
        char *line2 = NULL;   // last line
        char *cur   = NULL;   // temp buffer for the newly read line
	size_t cap  = 0;      // capacity for 'cur' (managed by getline)
        ssize_t len;


	while ((len = getline(&cur, &cap, fp)) != -1) {
        	free(line1);          // drop the old second-to-last
        	line1 = line2;        // last -> second-to-last
        	line2 = cur;          // new line -> last
        	cur = NULL;           // hand ownership to line2; force fresh alloc next time
        	cap = 0;
         }  

        fclose(fp);

        if (line1 != NULL) {
           printf("%s", line1);
        }
        if (line2 != NULL) {
           printf("%s", line2);
        }

	free(line1);
	free(line2);
	free(cur);
	return 0;
   }
