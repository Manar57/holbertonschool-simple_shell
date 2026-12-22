#include "shell.h"

/**
 * execute - runs a command in a child process
 * @command: path of the program to run
 * @name: name of the shell, used in error messages
 * @count: number of the current input line
 *
 * Return: exit status of the command
 */
int execute(char *command, char *name, unsigned int count)
{
	char *args[2];
	pid_t pid;
	int status;

	if (access(command, F_OK) == -1)
	{
		fprintf(stderr, "%s: %u: %s: not found\n", name, count, command);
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
		args[0] = command;
		args[1] = NULL;
		execve(command, args, environ);
		fprintf(stderr, "%s: %u: %s: Permission denied\n",
			name, count, command);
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
