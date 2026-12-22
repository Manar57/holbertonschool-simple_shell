#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

extern char **environ;

char **split_line(char *line);
int execute(char **args, char *line, char *name, unsigned int count);

#endif /* SHELL_H */
