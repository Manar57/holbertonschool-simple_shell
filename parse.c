#include "shell.h"

/**
 * split_line - splits a line into words
 * @line: input line, modified by strtok
 *
 * Return: NULL terminated array of words, or NULL on failure
 */
char **split_line(char *line)
{
	char **args;
	char *word;
	size_t i = 0;

	args = malloc(sizeof(char *) * (strlen(line) / 2 + 2));
	if (args == NULL)
		return (NULL);
	word = strtok(line, " \t\n");
	while (word != NULL)
	{
		args[i] = word;
		i++;
		word = strtok(NULL, " \t\n");
	}
	args[i] = NULL;
	return (args);
}
