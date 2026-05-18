#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "history.h"

char *history[MAX_SIZE];
char output_file[PATH_MAX];
int position = 0;

void history_init(){

    char *path=getenv("HOME");
    char *bowser_path="/.bowser/history";
    strcat(path, bowser_path);
    strcpy(output_file, path);

}

void save(char* cmd){

    if (position==MAX_SIZE){
        handle_overflow();
        position=0;
        return;
    }

    history[position]=cmd;
    position++;

    FILE* fp = fopen(output_file, "a");
    if(!fp){
        perror("fopen");
        return;
    }
    fprintf(fp, "%s\n", cmd);
    fflush(fp);
    fclose(fp);
    free(cmd);

}

void handle_overflow(){

    FILE *output = fopen(output_file, "a");
    if(output == NULL){
        perror("fopen");
        return;
    }
    fprintf(output, "%s\n", history[position]);
    fflush(output);
    fclose(output);


}

void output(){

    int i = 0;
    while(1){

        if(i==MAX_SIZE){
            break;
        } else if(history[i] == NULL || strcmp(history[i], '\0')) break;
        printf("%s", history[i]);
        i++;

    }

}

char **get_file_history(){

    FILE *file=fopen(output_file, "r");

    //figure out how to get last 256 lines...

    //const char *file_history_content[malloc(sizeof(???))];


}