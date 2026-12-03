*This project has been created as part of the 42 curriculum by qixu, qchin.*

# Description

## Minishell

Minishell is an interactive command-line shell written in C. It is a simplified recreation of Bash, focusing on its core features: command parsing, variable expansion, pipes, redirections, process management and signal handling.

The goal of the project is to understand how a shell works internally: how a line of text becomes a set of processes, how those processes are connected through file descriptors, and how the shell reacts to signals from the terminal.

It features:
- A working history
- File execution
- Signal handling (ctrl-C, ctrl-D, ctrl-\)
- Dynamic variable expansion depending on whether a string is quoted, double quoted, or not
- Redirections and here documents
- Pipes
- The $? variable
- The following builtin commands:
    - echo (with option -n)
    - cd (with only relative or absolute path)
    - pwd (with no options)
    - export (with no options)
    - unset (with no options)
    - env (with no options or arguments)
    - exit (with no options)

It does NOT feature:
- Interpretation of unclosed quotes: they are reported as a syntax error
- Interpretation of `\` (backslash) or `;` (semicolon)
- The bonus features: `&&`, `||`, parentheses, the `*` wildcard, and the `~` shortcut
- Line continuation: a pipe with no command after it (`ls |`) is reported as a syntax error
- Word splitting: the value of an unquoted variable is not split on spaces into several arguments

## Parsing and execution

The structure of this project can be broadly split into two categories: parsing and execution. Parsing refers to everything that reads and understands the user's command line input. Execution takes that parsed input and performs the necessary tasks.

### Tokenization and token expansion

The input string is split into tokens: words and operators (`|`, `<`, `>`, `<<`, `>>`). Quotes are kept in the raw text of each word, and an unclosed quote is reported as a syntax error. The tokens are then grouped into jobs, one per pipeline stage, each with a command, its arguments and its redirections. Words are expanded right before use: quotes are removed and `$NAME` / `$?` are replaced by their values, except inside single quotes.

### Pipes, forks, and redirections

Each command in a pipeline runs in its own child process created with `fork`. Neighbouring commands are connected with `pipe`, and `dup2` plugs the pipe ends into standard input and output. Redirections are then applied in the child from left to right, before the command is run with `execve` (after a `PATH` lookup) or as a builtin. The shell waits for all children and sets `$?` to the status of the last one.

#### Here documents

All here documents are read before any command is executed. Each one is read in a child process and stored in a pipe, which then becomes the command's standard input. This lets `ctrl-C` cancel the here document cleanly. Variables are expanded unless the delimiter is quoted.

### Builtin commands

`echo`, `cd`, `pwd`, `export`, `unset`, `env` and `exit` are implemented directly in the shell. A single builtin runs in the shell process itself, so that `cd`, `export`, `unset` and `exit` can change the shell's state. If it has redirections, standard input and output are saved and restored around it. Inside a pipeline, builtins run in a child process like other commands.

### Signal handling

A single global variable stores only the number of the received signal. At the prompt, `ctrl-C` shows a new prompt (`$?` = 130), `ctrl-\` is ignored and `ctrl-D` exits the shell. While a command runs, the shell ignores these signals and the child processes use the default behaviour, so `ctrl-C` and `ctrl-\` stop the command, not the shell.

# Instructions

Build the project by running `make`.

Run it with `./minishell`.

# Resources

- [Bash reference manual](https://www.gnu.org/savannah-checkouts/gnu/bash/manual/bash.html)
- Holistic guides on minishell
    - [Write a shell in C](https://brennan.io/2015/01/16/write-a-shell-in-c/)
    - [Minishell: Building a mini-bash](https://medium.com/@zouhairlrs/minishell-building-a-mini-bash-a-42-project-5dc20d671fbb)
    - [cclaude42/minishell](https://deepwiki.com/cclaude42/minishell/1-overview)
- Fork and child processes
    - [The fork() function in C](https://www.youtube.com/watch?v=cex9XrZCU14&t=464s)
- Pipes
    - [pipe() system call](https://www.geeksforgeeks.org/c/pipe-system-call/)
    - [Using pipes in C](https://www.youtube.com/watch?v=Mqb2dVRe0uo)
    - [dup, dup2](https://learn.microsoft.com/en-us/cpp/c-runtime-library/reference/dup-dup2?view=msvc-170)
- Redirection
    - [Output redirection](https://www.interserver.net/tips/kb/mastering-output-redirection-linux/)
- Builtins
    - [envp](https://learn.microsoft.com/en-us/cpp/c-language/arguments-to-main?view=msvc-170)
    - [getcwd](https://www.man7.org/linux/man-pages/man3/getcwd.3.html)
    - [pwd & getcwd](https://vineetreddy.wordpress.com/2017/05/17/pwd-vs-getcwd/)
    - [chdir](https://www.youtube.com/watch?v=g7tqnYfmJ2s)
- [Global variables in a multi-file project](https://www.youtube.com/watch?v=rofC8sySdxE)
- [Readline](https://www.mssl.ucl.ac.uk/swift/om/sw/help/man/readline.html#SEC3)

# Use of AI

LLM tools were used to explain concepts(Bash behaviors, processes, pipes, file descriptors, signals) in order to fortify our understanding of the project matter. It was also used to aid in the debugging process by generating automated tests based on edge cases that we wanted to check repeatedly. AI was not used to generate code or design the overall architecture.
