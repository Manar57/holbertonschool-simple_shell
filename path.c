#include "shell.h"

/**
 * get_path - gets the value of PATH from the environment
 *
 * Return: pointer to the value, or NULL if PATH is not set
 */
char *get_path(void)
{
	int i;

	for (i = 0; environ[i] != NULL; i++)
	{
		if (strncmp(environ[i], "PATH=", 5) == 0)
			return (environ[i] + 5);
	}
	return (NULL);
}

/**
 * join_path - builds "directory/command"
 * @dir: start of the directory name
 * @len: length of the directory name
 * @command: command name
 *
 * Return: new string, or NULL on failure
 */
char *join_path(char *dir, size_t len, char *command)
{
	char *full;

	if (len == 0)
	{
		dir = ".";
		len = 1;
	}
	full = malloc(len + strlen(command) + 2);
	if (full == NULL)
		return (NULL);
	memcpy(full, dir, len);
	full[len] = '/';
	strcpy(full + len + 1, command);
	return (full);
}

/**
 * find_command - finds the file to execute for a command
 * @command: command typed by the user
 *
 * Return: new string holding the file path, or NULL if not found
 */
char *find_command(char *command)
{
	char *dir, *full, *fallback = NULL;
	struct stat info;
	size_t len;

	if (strchr(command, '/') != NULL)
		return (access(command, F_OK) == 0 ? strdup(command) : NULL);
	dir = get_path();
	while (dir != NULL)
	{
		len = strcspn(dir, ":");
		full = join_path(dir, len, command);
		if (full != NULL && stat(full, &info) == 0 && S_ISREG(info.st_mode))
		{
			if (access(full, X_OK) == 0)
			{
				free(fallback);
				return (full);
			}
			if (fallback == NULL)
			{
				fallback = full;
				full = NULL;
			}
		}
		free(full);
		dir = dir[len] == ':' ? dir + len + 1 : NULL;
	}
	return (fallback);
}
