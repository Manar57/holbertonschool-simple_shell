#include "shell.h"

/**
 * read_input - reads a line from standard input
 * @line: pointer to the input line
 * @size: pointer to the line buffer size
 *
 * Return: 1 on success, 0 on EOF
 */
int read_input(char **line, size_t *size)
{
	if (isatty(STDIN_FILENO))
		write(STDOUT_FILENO, "($) ", 4);

	if (getline(line, size, stdin) == -1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "\n", 1);
		return (0);
	}

	return (1);
}
