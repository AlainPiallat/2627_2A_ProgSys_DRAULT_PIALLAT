#ifndef ENSEASH_H
#define ENSEASH_H

#define BUFFER_MAX_SIZE 4096
#define PROMPT "enseash %% "
#define PROMPT_V2 "enseash"
#define COMMAND_MAX_ARG 10

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

/* Common message for the ENSEASH shell */
#define WELCOME_MESSAGE "Bienvenue dans le Shell ENSEA.\n \rPour quitter, tapez 'exit'.\n \r"
#define ERROR_ARG_NOT_NULL "Erreur : le shell ENSEA ne prend pas d'arguments.\n \r"
#define ERROR_READ_INPUT "Erreur lors de la lecture de l'entrée.\n \r"
#define EXIT_MESSAGE "Bye bye...\n \r"
#define ERROR_UNKNOWN_ARGUMENT "Unknown argument: %s\n \rUse -h or --help for more information.\n \r"

/* Commands for the ENSEASH shell */
#define COMMAND_NULL "\n"
#define COMMAND_EXIT "exit"
#define COMMAND_EOF '\0'
#define COMMAND_SIGNAL "signal"
#define COMMAND_WAIT "wait"
#define COMMAND_HOSTNAME "hostname"

/* Help messages for ENSEASH shell commands */
#define HELP_HOSTNAME "hostname [-h | --help] [-i]\n \rDisplay the hostname of the machine.\n \rOptions:\n \r  -h, --help\tShow this help message and exit.\n \r  -i\t\tDisplay the IP address of the machine.\n \r"

/**
 * @brief Writes the content of a buffer to the terminal.
 *
 * This function takes a character buffer as input and writes its content
 * to the standard output (terminal) using the write system call. It returns
 * the number of bytes written or -1 in case of an error.
 *
 * @param buffer A pointer to the character buffer to be written to the terminal.
 * @return The number of bytes written, or -1 if an error occurred.
 */
int terminal_output(char *buffer);

/**
 * @brief Writes the prompt to the terminal.
 *
 * This function writes the prompt to the standard output (terminal) using the write system call.
 *
 * @param arg The argument to be included in the prompt.
 * @return The number of bytes written, or -1 if an error occurred.
 */
int terminal_prompt(char *arg);

#endif