#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    int counter;
    char charc;
    int x = 0;
    size_t size;
    
    if (argc < 2) { // check that there is file
        printf("my-unzip: file1 [file2 ...]\n"); // error message
        return 1; // exit and return 1
    }
    // forloop all files that are given in cmd
    for (int i = 1; i < argc; i++) {
        FILE *fp = fopen(argv[i], "rb"); // open file with read binary
        // check that the file opens
        if (fp == NULL) {
            printf("my-unzip: cannot open file\n"); // error message
            return 1; // if file can't open exit and return 1
        }
        // read and print characters
         while (1) {
            size = fread(&counter, sizeof(int), 1, fp); // read
            // if can't read -> break
            if (size != 1) {
                break;
            }
            size = fread(&charc, sizeof(char), 1, fp); // read
            if (size != 1) {
                fclose(fp); // close file
                return 1;
            }
            x = 0;
            while (x < counter) {
                // print characters
                printf("%c", charc);
                x = x + 1;
            }
         }
        fclose(fp); // close file
    }
    return 0; // returns 0 -> successful
}