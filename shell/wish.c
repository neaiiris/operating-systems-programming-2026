#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

char* path[64];

void errorMessage() {
    char error_message[30] = "An error has occurred\n";
    write(STDERR_FILENO, error_message, strlen(error_message));
}

void modifyRedirection(char **line, size_t *l) {
     char *charc = malloc(strlen(*line) *3+1);
    //char charc[5000];
    int x = 0;
    int y = 0;

    if (charc == NULL) {
        errorMessage();
        return;
    }
    // adds ' ' to redirection and parallel cmd
    while ((*line)[y] != '\0') {
        if ((*line)[y] == '&') {
            charc[x] = ' ';
            x = x + 1;
            charc[x] = '&';
            x = x + 1;
            charc[x] = ' ';
            x = x + 1;
        } else if ((*line)[y] == '>') {
            charc[x] = ' ';
            x = x + 1;
            charc[x] = '>';
            x = x + 1;
            charc[x] = ' ';
            x = x + 1;
        } else {
            charc[x] = (*line)[y];
            x = x + 1;
        }   
        y = y + 1;
    }
    charc[x] = '\0';
    free(*line);
    *line = charc;
    
    *l = strlen(*line) +1;
}

int main(int argc, char *argv[]) {
    char *line = NULL;
    size_t l = 0;
    //char *arg[64];
    char *cmd[64][64];
    FILE *file = stdin;
    path[0] = strdup("/bin"); // init path
    path[1] = NULL;

    if (argc > 2) { // check that there is atleast one argument
        errorMessage();
        exit(1); // exit and returns value 1
    }
    // batch
    if (argc == 2) { // open file
        file = fopen(argv[1], "r");
        if (file == NULL) {
            errorMessage();
            exit(1); // exit and return 1
        }
    }

    while (1) {
        char *var;
        char *file2[64] = {NULL};
        int argumentCounter = 0; // arguments count
        int cmdCounter = 0; // commands count
        int r[64] = {0}; // redirection count

        // interactive mode
        if (argc == 1) {
            printf("wish> ");
        }
        if (getline(&line, &l, file) == -1) { // Read input
            break;
        }
        modifyRedirection(&line, &l);
    
    // cmd tokens (>, &) and argument handle
    char *token = strtok_r(line, " \t\n", &var); // separate tokens with strtok_r()
    while (token != NULL) {
        if (strcmp(token, "&") == 0) { // parallel command
            if (argumentCounter == 0) {
                r[cmdCounter] = -1;
                errorMessage();
                break;
            }
            if (cmdCounter >= 63) {
                r[cmdCounter] = -1;
                errorMessage();
                break;
            }
            cmd[cmdCounter][argumentCounter] = NULL;
            cmdCounter = cmdCounter + 1;
            argumentCounter = 0;
        }
        else if (strcmp(token, ">") == 0) { // redirection command
            if (r[cmdCounter] == 1) {
                r[cmdCounter] = -1;
                errorMessage();
                break;
            }
            r[cmdCounter] = 1;

        } else if (r[cmdCounter] == 1) {
            if (file2[cmdCounter] != NULL) {
                r[cmdCounter] = -1;
                errorMessage();
                break;
            }
            file2[cmdCounter] = token;
        } else {
            if (argumentCounter >= 63) {
                r[cmdCounter] = -1;
                errorMessage();
                break;
            }
            cmd[cmdCounter][argumentCounter] = token;
            argumentCounter = argumentCounter + 1;
        }
        //token = strtok(NULL, " \t\n");
        token = strtok_r(NULL, " \t\n", &var);
    }
    if (r[cmdCounter] == -1) {
        continue;
    }
    // check if input or cmd empty
    if (argumentCounter == 0) {
        if (cmdCounter > 0) {
            errorMessage();
            continue;
        }
    }
    if (cmdCounter == 0 && argumentCounter == 0) {
        if (r[cmdCounter] == 1) {
            errorMessage();
        }
        continue;
    }
    if (argumentCounter > 0) {
        cmd[cmdCounter][argumentCounter] = NULL;
        cmdCounter++;
    }
    // check after redirection errors
    int err = 0;
    int x = 0;
    while (x < cmdCounter) {
        if (r[x] == 1) {
            if (file2[x] == NULL) {
                err = 1;
            }
        }
        x = x + 1;
    }
    if (err == 1) {
        errorMessage();
        continue;
    }
    if (cmd[0][0] == NULL) { // ignores empty input
        continue;
    }

    pid_t list[64]; // storage for id child process
    int idCounter = 0; // id count
    
    for (int counter = 0; counter < cmdCounter; counter++) { // process arguments
        int intVar = 0;
        char **arg = cmd[counter];
        while (arg[intVar] != NULL) {
            intVar = intVar + 1;
        }
        if (arg[0] == NULL) { // check for empty command
            errorMessage();
            continue;
        }
        
        if (strcmp(arg[0], "exit") == 0) { // exit command
            if (intVar != 1) {
                errorMessage();
            } else {
                free(line);
                if (file != stdin) {
                fclose(file); // close file
            }     
            for (int i = 0; path[i] != NULL; i++) {
                free(path[i]);
            }
            exit(0);
            }

        } else if (strcmp(arg[0], "path") == 0) { // path command
            if (intVar > 64) {
                errorMessage();
                continue;
            }
            // change path
            for (int i = 0; path[i] != NULL; i++) {
                free(path[i]);
                path[i] = NULL;
            }
            for (int i = 1; i < intVar; i++) {
                path[i - 1] = strdup(arg[i]);
            }
            if (intVar > 1) {
                path[intVar -1] = NULL;
            } else {
                path[0] = NULL;
            }

        } else if (strcmp(arg[0], "cd") == 0) { // cd command
            // checks arg and changed dir
            if (intVar != 2) {
                errorMessage();
            } else if (chdir(arg[1]) != 0) {
                errorMessage();
            }
        } else {
            int exe = 0;

        for (int x = 0; path[x] != NULL; x++) {
            char cPath[1000];
            snprintf(cPath, sizeof(cPath), "%s/%s", path[x], arg[0]);
            
            if (access(cPath, X_OK) == 0) {
                pid_t id = fork(); // create new child process
                if (id == -1) {
                    errorMessage();
                } else if (id == 0) {
                    if (r[counter] == 1) {
                        int y = creat(file2[counter], 0666);
                        if (y < 0) {
                            errorMessage();
                            exit(1);
                        }
                        if (dup2(y, STDOUT_FILENO) == -1) { // standard output redir
                            errorMessage();
                            close(y);
                            exit(1); // exit and return 1
                        }
                        if (dup2(y, STDERR_FILENO) == -1) { // standard input redir
                            errorMessage();
                            close(y);
                            exit(1); // exit and return 1
                        }
                        close(y);
                    }
                    execv(cPath, arg); // child process
                    errorMessage();
                    exit(1); // exit and return 1
                } else { // parent
                    if (idCounter < 64) {
                        list[idCounter] = id;
                        idCounter = idCounter + 1;
                    }
                }
                exe = 1;
                break;
            }
        }
        if (exe == 0) { // command not found -> error message
            errorMessage();
        }
    }
}
    for (int x = 0; x < idCounter; x++) {
        if (waitpid(list[x], NULL, 0) == -1) { // wait for child process waitpid()
            errorMessage();
        }
    }
}   
    free(line); // free memory
    // close file
    if (file != stdin) {
        fclose(file);
    }
    return 0; // returns 0 -> successful
}