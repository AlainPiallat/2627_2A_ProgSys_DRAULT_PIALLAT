#include <sys/types.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <netinet/in.h>
#include <net/if.h>
#include <arpa/inet.h>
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

void argument_parsing(char *input_buffer, char **argc, int *argv) {
    *argv = 0;

    while (input_buffer != NULL && *argv < COMMAND_MAX_ARG) {
        char *arg = strsep(&input_buffer, " \n");
        if (arg == NULL) {
            break;
        }
        if (strlen(arg) == 0) {
            continue; // Skip empty arguments
        }
        argc[(*argv)++] = arg;
    }
}

int timeCalc(struct timespec start_time, double *elapsed_time) {
    struct timespec end;

    if(clock_gettime(CLOCK_MONOTONIC, &end) == -1) {
        perror("clock_gettime");
        return -1;
    }
    *elapsed_time = (end.tv_sec - start_time.tv_sec) + (end.tv_nsec - start_time.tv_nsec) / 1e9;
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

        //Set for time calculation
        struct timespec start_time;
        if(clock_gettime(CLOCK_MONOTONIC, &start_time) == -1) {
            perror("clock_gettime");
            return -1;
        };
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
            if (strncmp(input_buffer, COMMAND_WAIT, strlen(COMMAND_WAIT)) == 0) {
                // If the user types "wait", wait for a child process to finish
                char output_buffer[BUFFER_MAX_SIZE];
                snprintf(output_buffer, sizeof(output_buffer), "Wait 5 seconde \n");
                terminal_output(output_buffer);
                sleep(5);
                exit(EXIT_SUCCESS);
            }
            if (strncmp(input_buffer, COMMAND_HOSTNAME, strlen(COMMAND_HOSTNAME)) == 0) {
                // Detect argument for hostname command
                char* list_of_argument[COMMAND_MAX_ARG];
                int nb_arg=0;
                argument_parsing(&input_buffer[strlen(COMMAND_HOSTNAME)], list_of_argument, &nb_arg);
                int flags[2] = {0, 0}; // flags[0] for -h; flags[1] for -i
                for (int i = 0; i < nb_arg; i++) {
                    terminal_output(list_of_argument[i]);
                    if (strncmp(list_of_argument[i], "-h", strlen("-h")) == 0) {
                        flags[0] = 1;
                    } else if (strncmp(list_of_argument[i], "--help", strlen("--help")) == 0) {
                        flags[0] = 1;
                    } else if (strncmp(list_of_argument[i], "-i", strlen("-i")) == 0) {
                        flags[1] = 1;
                    } else {
                        char output_buffer[BUFFER_MAX_SIZE];
                        snprintf(output_buffer, sizeof(output_buffer), ERROR_UNKNOWN_ARGUMENT, list_of_argument[i]);
                        terminal_output(output_buffer);
                        exit(EXIT_FAILURE);
                    }
                }
                if (flags[0]) {
                    terminal_output(HELP_HOSTNAME);
                    exit(EXIT_SUCCESS);
                } 
                if (flags[1]) {
                    int fd = socket(AF_INET, SOCK_DGRAM, 0);
                    struct ifreq ifr;

                    ifr.ifr_addr.sa_family = AF_INET;
                    
                    snprintf(ifr.ifr_name, IFNAMSIZ, "wlo1");

                    ioctl(fd, SIOCGIFADDR, &ifr);

                    close(fd);
                    
                    /* and more importantly */
                    terminal_output(inet_ntoa(((struct sockaddr_in *)&ifr.ifr_addr)->sin_addr));
                    terminal_output("\n\r");
                    exit(EXIT_SUCCESS);
                }
                // If no arguments are provided, display the hostname of the machine
                char hostname[BUFFER_MAX_SIZE];
                gethostname(hostname, sizeof(hostname));
                terminal_output(hostname);
                terminal_output("\n\r");
                exit(EXIT_SUCCESS);
            }
            
            // default case, just echo the input back to the user
            terminal_output(input_buffer);
            return EXIT_SUCCESS;
        } else {
            // Parent process
            waitpid(pid, &status, 0);
        }
        
        // Calculate the elapsed time since the command was executed
        double elapsed_time;
        timeCalc(start_time, &elapsed_time);

        char prompt_info[64];
        if (pid > 0) {
            if (WIFEXITED(status)) {
                int exit_status = WEXITSTATUS(status);
                snprintf(prompt_info, sizeof(prompt_info), "[exit:%d|%1.fms]", exit_status,elapsed_time * 1000);
                terminal_prompt(prompt_info);
            } else if (WIFSIGNALED(status)) {
                int signal_number = WTERMSIG(status);
                snprintf(prompt_info, sizeof(prompt_info), "[sign:%d|%1.fms]", signal_number,elapsed_time * 1000);
                terminal_prompt(prompt_info);
            } else {
                terminal_prompt("");
            }
        }
    }

    return 0;
}