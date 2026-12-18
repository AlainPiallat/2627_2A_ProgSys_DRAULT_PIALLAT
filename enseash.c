#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include "enseash.h"

int terminal_output(char *buffer) {
    // Write the content of the buffer to the terminal in chunks of BUFFER_MAX_SIZE
    while (strlen(buffer) > 0) {
        int size = write(STDOUT_FILENO, buffer, strlen(buffer)<BUFFER_MAX_SIZE ? strlen(buffer) : BUFFER_MAX_SIZE);
        buffer = &buffer[size];
    }

    return 0;
}

int terminal_prompt(char *arg) {
    write(STDOUT_FILENO, PROMPT_V2, strlen(PROMPT_V2));

    write(STDOUT_FILENO, arg, strlen(arg));

    write(STDOUT_FILENO, " %% ", strlen(" %% "));
    return 0;
}

int main(int argc, char *argv[]) {
    // Display the welcome message and prompt
    terminal_output(WELCOME_MESSAGE);
    terminal_prompt("");

    // Check if any arguments were passed to the shell return an error message if so
    if (argc > 1) {
        terminal_output(ERROR_ARG_NOT_NULL);
        return 1;
    }

    // main loop of the shell, waiting for user input and executing commands
    while (true) {

        // wait for user input
        char input_buffer[BUFFER_MAX_SIZE];
        ssize_t bytes_read = read(STDIN_FILENO, input_buffer, BUFFER_MAX_SIZE - 1);

        // error reading input
        if (bytes_read < 0) {
            terminal_output(ERROR_READ_INPUT);
            continue;
        }

        // null-terminate the buffer
        input_buffer[bytes_read] = '\0';
        
        // If the user types "exit" or Ctrl+D, break the loop and exit the shell
        if (strncmp(input_buffer, COMMAND_EXIT, strlen(COMMAND_EXIT)) == 0 || input_buffer[0] == COMMAND_EOF) {
            terminal_output(EXIT_MESSAGE);
            break;
        }

        int pid, status;
        pid = fork();
        if (pid == 0) {
            // check if no input was provided (just a newline), if so, display the date and time
            if (strncmp(input_buffer, COMMAND_NULL, strlen(COMMAND_NULL)) == 0) {
                // If the user types "null", display the date and time
                char output_buffer[BUFFER_MAX_SIZE];
                
                time_t now = time(NULL);
                struct tm *tm_info = localtime(&now);
                
                strftime(output_buffer, sizeof(output_buffer), "%a %b %d, %H:%M:%S CET %Y\n\r", tm_info);
                terminal_output(output_buffer);
                
                exit(EXIT_SUCCESS);
            }
            if (strncmp(input_buffer, COMMAND_SIGNAL, strlen(COMMAND_SIGNAL)) == 0) {
                // If the user types "signal", send a SIGUSR1 signal to a child process
                // This will trigger the signal handler defined in the main process without
                // terminating the shell (don't need to call exit() here)
                kill(getpid(), SIGUSR1);
            }
            
            // default case, just echo the input back to the user
            terminal_output(input_buffer);
            return EXIT_SUCCESS;
        } else {
            // Parent process
            waitpid(pid, &status, 0);
        }

        char prompt_info[64];
        if (pid > 0) {
            if (WIFEXITED(status)) {
                int exit_status = WEXITSTATUS(status);
                snprintf(prompt_info, sizeof(prompt_info), "[exit:%d]", exit_status);
                terminal_prompt(prompt_info);
            } else if (WIFSIGNALED(status)) {
                int signal_number = WTERMSIG(status);
                snprintf(prompt_info, sizeof(prompt_info), "[sign:%d]", signal_number);
                terminal_prompt(prompt_info);
            } else {
                terminal_prompt("");
            }
        }
    }

    return 0;
}