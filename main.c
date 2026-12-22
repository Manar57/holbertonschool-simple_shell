#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/**
 * main - entry point of the simple shell
 *
 * Return: Always 0
 */
int main(void)
{
	char *line = NULL;
	size_t size = 0;
	ssize_t len;

	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "($) ", 4);
		len = getline(&line, &size, stdin);
		if (len == -1)
			break;
		printf("%s", line);
	}
	if (isatty(STDIN_FILENO))
		write(STDOUT_FILENO, "\n", 1);
	free(line);
	return (0);
}
