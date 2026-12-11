#include <sys/types.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include "enseash.h"

int terminal_output(char *buffer, int prompt) {
    while (strlen(buffer) > 0) {
        int size = write(STDOUT_FILENO, buffer, strlen(buffer)<BUFFER_MAX_SIZE ? strlen(buffer) : BUFFER_MAX_SIZE);
        buffer = &buffer[size];
    }

    if (prompt) {
        write(STDOUT_FILENO, PROMPT, strlen(PROMPT));
    }

    return 0;
}

int main(int argc, char *argv[]) {
    terminal_output(WELCOME_MESSAGE, true);

    if (argc > 1) {
        terminal_output(ERROR_ARG_NOT_NULL, false);
        return 1;
    }

    terminal_output("\n \r", false);

    return 0;
}