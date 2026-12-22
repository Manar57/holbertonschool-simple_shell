# Simple Shell

A simple UNIX command interpreter written in C (Holberton School).

## Compilation

    gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh

## Usage

    ./hsh
    echo "/bin/ls" | ./hsh

## Files

| File | Description |
| --- | --- |
| README.md | Project overview |
| man_1_simple_shell | Manual page |
| AUTHORS | Contributors |
| main.c | Shell entry point and main loop |
| shell.h | Header file |
| execute.c | Runs commands using fork and execve |
| parse.c | Splits the input line into arguments |
| path.c | Finds commands using PATH |
| env.c | Prints the current environment variables |
| builtins.c | Handles built-in commands such as env and exit |
| input.c | Reads user input and displays the shell prompt |