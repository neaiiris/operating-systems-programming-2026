#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    int counter = 0;
    int prevChar = 0;
    int currChar;
    size_t sizeInt;
    size_t sizeChar;
    FILE * fp;
    int x = 1;
    
    if (argc < 2) { // checks that there is file
        printf("my-zip: file1 [file2 ...]\n");
        return 1;
    }
    // whileloop all files given in cmd
    while (x < argc) {
        // open file in read binary (rb)
        fp = fopen(argv[x], "rb");
        // check if can open file, if can't exit and return 1.
        if (fp == NULL) {
            printf("my-zip: cannot open file\n"); // error message
            return 1;
        }
        // read file characters
        for (currChar = fgetc(fp); currChar != EOF; currChar = fgetc(fp)) {
            // storing the first char
            if (counter == 0) {
                prevChar = currChar;
                counter = 1;
            }
            else if (currChar == prevChar) {
                counter = counter + 1;
            } else {
                // write characters
                sizeInt = fwrite(&counter, sizeof(int), 1, stdout);
                sizeChar = fwrite(&prevChar, sizeof(char), 1, stdout);

                // checks if fswrite() was successful
                if (sizeInt != 1) {
                    fclose(fp);
                    return 1;
                }
                if (sizeChar != 1) {
                    fclose(fp);
                    return 1;
                }
                // count for new character
                if (currChar != prevChar) {
                    prevChar = currChar;
                    counter = 1;
                }
            }
        }
    fclose(fp); // close file
    x = x + 1;
    }
    if (counter > 0) { // write last character with fwrite()
        sizeInt = fwrite(&counter, sizeof(int), 1, stdout);
        sizeChar = fwrite(&prevChar, sizeof(char), 1, stdout);
    }
    return 0; // returns 0 -> successful
}