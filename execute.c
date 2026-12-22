#include "shell.h"

/**
 * execute - runs a command in a child process
 * @args: program path followed by its arguments
 * @line: input line, freed by the child if execve fails
 * @name: name of the shell, used in error messages
 * @count: number of the current input line
 *
 * Return: exit status of the command
 */
int execute(char **args, char *line, char *name, unsigned int count)
{
	pid_t pid;
	int status;

	if (access(args[0], F_OK) == -1)
	{
		fprintf(stderr, "%s: %u: %s: not found\n", name, count, args[0]);
		return (127);
	}
	pid = fork();
	if (pid == -1)
	{
		perror(name);
		return (1);
	}
	if (pid == 0)
	{
		execve(args[0], args, environ);
		fprintf(stderr, "%s: %u: %s: Permission denied\n",
			name, count, args[0]);
		free(args);
		free(line);
		_exit(126);
	}
	if (waitpid(pid, &status, 0) == -1)
	{
		perror(name);
		return (1);
	}
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (128 + WTERMSIG(status));
}
