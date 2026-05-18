#include "bowser.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <linux/limits.h>
#include "history.h"
const char *bowser = "🐢 bowser$: ";

void stdin_loop(){

    history_init();

    while(1){
        char input[MAX_BUFFER_SIZE];

        char cwd[PATH_MAX];
        if (getcwd(cwd, sizeof cwd) == NULL) {
            perror("getcwd");
            strcpy(cwd, "?");
        }
        printf("%s%s ", cwd, bowser);
        fflush(stdout);
        if(fgets(input, sizeof(input), stdin)==NULL){
            if(feof(stdin)){
                printf("\n");
                break;
            }
            perror("There was an error copying to the buffer from stdin...");
            break;
        }
        invoke_process(input);
        save(input);

    }

}

void invoke_process(char *input){

    char* argv[64];
    tokenize(input, argv);

    if(strcmp(argv[0], "exit") == 0){
        exit(0);
    }
    if(strcmp(argv[0], "cd")==0){
        const char *target=argv[1];
        if(target == NULL){
            target = getenv("HOME");

        }
        if(target != NULL && chdir(target) != 0){
            perror("cd");
        }
        return;
    }

    if (argv[0] == NULL) return;
    if (strcmp(argv[0], "history")) output();

    pid_t pid = fork();
    int status;
    if(pid < 0){
        perror("Failed to fork process.. terminating this instance of bowser shell..");
    } else if(pid == 0){
        //Child
        execvp(argv[0], argv);
        perror("Error, could not invoke command, no such file exists...");
        _exit(127);
    } else{
        // parent
        waitpid(pid, &status, 0);
    }


}

void tokenize(char* line, char** argv){

    char*saveptr;
    char* token = strtok_r(line, " \t\n", &saveptr);
    int num=0;

    while(token!=NULL){
        
        argv[num]=token;
        token = strtok_r(NULL, " \t\n", &saveptr);
        num++;

    }
    argv[num]=NULL;

}