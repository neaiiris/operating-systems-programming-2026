#include <stdio.h>
#include <stdlib.h>

int main (int argc, char *argv[]) {
    int counter = 1;
    char buffer[1000]; // storage
    // whileloop and read file
    while (counter < argc) {
        FILE *file_cat = fopen(argv[counter], "r");
        if (file_cat == NULL) { // if can't open file it prints error and exit
            printf("my-cat: cannot open file\n");
            exit(1); // exit and returns 1
        } else {
            // read the file lines
            while (fgets(buffer, sizeof(buffer), file_cat) != NULL) {
                printf("%s", buffer); // prints the file lines
            }
            fclose(file_cat); // close file
            counter = counter + 1;
        }
    }
    return 0; // returns 0 -> successful execution
}