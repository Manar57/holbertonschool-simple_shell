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
	char *line = NULL, **args;
	size_t size = 0;
	unsigned int count = 0;
	int status = 0;

	(void)argc;
	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "($) ", 4);
		if (getline(&line, &size, stdin) == -1)
		{
			if (isatty(STDIN_FILENO))
				write(STDOUT_FILENO, "\n", 1);
			break;
		}
		count++;
		args = split_line(line);
		if (args == NULL)
		{
			perror(argv[0]);
			status = 1;
			break;
		}
		if (args[0] != NULL && strcmp(args[0], "exit") == 0)
		{
			free(args);
			break;
		}
		if (args[0] != NULL)
			status = execute(args, line, argv[0], count);
		free(args);
	}
	free(line);
	return (status);
}
