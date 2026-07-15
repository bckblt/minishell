# minishell

A simplified UNIX shell written in C — handles command execution, pipes, redirections, environment variables, and built-in commands.

## About

`minishell` is a 42 School project that recreates a subset of bash's behavior from scratch. It reads user input in a loop, tokenizes and parses it, handles quoting and `$` (environment variable) expansion, sets up pipes and redirections, and executes commands as child processes — all while managing signals and memory correctly.

The project reuses a previously built 42 library — `libft` — included as a subdirectory, and is organized into clear stages of the shell pipeline: tokenizing, parsing, expansion, execution, and cleanup.

## Project structure

| Path | Description |
|---|---|
| `minishell.c` / `minishell.h` | Entry point, main loop, and shared struct/type definitions |
| `Tokenize/` | Lexer — splits raw input into tokens |
| `parser/` | Parser — builds the command structure (commands, pipes, redirections) from tokens |
| `Dolar_expand/` | Handles `$VAR` and `$?` environment variable expansion |
| `quote_chk.c` | Quote handling and validation (single/double quotes) |
| `syntax_chk.c` | Syntax error checking (e.g. misplaced pipes/redirections) |
| `redirection.c` | Handles `<`, `>`, `>>`, and `<<` redirections |
| `heredoc/` | Heredoc (`<<`) implementation |
| `executer/` | Command execution — forking processes, handling pipes, and running external commands |
| `builtins/` | Built-in commands (e.g. `cd`, `echo`, `pwd`, `export`, `unset`, `env`, `exit`) |
| `free/` | Memory cleanup / deallocation utilities |
| `utils.c` | General utility functions |
| `libft/` | Custom C standard library |
| `Makefile` | Build rules for the project |

## Compilation

```bash
make        # builds the minishell executable
make clean  # removes object files
make fclean # removes object files and the executable
make re     # rebuilds everything from scratch
```

## Usage

```bash
./minishell
```

This launches an interactive shell prompt. Example commands:

```bash
minishell$ echo "Hello world" | grep Hello
minishell$ export MY_VAR=42 && echo $MY_VAR
minishell$ ls -la > output.txt
minishell$ cat << EOF
> some heredoc input
> EOF
minishell$ exit
```

## Features

- Command execution with `PATH` resolution
- Pipes (`|`) between multiple commands
- Redirections: `<`, `>`, `>>`, `<<` (heredoc)
- Environment variable expansion (`$VAR`, `$?`)
- Single and double quote handling
- Built-in commands: `cd`, `echo`, `pwd`, `export`, `unset`, `env`, `exit`
- Signal handling (`Ctrl-C`, `Ctrl-D`, `Ctrl-\`) matching bash behavior
- Exit status tracking (`$?`)

## Resources

While building and debugging this project, the following resources were especially helpful:

- **[Bash Reference Manual / GNU User Manuals](https://www.gnu.org/software/bash/manual/)** — the primary reference for shell grammar, quoting rules, expansion order, redirection behavior, and built-in command semantics that `minishell` aims to replicate.
- **[Stack Overflow](https://stackoverflow.com/)** — used to troubleshoot `fork`/`execve`/`pipe` usage, signal handling with `readline`, file descriptor management, and edge cases in parsing and heredoc handling.

## Author

[bckblt](https://github.com/bckblt) — 42 School
