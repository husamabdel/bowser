#pragma once

#define MAX_SIZE 256
#define PATH_MAX 128

extern char *history[];
extern char output_file[];
extern int position;

void history_init(void);

void save(char* cmd);

void handle_overflow(void);

void output(void);

char **get_file_history(void);