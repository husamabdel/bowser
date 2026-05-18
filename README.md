# bowser

A lightweight interactive shell written in pure C.

Named after Bowser the turtle - small, sturdy, and meant to sit quietly in your
terminal until you need it. Bowser is not trying to replace bash or zsh; it's a
minimal REPL that reads a line, runs it as a process, and remembers what you've
typed.

## Platform

bowser is built for **Linux and UNIX-like systems** (Linux, the BSDs, macOS,
illumos, etc.). It will not build or run on Windows without a POSIX
compatibility layer such as WSL or Cygwin.

## POSIX compliance

bowser is built on top of the **POSIX.1 process and I/O APIs** — `fork(2)`,
`execvp(3)`, `waitpid(2)`, `chdir(2)`, `getcwd(3)`, `getenv(3)`, `strtok_r(3)`,
and the standard `<stdio.h>` calls. The runtime behaviour is POSIX-conformant.

It is **not yet strictly POSIX-portable at the source level**: [bowser.c](bowser.c)
currently includes `<linux/limits.h>` to pull in `PATH_MAX`, which is a Linux
kernel header. Replacing that include with the portable `<limits.h>` (and
falling back to a defined constant where `PATH_MAX` is not provided) is enough
to make the source build cleanly on any POSIX system.

bowser is **not** a POSIX-compliant *shell* in the sense of POSIX.2 / IEEE
Std 1003.1 Shell Command Language — there's no pipe support, redirection,
globbing, quoting rules, control flow, variable expansion, or job control. It
is a process launcher with a prompt.

## Features

- Interactive prompt showing the current working directory
- External command execution via `fork` + `execvp` with `PATH` lookup
- Built-in commands:
  - `cd [dir]` — change directory; with no argument, goes to `$HOME`
  - `exit` — quit the shell
  - `history` — print in-memory command history
- Persistent history written to `$HOME/.bowser/history`
- Clean shutdown on EOF (Ctrl-D)

## Build

```sh
cc -o bowser main.c bowser.c history.c
```

## Run

```sh
./bowser
```

You'll get a prompt like:

```
/home/you bowser$:
```

Type a command, hit enter, get output. Ctrl-D or `exit` to leave.

## Project layout

| File | Purpose |
|------|---------|
| [main.c](main.c) | Entry point; hands off to the REPL |
| [bowser.c](bowser.c) / [bowser.h](bowser.h) | REPL, tokenizer, process spawning, built-ins |
| [history.c](history.c) / [history.h](history.h) | In-memory ring + on-disk history file |

## Status

Early/experimental. Expect rough edges — there are known issues around history
file initialization and tokenization of quoted strings that haven't been
addressed yet.
