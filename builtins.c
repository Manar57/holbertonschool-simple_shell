#include "shell.h"

/**
 * handle_builtin - handles built-in commands
 * @args: array of command arguments
 *
 * Return: 1 if exit, 2 if env, 0 otherwise
 */
int handle_builtin(char **args)
{
	if (args[0] == NULL)
		return (0);

	if (strcmp(args[0], "exit") == 0)
		return (1);

	if (strcmp(args[0], "env") == 0)
	{
		print_env();
		return (2);
	}

	return (0);
}
