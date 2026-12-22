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
	int status = 0, builtin;

	(void)argc;
	while (read_input(&line, &size))
	{
		count++;
		args = split_line(line);
		if (args == NULL)
		{
			perror(argv[0]);
			status = 1;
			break;
		}

		builtin = handle_builtin(args);
		if (builtin != 0)
		{
			free(args);
			if (builtin == 1)
				break;
			continue;
		}

		if (args[0] != NULL)
			status = execute(args, line, argv[0], count);
		free(args);
	}

	free(line);
	return (status);
}
