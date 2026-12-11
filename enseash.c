#include <sys/types.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include "enseash.h"

int terminal_output(char *buffer, int prompt) {
    // Write the content of the buffer to the terminal in chunks of BUFFER_MAX_SIZE
    while (strlen(buffer) > 0) {
        int size = write(STDOUT_FILENO, buffer, strlen(buffer)<BUFFER_MAX_SIZE ? strlen(buffer) : BUFFER_MAX_SIZE);
        buffer = &buffer[size];
    }

    // If the prompt flag is set, write the prompt to the terminal
    if (prompt) {
        write(STDOUT_FILENO, PROMPT, strlen(PROMPT));
    }

    return 0;
}

int main(int argc, char *argv[]) {
    // Display the welcome message and prompt
    terminal_output(WELCOME_MESSAGE, true);

    // Check if any arguments were passed to the shell return an error message if so
    if (argc > 1) {
        terminal_output(ERROR_ARG_NOT_NULL, false);
        return 1;
    }

    // Display a newline and carriage return before exiting
    terminal_output("\n \r", false);

    return 0;
}