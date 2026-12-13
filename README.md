# Minishell_project
A Linux-based Mini Shell implemented in C that replicates basic Unix shell functionalities, including built-in commands, external command execution, command parsing, process management, and pipe handling using system calls.
# Mini Shell Project (C)

## Overview

Mini Shell is a command-line interpreter developed using C programming language on Linux. It replicates the basic functionalities of a Unix shell by accepting user commands, identifying command types, and executing built-in as well as external commands.

The project focuses on understanding Linux system programming concepts such as process creation, process execution, file descriptors, system calls, and inter-process communication.

## Features

- **Custom Shell Prompt:** Supports changing the shell prompt dynamically using `PSI=`.
- **Built-in Commands:** Supports commands such as `cd`, `pwd`, and `exit`.
- **External Command Execution:** Executes external Linux commands using `fork()`, `execvp()`, and `waitpid()`.
- **Command Identification:** Identifies commands as built-in, external, or invalid commands.
- **External Command Database:** Uses `external_commands.txt` to maintain a list of supported external commands.
- **Special Echo Commands:**
  - `echo $?` – Displays the previous command's exit status.
  - `echo $$` – Displays the current shell process ID.
  - `echo $SHELL` – Displays the SHELL environment variable.
- **Pipe Handling:** Implements inter-process communication using pipes (`pipe()`) and file descriptor redirection (`dup2()`).

## Technologies Used

- Programming Language: C
- Operating System: Linux
- Compiler: GCC
- System Calls and Functions:
  - `fork()`
  - `execvp()`
  - `waitpid()`
  - `pipe()`
  - `dup2()`
  - `open()`
  - `read()`
  - `close()`
  - `chdir()`
  - `getcwd()`

## Project Structure

```text
minishell_project/
│
├── main.c
├── main.h
├── command.c
├── scan_input.c
├── external_commands.txt
└── README.md
```

## Compilation

Clone the repository:

```bash
git clone <your-repository-url>
```

Navigate to the project directory:

```bash
cd minishell_project
```

Compile the source files:

```bash
gcc *.c -o minishell
```

Run the Mini Shell:

```bash
./minishell
```

## Sample Execution

```text
minishell$: pwd
/home/user/minishell_project

minishell$: ls
command.c  main.c  main.h  external_commands.txt

minishell$: echo $$
12345

minishell$: echo $SHELL
/bin/bash

minishell$: echo $?
0

minishell$: cd ..
directory changed successfully

minishell$: exit
```

## Concepts Learned

Through this project, I explored and implemented several Linux system programming concepts:

- Command parsing and string handling in C.
- Built-in and external command identification.
- Process creation and execution using `fork()` and `execvp()`.
- Parent-child process synchronization using `waitpid()`.
- Exit status handling.
- File handling using file descriptors.
- Inter-process communication using pipes.
- Input/output redirection using `dup2()`.
- Environment variables and process management.

## Future Enhancements

- Support for input and output redirection.
- Support for multiple pipes.
- Improved command parsing and argument handling.
- Support for environment variable expansion.
- Signal handling using `signal()` and `sigaction()`.
- Improved error handling.

## Author

Developed as a Linux System Programming project to strengthen my understanding of C programming, Linux internals, process management, and inter-process communication.
