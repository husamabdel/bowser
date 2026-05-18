#pragma once

#define MAX_BUFFER_SIZE 1024

extern const char *bowser;

void stdin_loop(void);

void invoke_process(char* input);

void tokenize(char* line, char** argv);