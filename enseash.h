#ifndef ENSEASH_H
#define ENSEASH_H

#define BUFFER_MAX_SIZE 4096
#define PROMPT "enseash %% "

/* Common message for the ENSEASH shell */
#define WELCOME_MESSAGE "Bienvenue dans le Shell ENSEA.\n \rPour quitter, tapez 'exit'.\n \r"
#define ERROR_ARG_NOT_NULL "Erreur : le shell ENSEA ne prend pas d'arguments.\n \r"
#define ERROR_READ_INPUT "Erreur lors de la lecture de l'entrée.\n \r"
#define EXIT_MESSAGE "Bye bye...\n \r"

/* Commands for the ENSEASH shell */
#define COMMAND_NULL "\n"
#define COMMAND_EXIT "exit\n"
#define COMMAND_EOF '\0'

/**
 * @brief Writes the content of a buffer to the terminal.
 *
 * This function takes a character buffer as input and writes its content
 * to the standard output (terminal) using the write system call. It returns
 * the number of bytes written or -1 in case of an error.
 *
 * @param buffer A pointer to the character buffer to be written to the terminal.
 * @param prompt A boolean, 0 if the prompt is needed anything else if not.
 * @return The number of bytes written, or -1 if an error occurred.
 */
int terminal_output(char *buffer, int prompt);

#endif