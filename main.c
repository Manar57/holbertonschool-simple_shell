#include "shell.h"

/**
 * main - entry point of the simple shell
 * @argc: number of arguments
 * @argv: array of arguments
 *
 * Return: exit status of the last command
 */
int main(int argc, char **argv)
{
	char *line = NULL, *command;
	size_t size = 0;
	unsigned int count = 0;
	int status = 0;

	(void)argc;
	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "($) ", 4);
		if (getline(&line, &size, stdin) == -1)
			break;
		count++;
		command = strtok(line, " \t\n");
		if (command != NULL)
			status = execute(command, argv[0], count);
	}
	if (isatty(STDIN_FILENO))
		write(STDOUT_FILENO, "\n", 1);
	free(line);
	return (status);
}
