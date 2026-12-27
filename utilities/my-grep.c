#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    // initialize variables
    char *line = NULL;
    char *st = argv[1]; // storing the searchterm
    size_t len = 0;

    if (argc < 2) { // check if there is search term
        printf("my-grep: searchterm [file ...]\n");
        return 1; // if not search term exit and return 1
    }
    // if there is no file, then read input
    if (argc == 2) {
        while (getline(&line, &len, stdin) != -1) {
            if (strstr(line, st) != NULL) {
                printf("%s", line); // print file lines
            }
        }
    } else {
        // forloop all files that are given cmd
        for (int i = 2; i < argc; i++) {
            FILE *fp = fopen(argv[i], "r");
            // if file cant open return 1 and exit
            if (fp == NULL) {
                printf("my-grep: cannot open file\n"); // error message
                free(line); // free memory
                return 1;
            }
            // read file line by line
            while (getline(&line, &len, fp) != -1) {
                 if (strstr(line, st) != NULL) {
                    printf("%s", line); // print file lines if not null
                 }
            }
            fclose(fp); // close file
        }
    }
    free(line); // free memory
    return 0; // returns 0 -> succesfull execution
}