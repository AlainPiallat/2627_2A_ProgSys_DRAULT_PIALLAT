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

    // main loop of the shell, waiting for user input and executing commands
    while (true) {
        // wait for user input
        char input_buffer[BUFFER_MAX_SIZE];
        ssize_t bytes_read = read(STDIN_FILENO, input_buffer, BUFFER_MAX_SIZE - 1);

        // error reading input
        if (bytes_read < 0) {
            terminal_output(ERROR_READ_INPUT, false);
            continue;
        }

        // null-terminate the buffer
        input_buffer[bytes_read] = '\0';
        
        // check if no input was provided (just a newline), if so, display the date and time
        if (strncmp(input_buffer, COMMAND_NULL, strlen(COMMAND_NULL)) == 0) {
            // If the user types "null", display the date and time
            char output_buffer[BUFFER_MAX_SIZE];
            
            time_t now = time(NULL);
            struct tm *tm_info = localtime(&now);
            
            strftime(output_buffer, sizeof(output_buffer), "%a %b %d, %H:%M:%S CET %Y\n\r", tm_info);
            terminal_output(output_buffer, true);
            
            continue;
        }
        if (strncmp(input_buffer, COMMAND_EXIT, strlen(COMMAND_EXIT)) == 0 || input_buffer[0] == COMMAND_EOF) {
            // If the user types "exit" or Ctrl+D, break the loop and exit the shell
            terminal_output(EXIT_MESSAGE, false);
            break;
        }
        
        // default case, just echo the input back to the user
        terminal_output(input_buffer, true);
    }

    return 0;
}