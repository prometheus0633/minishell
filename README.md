*This project has been created as part of the 42 curriculum by obouchou.*

# minishell

A small Unix shell written in C, modelled on bash. It reads a command line, parses it, and runs commands with pipes, redirections, environment variables and built-in commands.

## Features

- Interactive prompt with history (GNU readline)
- Runs programs found through `PATH`, or by relative and absolute path
- **Pipes:** `cmd1 | cmd2 | cmd3`
- **Redirections:** `<` input, `>` output, `>>` append, `<<` here-document
- **Quotes:** single quotes keep text literal; double quotes still expand `$VARIABLES`
- **Expansion:** `$VAR` and `$?` (exit status of the last command)
- **Signals,** as in bash: `Ctrl-C` shows a new prompt, `Ctrl-D` exits, `Ctrl-\` does nothing at the prompt

### Built-in commands

| Command | Behaviour |
| --- | --- |
| `echo [-n]` | print arguments |
| `cd [path]` | change directory (updates `PWD` and `OLDPWD`) |
| `pwd` | print the current directory |
| `export [NAME=value]` | set environment variables, or list them |
| `unset NAME` | remove environment variables |
| `env` | print the environment |
| `exit [code]` | exit the shell |

## Build

```bash
sudo apt install libreadline-dev   # if readline isn't installed
make
./minishell
```

## Example

```bash
minishell$ export NAME=world
minishell$ echo "hello $NAME" | tr a-z A-Z > out.txt
minishell$ cat << EOF | wc -l
> line one
> line two
> EOF
2
minishell$ echo $?
0
```

## Architecture

The input goes through a pipeline of stages, each in its own folder:

1. **`tokenizer/`** splits the line into words and operators (`|`, `<`, `>`, `<<`, `>>`), respecting quotes
2. **`expander/`** replaces `$VAR` and `$?` and removes the quotes
3. **`here_doc/`** collects here-document input, with expansion unless the delimiter is quoted
4. **`exec/`** opens the redirection files, creates the pipes, forks one process per command and runs it with `execve`; built-ins like `cd`, `export` and `exit` run in the parent process when they need to change the shell's own state

## What I learned

- How a real shell turns a line of text into running processes
- Writing a tokenizer and handling tricky quoting rules
- Process management: `fork`, `execve`, `pipe`, `dup2`, `waitpid` and exit codes
- Signal handling and keeping a program free of memory leaks across thousands of commands
