#include "shell.h"

/**
 * execute - runs a command in a child process
 * @args: command followed by its arguments
 * @line: input line, freed by the child if execve fails
 * @name: name of the shell, used in error messages
 * @count: number of the current input line
 *
 * Return: exit status of the command
 */
int execute(char **args, char *line, char *name, unsigned int count)
{
	char *path;
	pid_t pid;
	int status;

	path = find_command(args[0]);
	if (path == NULL)
	{
		fprintf(stderr, "%s: %u: %s: not found\n", name, count, args[0]);
		return (127);
	}
	pid = fork();
	if (pid == -1)
	{
		perror(name);
		free(path);
		return (1);
	}
	if (pid == 0)
	{
		execve(path, args, environ);
		fprintf(stderr, "%s: %u: %s: Permission denied\n",
			name, count, args[0]);
		free(path);
		free(args);
		free(line);
		_exit(126);
	}
	free(path);
	if (waitpid(pid, &status, 0) == -1)
	{
		perror(name);
		return (1);
	}
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (128 + WTERMSIG(status));
}
