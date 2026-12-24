# shellfish 🐚 — a tiny Unix shell in C

**Part 1 of [metal-to-markup](../README.md)**, a tour of today's most useful programming languages, from close to the hardware out to the web.

## Why C?

C is the language operating systems are written in. Linux, macOS's kernel, Windows' core, and the firmware in your router are mostly C. It gives you direct control over memory and talks to the kernel through **system calls** with almost nothing in between.

A shell is the perfect C project because it is basically a thin layer over those system calls. When you type `ls | wc -l`, your shell:

1. `pipe()`: asks the kernel for a one-way channel between two processes
2. `fork()`: clones itself into a child process (twice, one per command)
3. `dup2()`: rewires each child's stdin/stdout onto the pipe
4. `execvp()`: replaces the child with the real program (`ls`, `wc`)
5. `waitpid()`: waits for the children to finish

## The fun part: xray mode

Type `xray` and shellfish prints every system call as it happens, tagged with the process ID that made it, so you can watch one process turn into three:

The `#` lines are notes added here to explain each step; shellfish doesn't print them. Process 4713 is shellfish itself.

```sh
~ 🐚 xray
xray ON — watch the kernel work
~ 🐚 ls | wc -l

# The shell asks the kernel for a pipe: a one-way channel with two ends,
# file descriptor 3 to read from and 4 to write into.
  [xray pid 4713] pipe() = [read 3, write 4]

# The shell clones itself. The copy (process 4714) will become `ls`.
  [xray pid 4713] fork() = 4714   child will run "ls"

# Inside the clone: plug its stdout (fd 1) into the pipe's write end,
# so whatever `ls` prints goes into the pipe instead of the screen.
  [xray pid 4714] dup2(4, 1)   stdout now writes to fd 4

# The clone swaps its own code for the `ls` program. It keeps its
# process ID and its rewired stdout, so `ls` writes into the pipe without knowing it.
  [xray pid 4714] execvp("ls")  replacing this process with the program

# Back in the shell: clone again. This copy (process 4715) will become `wc`.
  [xray pid 4713] fork() = 4715   child will run "wc"

# Inside the second clone: plug its stdin (fd 0) into the pipe's read end,
# so `wc` reads what `ls` wrote instead of reading the keyboard.
  [xray pid 4715] dup2(3, 0)   stdin now reads from fd 3

# The second clone becomes `wc`, which counts the lines coming through the pipe.
  [xray pid 4715] execvp("wc")  replacing this process with the program

# The real output: `wc -l` counted 12 lines from `ls`.
12

# The shell waits for each child to finish and collects its exit status
# (0 means success). Only then does it show the next prompt.
  [xray pid 4713] waitpid(4714)  exited with status 0
  [xray pid 4713] waitpid(4715)  exited with status 0
```

## Features

- Run any program on your `PATH`
- Pipelines: `cat file | grep foo | sort`
- Redirects: `< in.txt`, `> out.txt`, `>> log.txt`
- Quotes: `echo "hello   world"`
- Built-ins: `cd`, `xray`, `history`, `help`, `exit`
- Ctrl-C stops the running program, not the shell

Fun fact: `cd` *has* to be built into the shell. A child process can't change its parent's working directory, so running `cd` as a separate program would do nothing.

## Build & run

Needs a C compiler (gcc or clang) on Linux or macOS.

```sh
make run
```

## Ideas for later versions

This is Version 1 (V1). Some ideas for V2 and beyond:

- Background jobs (`sleep 5 &`) and `jobs` / `fg`
- Environment variables (`$HOME`, `export`)
- Arrow-key history editing
- Tab completion
